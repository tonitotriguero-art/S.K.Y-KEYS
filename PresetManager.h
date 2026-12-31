#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PresetData.h"
#include "SamplerEngine.h"

class PresetManager
{
public:
    PresetManager (juce::AudioProcessorValueTreeState&, SamplerEngine&);
    void load (int index);
    void step (int delta);
    bool importSamples (const juce::Array<juce::File>&);
    void save (const juce::File&);
    void loadUser (const juce::File&);
    void restore (const juce::String& name, const juce::StringArray& files);
    void toggleFavorite();
    bool isFavorite (const juce::String& name) const { return favorites.contains (name); }
    static juce::File folder();

    const std::vector<Preset> factory = makeFactoryPresets();
    juce::String currentName;
    juce::StringArray sampleFiles;
private:
    void setValue (const juce::String& id, float value);
    void useSamples (int timbre);
    juce::AudioProcessorValueTreeState& state;
    SamplerEngine& engine;
    SampleManager samples;
    juce::StringArray favorites;
    int current = 0;
};
