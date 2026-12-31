#include "BrowserComponent.h"

BrowserComponent::BrowserComponent (PresetManager& p) : presets (p)
{
    category.addItem ("Todas las categorias", 1);
    category.addItem ("Favoritos", 2);
    category.addItem ("Mis presets", 3);
    juce::StringArray names;
    for (auto& preset : presets.factory) names.addIfNotAlreadyThere (preset.category);
    category.addItemList (names, 4);
    category.setSelectedId (1, juce::dontSendNotification);
    category.onChange = [this] { refresh(); };
    search.setTextToShowWhenEmpty ("Buscar preset...", juce::Colours::grey);
    search.onTextChange = [this] { refresh(); };
    list.setRowHeight (26);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::black);
    addAndMakeVisible (search);
    addAndMakeVisible (category);
    addAndMakeVisible (list);
    refresh();
}

void BrowserComponent::refresh()
{
    rows.clear();
    const int id = category.getSelectedId();
    const auto query = search.getText();
    if (id != 3)
        for (auto& preset : presets.factory)
            if (preset.name.containsIgnoreCase (query)
                && (id == 1 || (id == 2 && presets.isFavorite (preset.name)) || preset.category == category.getText()))
                rows.push_back ({ preset.name, preset.index });

    if (id <= 3)
        for (auto& file : PresetManager::folder().findChildFiles (juce::File::findFiles, true, "*.skpreset"))
        {
            const auto name = file.getFileNameWithoutExtension();
            if (name.containsIgnoreCase (query) && (id != 2 || presets.isFavorite (name)))
                rows.push_back ({ file.getFullPathName(), -1 });
        }
    list.updateContent();
    list.repaint();
}

void BrowserComponent::paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool)
{
    if (! juce::isPositiveAndBelow (row, getNumRows())) return;
    const auto& item = rows[(size_t) row];
    const auto name = item.second < 0 ? juce::File (item.first).getFileNameWithoutExtension() : item.first;
    if (name == presets.currentName) g.fillAll (juce::Colour (0xffc8101c));
    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (15.0f)));
    g.drawText ((presets.isFavorite (name) ? "* " : "") + name, 10, 0, w - 12, h, juce::Justification::centredLeft);
}

void BrowserComponent::listBoxItemClicked (int row, const juce::MouseEvent&)
{
    if (! juce::isPositiveAndBelow (row, getNumRows())) return;
    const auto item = rows[(size_t) row];
    if (item.second < 0) presets.loadUser (juce::File (item.first));
    else presets.load (item.second);
    list.repaint();
}

void BrowserComponent::resized()
{
    auto area = getLocalBounds();
    category.setBounds (area.removeFromTop (30));
    area.removeFromTop (6);
    search.setBounds (area.removeFromTop (30));
    area.removeFromTop (6);
    list.setBounds (area);
}
