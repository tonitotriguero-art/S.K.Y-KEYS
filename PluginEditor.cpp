#include "PluginEditor.h"

SKY_KEYS_Dj_TonyAudioProcessorEditor::SKY_KEYS_Dj_TonyAudioProcessorEditor(
    SKY_KEYS_Dj_TonyAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(760, 500);

    logo.setText("SKY KEYS", juce::dontSendNotification);
    logo.setFont(juce::Font(juce::FontOptions(34.0f, juce::Font::bold)));
    logo.setColour(juce::Label::textColourId, juce::Colour(0xffe9f1ff));
    addAndMakeVisible(logo);

    subtitle.setText("DJ TONY  /  SAMPLE INSTRUMENT", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff56b7ff));
    subtitle.setFont(juce::Font(juce::FontOptions(12.0f, juce::Font::bold)));
    addAndMakeVisible(subtitle);

    presetLabel.setText("PRESET LIBRARY  •  500 SLOTS", juce::dontSendNotification);
    presetLabel.setColour(juce::Label::textColourId, juce::Colour(0xffaebbd0));
    addAndMakeVisible(presetLabel);

    for (int i = 0; i < 500; ++i)
        presets.addItem(audioProcessor.getPresetName(i), i + 1);
    presets.setSelectedId(1, juce::dontSendNotification);
    presets.onChange = [this] { audioProcessor.setCurrentProgram(presets.getSelectedId() - 1); };
    addAndMakeVisible(presets);

    sampleLabel.setText(audioProcessor.getLoadedSampleName(), juce::dontSendNotification);
    sampleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffd4deed));
    addAndMakeVisible(sampleLabel);

    loadButton.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser>(
            "Choose a WAV or other supported audio sample", juce::File{}, "*.wav;*.aiff;*.aif;*.flac;*.ogg");
        chooser->launchAsync(juce::FileBrowserComponent::openMode |
                             juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file.existsAsFile() && audioProcessor.loadSample(file))
                    sampleLabel.setText(audioProcessor.getLoadedSampleName(), juce::dontSendNotification);
                else if (file.existsAsFile())
                    sampleLabel.setText("Could not load this audio file", juce::dontSendNotification);
            });
    };
    addAndMakeVisible(loadButton);

    previousButton.onClick = [this] {
        presets.setSelectedId(juce::jmax(1, presets.getSelectedId() - 1));
    };
    nextButton.onClick = [this] {
        presets.setSelectedId(juce::jmin(500, presets.getSelectedId() + 1));
    };
    addAndMakeVisible(previousButton);
    addAndMakeVisible(nextButton);
}

void SKY_KEYS_Dj_TonyAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101722));
    g.setColour(juce::Colour(0xff1b2a3d));
    g.fillRoundedRectangle(24.0f, 115.0f, 712.0f, 330.0f, 16.0f);
    g.setColour(juce::Colour(0xff263c55));
    g.drawRoundedRectangle(24.0f, 115.0f, 712.0f, 330.0f, 16.0f, 1.2f);
    g.setColour(juce::Colour(0xff56b7ff));
    g.fillRoundedRectangle(24.0f, 115.0f, 5.0f, 330.0f, 2.0f);
    g.setColour(juce::Colour(0xff71839a));
    g.setFont(13.0f);
    g.drawText("INSTRUMENT SAMPLE", 48, 140, 250, 22, juce::Justification::left);
    g.drawText("SELECT A PRESET AND LOAD YOUR OWN SOUND BANK", 48, 365, 650, 24,
               juce::Justification::left);
}

void SKY_KEYS_Dj_TonyAudioProcessorEditor::resized()
{
    logo.setBounds(28, 20, 300, 48);
    subtitle.setBounds(31, 68, 300, 24);
    presetLabel.setBounds(48, 155, 250, 25);
    presets.setBounds(48, 190, 430, 42);
    previousButton.setBounds(490, 190, 48, 42);
    nextButton.setBounds(546, 190, 48, 42);
    sampleLabel.setBounds(48, 270, 420, 30);
    loadButton.setBounds(48, 310, 220, 42);
}
