#pragma once
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_processors/juce_audio_processors.h>

class EffectsEngine
{
public:
    void prepare (const juce::dsp::ProcessSpec&);
    void process (juce::AudioBuffer<float>&, juce::AudioProcessorValueTreeState&);
private:
    using Shelf = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::dsp::Chorus<float> chorus;
    juce::dsp::Reverb reverb;
    juce::dsp::Compressor<float> compressor;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delayLine { 192000 };
    Shelf lowShelf, highShelf;
    juce::SmoothedValue<float> volume, delayMix, cutoff;
    double sampleRate = 44100.0;
};
