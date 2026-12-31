#pragma once
#include <JuceHeader.h>

class SKY_KEYS_Dj_TonyAudioProcessor : public juce::AudioProcessor
{
public:
    SKY_KEYS_Dj_TonyAudioProcessor();
    ~SKY_KEYS_Dj_TonyAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }
    int getNumPrograms() override { return 500; }
    int getCurrentProgram() override { return currentPreset; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    bool loadSample(const juce::File& file);
    juce::String getLoadedSampleName() const;
    juce::String getPresetName(int index) const;

private:
    juce::Synthesiser synth;
    juce::AudioFormatManager formatManager;
    juce::CriticalSection sampleLock;
    juce::String loadedSamplePath;
    juce::StringArray presetNames;
    int currentPreset = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SKY_KEYS_Dj_TonyAudioProcessor)
};
