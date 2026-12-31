#pragma once
#include "PluginProcessor.h"
#include "BrowserComponent.h"
#include "KeyboardComponent.h"

struct SkyLook : public juce::LookAndFeel_V4
{
    SkyLook();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
};

struct Knob : public juce::Slider
{
    Knob (SkyKeysProcessor&, const juce::String& paramID);
    void mouseDown (const juce::MouseEvent&) override;
    SkyKeysProcessor& processor;
    juce::String id;
    juce::Label label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
};

class SkyContent : public juce::Component, private juce::Timer
{
public:
    explicit SkyContent (SkyKeysProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    SkyKeysProcessor& processor;
    BrowserComponent browser;
    KeyboardComponent keyboard;
    juce::OwnedArray<Knob> knobs;
    juce::TextButton previous { "<" }, next { ">" }, fav { "FAV" }, save { "SAVE" }, importButton { "IMPORTAR" },
                     mono { "MONO" }, fx { "FX ON" };
    juce::ComboBox filterType;
    juce::Label title;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> monoAttachment, fxAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> filterAttachment;
    std::unique_ptr<juce::FileChooser> chooser;
};

class SkyKeysEditor : public juce::AudioProcessorEditor, public juce::FileDragAndDropTarget
{
public:
    explicit SkyKeysEditor (SkyKeysProcessor&);
    ~SkyKeysEditor() override { setLookAndFeel (nullptr); }
    void resized() override;
    bool isInterestedInFileDrag (const juce::StringArray&) override;
    void filesDropped (const juce::StringArray&, int, int) override;
private:
    SkyKeysProcessor& processor;
    SkyLook look;
    std::unique_ptr<SkyContent> content;
};
