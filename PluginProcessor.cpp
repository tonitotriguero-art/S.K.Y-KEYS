#include "PluginProcessor.h"
#include "PluginEditor.h"

SKY_KEYS_Dj_TonyAudioProcessor::SKY_KEYS_Dj_TonyAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    formatManager.registerBasicFormats();
    synth.clearSounds();
    synth.clearVoices();
    for (int i = 0; i < 32; ++i)
        synth.addVoice(new juce::SamplerVoice());

    const juce::String categories[] = {
        "Keys", "Piano", "Electric Piano", "Rhodes", "Wurlitzer", "Organ",
        "Bell", "Pluck", "Pad", "Synth", "Lead", "Texture", "Vintage", "Lo-Fi",
        "Ambient", "Chords", "Mallet", "Acoustic", "Layer", "Experimental"
    };
    for (int i = 0; i < 500; ++i)
        presetNames.add(categories[i % 20] + " " + juce::String(i + 1).paddedLeft('0', 3));
}

void SKY_KEYS_Dj_TonyAudioProcessor::prepareToPlay(double sampleRate, int)
{
    juce::ScopedLock sl(sampleLock);
    synth.setCurrentPlaybackSampleRate(sampleRate);
}

void SKY_KEYS_Dj_TonyAudioProcessor::releaseResources() {}

void SKY_KEYS_Dj_TonyAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                   juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    juce::ScopedLock sl(sampleLock);
    synth.renderNextBlock(buffer, midi, 0, buffer.getNumSamples());
}

bool SKY_KEYS_Dj_TonyAudioProcessor::loadSample(const juce::File& file)
{
    if (!file.existsAsFile())
        return false;

    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
    if (reader == nullptr)
        return false;

    juce::ScopedLock sl(sampleLock);
    synth.allNotesOff(0, false);
    synth.clearSounds();

    juce::BigInteger allNotes;
    allNotes.setRange(0, 128, true);

    auto* sound = new juce::SamplerSound(
        file.getFileNameWithoutExtension(), *reader, allNotes,
        60, 0.0, 0.1, 30.0);

    synth.addSound(sound);
    loadedSamplePath = file.getFullPathName();
    return true;
}

juce::String SKY_KEYS_Dj_TonyAudioProcessor::getLoadedSampleName() const
{
    const juce::ScopedLock sl(sampleLock);
    return loadedSamplePath.isEmpty() ? "No sample loaded"
        : juce::File(loadedSamplePath).getFileName();
}

void SKY_KEYS_Dj_TonyAudioProcessor::setCurrentProgram(int index)
{
    currentPreset = juce::jlimit(0, 499, index);
}

juce::String SKY_KEYS_Dj_TonyAudioProcessor::getPresetName(int index) const
{
    return presetNames[juce::jlimit(0, presetNames.size() - 1, index)];
}

const juce::String SKY_KEYS_Dj_TonyAudioProcessor::getProgramName(int index)
{
    return getPresetName(index);
}

void SKY_KEYS_Dj_TonyAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::ValueTree state("SKYKEYS");
    state.setProperty("samplePath", loadedSamplePath, nullptr);
    state.setProperty("preset", currentPreset, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void SKY_KEYS_Dj_TonyAudioProcessor::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
    {
        auto state = juce::ValueTree::fromXml(*xml);
        currentPreset = juce::jlimit(0, 499, (int) state.getProperty("preset", 0));
        auto path = state.getProperty("samplePath").toString();
        if (path.isNotEmpty())
            loadSample(juce::File(path));
    }
}

juce::AudioProcessorEditor* SKY_KEYS_Dj_TonyAudioProcessor::createEditor()
{
    return new SKY_KEYS_Dj_TonyAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SKY_KEYS_Dj_TonyAudioProcessor();
}
