#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "SamplerEngine.h"
#include "EffectsEngine.h"
#include "PresetManager.h"

class SkyKeysProcessor : public juce::AudioProcessor
{
public:
    SkyKeysProcessor();
    void prepareToPlay (double, int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "SKY KEYS Dj Tony"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    void learn (const juce::String& paramID);
    void forget (const juce::String& paramID);

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    juce::AudioProcessorValueTreeState state { *this, nullptr, "SKYKEYS", createLayout() };
    juce::MidiKeyboardState keyboardState;
    std::array<std::atomic<int>, 128> ccMap;
private:
    SamplerEngine engine;
    EffectsEngine effects;
    std::atomic<int> learning { -1 };
public:
    PresetManager presets { state, engine };    // despues de state y engine
};
