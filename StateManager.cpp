#include "StateManager.h"
#include "PluginProcessor.h"

void StateManager::save (SkyKeysProcessor& p, juce::MemoryBlock& destination)
{
    auto tree = p.state.copyState();
    tree.setProperty ("preset", p.presets.currentName, nullptr);
    tree.setProperty ("samples", p.presets.sampleFiles.joinIntoString ("\n"), nullptr);
    juce::StringArray map;
    for (auto& entry : p.ccMap) map.add (juce::String (entry.load()));
    tree.setProperty ("midimap", map.joinIntoString (","), nullptr);
    if (auto xml = tree.createXml()) juce::AudioProcessor::copyXmlToBinary (*xml, destination);
}

void StateManager::restore (SkyKeysProcessor& p, const void* data, int size)
{
    auto xml = juce::AudioProcessor::getXmlFromBinary (data, size);
    if (xml == nullptr || ! xml->hasTagName (p.state.state.getType())) return;
    auto tree = juce::ValueTree::fromXml (*xml);
    p.state.replaceState (tree);
    p.presets.restore (tree.getProperty ("preset").toString(),
                       juce::StringArray::fromLines (tree.getProperty ("samples").toString()));
    auto map = juce::StringArray::fromTokens (tree.getProperty ("midimap").toString(), ",", "");
    if (map.size() == 128)
        for (int i = 0; i < 128; ++i) p.ccMap[(size_t) i] = map[i].getIntValue();
}
