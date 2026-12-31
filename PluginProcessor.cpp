#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "StateManager.h"

juce::AudioProcessorValueTreeState::ParameterLayout SkyKeysProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& d : paramDefs())
    {
        const juce::String id (d.id);
        const float step = (id == "octave" || id == "transpose") ? 1.0f : 0.0f;
        layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { id, 1 }, d.name,
                    juce::NormalisableRange<float> (d.min, d.max, step, d.skew), d.def));
    }
    layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "mono", 1 }, "Mono", false));
    layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "fxon", 1 }, "Effects", true));
    layout.add (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "ftype", 1 }, "Filter",
                juce::StringArray { "Low Pass", "High Pass" }, 0));
    return layout;
}

SkyKeysProcessor::SkyKeysProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    for (auto& entry : ccMap) entry = -1;
}

void SkyKeysProcessor::prepareToPlay (double sampleRate, int blockSize)
{
    engine.prepare (sampleRate);
    effects.prepare ({ sampleRate, (juce::uint32) blockSize, 2 });
}

void SkyKeysProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    keyboardState.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);

    for (const auto metadata : midi)
    {
        const auto m = metadata.getMessage();
        if (! m.isController() || m.getControllerNumber() == 64 || m.getControllerNumber() >= 120) continue;
        const auto cc = (size_t) m.getControllerNumber();
        const int learnIndex = learning.exchange (-1);
        if (learnIndex >= 0) ccMap[cc] = learnIndex;
        const int target = ccMap[cc].load();
        if (juce::isPositiveAndBelow (target, getParameters().size()))
            getParameters()[target]->setValueNotifyingHost ((float) m.getControllerValue() / 127.0f);
    }

    auto p = [this] (const char* id) { return state.getRawParameterValue (id)->load(); };
    VoiceSettings s;
    s.adsr = { p ("attack"), p ("decay"), p ("sustain"), p ("release") };
    s.pitch = p ("pitch");
    s.glide = p ("glide");
    s.humanize = p ("humanize");
    s.mono = p ("mono") > 0.5f;
    s.transpose = juce::roundToInt (p ("octave")) * 12 + juce::roundToInt (p ("transpose"));

    engine.process (buffer, midi, s);
    effects.process (buffer, state);
}

void SkyKeysProcessor::learn (const juce::String& id)
{
    if (auto* p = state.getParameter (id)) learning = p->getParameterIndex();
}

void SkyKeysProcessor::forget (const juce::String& id)
{
    if (auto* p = state.getParameter (id))
        for (auto& entry : ccMap)
            if (entry == p->getParameterIndex()) entry = -1;
}

void SkyKeysProcessor::getStateInformation (juce::MemoryBlock& data) { StateManager::save (*this, data); }
void SkyKeysProcessor::setStateInformation (const void* data, int size) { StateManager::restore (*this, data, size); }
juce::AudioProcessorEditor* SkyKeysProcessor::createEditor() { return new SkyKeysEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new SkyKeysProcessor(); }
