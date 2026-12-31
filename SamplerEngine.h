#pragma once
#include "VoiceManager.h"

class SamplerEngine
{
public:
    void prepare (double sampleRate) { voiceManager.prepare (sampleRate); bend = 0; }
    void setSampleSet (SampleSet::Ptr newSet);          // hilo de mensajes
    void process (juce::AudioBuffer<float>&, const juce::MidiBuffer&, VoiceSettings);
private:
    void handle (const juce::MidiMessage&, VoiceSettings&);
    VoiceManager voiceManager;
    juce::SpinLock lock;
    SampleSet::Ptr pending, current;
    juce::ReferenceCountedArray<SampleSet> retained;    // evita liberar memoria en el hilo de audio
    juce::CriticalSection retainedLock;
    float bend = 0;
};
