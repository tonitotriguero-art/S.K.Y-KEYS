#pragma once
#include <juce_audio_formats/juce_audio_formats.h>

struct Sample
{
    juce::AudioBuffer<float> data;
    double rate = 44100.0;
    int root = 60, topVelocity = 127;
    int loopStart = 0, loopEnd = 0;          // loopEnd 0 = sin loop
};

struct SampleSet : public juce::ReferenceCountedObject
{
    using Ptr = juce::ReferenceCountedObjectPtr<SampleSet>;
    juce::OwnedArray<Sample> samples;
    const Sample* find (int note, int velocity) const;   // key zone + velocity layer
};

class SampleManager
{
public:
    SampleManager() { formats.registerBasicFormats(); }
    SampleSet::Ptr loadFiles (const juce::Array<juce::File>& files);
    static SampleSet::Ptr makeFallback (int timbre);     // sonido generado por codigo
private:
    static int parseRoot (const juce::String& name);
    static int parseVelocity (const juce::String& name);
    juce::AudioFormatManager formats;
};
