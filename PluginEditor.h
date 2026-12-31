#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SKY_KEYS_Dj_TonyAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SKY_KEYS_Dj_TonyAudioProcessorEditor(SKY_KEYS_Dj_TonyAudioProcessor&);
    ~SKY_KEYS_Dj_TonyAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SKY_KEYS_Dj_TonyAudioProcessor& audioProcessor;
    juce::Label logo, subtitle, sampleLabel, presetLabel;
    juce::ComboBox presets;
    juce::TextButton loadButton { "LOAD WAV SAMPLE" };
    juce::TextButton previousButton { "<" }, nextButton { ">" };
    std::unique_ptr<juce::FileChooser> chooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SKY_KEYS_Dj_TonyAudioProcessorEditor)
};
