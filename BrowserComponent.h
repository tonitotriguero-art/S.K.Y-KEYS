#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PresetManager.h"

class BrowserComponent : public juce::Component, private juce::ListBoxModel
{
public:
    explicit BrowserComponent (PresetManager&);
    void resized() override;
    void refresh();
private:
    int getNumRows() override { return (int) rows.size(); }
    void paintListBoxItem (int, juce::Graphics&, int, int, bool) override;
    void listBoxItemClicked (int, const juce::MouseEvent&) override;
    PresetManager& presets;
    juce::TextEditor search;
    juce::ComboBox category;
    juce::ListBox list { "presets", this };
    std::vector<std::pair<juce::String, int>> rows;   // indice -1 = preset de usuario
};
