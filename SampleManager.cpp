#include "SampleManager.h"

const Sample* SampleSet::find (int note, int velocity) const
{
    int bestDistance = 1000;
    for (auto* s : samples)
        bestDistance = juce::jmin (bestDistance, std::abs (s->root - note));

    const Sample* layer = nullptr;
    const Sample* loudest = nullptr;
    for (auto* s : samples)
    {
        if (std::abs (s->root - note) != bestDistance) continue;
        if (loudest == nullptr || s->topVelocity > loudest->topVelocity) loudest = s;
        if (s->topVelocity >= velocity && (layer == nullptr || s->topVelocity < layer->topVelocity)) layer = s;
    }
    return layer != nullptr ? layer : loudest;
}

// Nombres admitidos: Piano_C3.wav, Piano_F#4_v80.wav, Pad_60.wav  (C4 = nota MIDI 60)
int SampleManager::parseRoot (const juce::String& name)
{
    const int offsets[] = { 9, 11, 0, 2, 4, 5, 7 };   // A..G
    auto tokens = juce::StringArray::fromTokens (name, "_- ", "");
    for (int i = tokens.size(); --i >= 0;)
    {
        auto t = tokens[i].toUpperCase();
        if (t.isNotEmpty() && t.containsOnly ("0123456789") && t.getIntValue() < 128) return t.getIntValue();
        if (t.length() < 2 || t[0] < 'A' || t[0] > 'G') continue;
        const bool sharp = t[1] == '#';
        auto octave = t.substring (sharp ? 2 : 1);
        if (octave.isNotEmpty() && octave.containsOnly ("-0123456789"))
            return juce::jlimit (0, 127, (octave.getIntValue() + 1) * 12 + offsets[t[0] - 'A'] + (sharp ? 1 : 0));
    }
    return 60;
}

int SampleManager::parseVelocity (const juce::String& name)
{
    for (auto& t : juce::StringArray::fromTokens (name, "_- ", ""))
        if (t.startsWithIgnoreCase ("v") && t.length() > 1 && t.substring (1).containsOnly ("0123456789"))
            return juce::jlimit (1, 127, t.substring (1).getIntValue());
    return 127;
}

SampleSet::Ptr SampleManager::loadFiles (const juce::Array<juce::File>& files)
{
    SampleSet::Ptr set = new SampleSet();
    for (auto& file : files)
    {
        std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
        if (reader == nullptr || reader->lengthInSamples < 4 || reader->sampleRate <= 0) continue;

        const int length = (int) juce::jmin<juce::int64> (reader->lengthInSamples, (juce::int64) (reader->sampleRate * 60.0));
        auto* s = set->samples.add (new Sample());
        s->data.setSize (juce::jmin (2, (int) reader->numChannels), length);
        reader->read (&s->data, 0, length, 0, true, true);
        s->rate = reader->sampleRate;
        s->root = parseRoot (file.getFileNameWithoutExtension());
        s->topVelocity = parseVelocity (file.getFileNameWithoutExtension());

        if (reader->metadataValues.getValue ("NumSampleLoops", "0").getIntValue() > 0)
        {
            const int start = reader->metadataValues.getValue ("Loop0Start", "0").getIntValue();
            const int end = reader->metadataValues.getValue ("Loop0End", "0").getIntValue() + 1;
            if (start >= 0 && end <= length && end - start > 16) { s->loopStart = start; s->loopEnd = end; }
        }
    }
    return set->samples.isEmpty() ? nullptr : set;
}

SampleSet::Ptr SampleManager::makeFallback (int timbre)
{
    constexpr int size = 2048;
    SampleSet::Ptr set = new SampleSet();
    for (int note = 24; note <= 96; note += 12)
    {
        auto* s = set->samples.add (new Sample());
        s->root = note;
        s->rate = juce::MidiMessage::getMidiNoteInHertz (note) * size;
        s->data.setSize (1, size);
        s->loopEnd = size;
        for (int i = 0; i < size; ++i)
        {
            float v = 0.0f;
            for (int h = 1; h <= 12; ++h)
            {
                float amp = 1.0f / (float) (h * h);                          // suave (keys)
                if (timbre == 1) amp = 0.6f / (float) h;                     // brillante (synths)
                if (timbre == 2) amp = (h % 2 == 1) ? 0.8f / (float) h : 0;  // hueco (pads)
                if (timbre == 3) amp = (h == 1 || h == 4 || h == 7) ? 1.0f / (float) h : 0; // campana
                v += amp * std::sin (juce::MathConstants<float>::twoPi * (float) (h * i) / (float) size);
            }
            s->data.setSample (0, i, v * 0.3f);
        }
    }
    return set;
}
