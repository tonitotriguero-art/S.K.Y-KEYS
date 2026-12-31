#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include "SampleManager.h"

struct VoiceSettings
{
    juce::ADSR::Parameters adsr { 0.005f, 0.3f, 0.8f, 0.4f };
    float pitch = 0.0f, glide = 0.0f, humanize = 0.0f, bend = 0.0f;
    int transpose = 0;
    bool mono = false;
};

class VoiceManager
{
public:
    void prepare (double newSampleRate);
    void noteOn (int note, int velocity, const SampleSet::Ptr& set, const VoiceSettings&);
    void noteOff (int note);
    void sustain (bool down);
    void allOff();
    void render (juce::AudioBuffer<float>&, int start, int num, const VoiceSettings&);
private:
    struct Voice
    {
        juce::ADSR env;
        SampleSet::Ptr set;
        const Sample* sample = nullptr;
        double position = 0;
        float current = 60, target = 60, gain = 0, detune = 0, fade = 1;
        int note = -1;
        bool active = false, held = false, sustained = false, killing = false;
        juce::uint32 age = 0;
    };
    static constexpr int maxNotes = 32, totalVoices = 40;   // 8 extra para colas sin clics
    std::array<Voice, totalVoices> voices;
    std::array<int, 128> monoStack {};
    int stackSize = 0;
    double sampleRate = 44100.0;
    float lastNote = -1;
    bool pedal = false, monoMode = false;
    juce::uint32 counter = 0;
    juce::Random random;

    void removeFromStack (int note);
    void release (Voice&);
    Voice& allocate();
};
