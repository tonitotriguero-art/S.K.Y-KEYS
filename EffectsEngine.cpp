#include "EffectsEngine.h"

void EffectsEngine::prepare (const juce::dsp::ProcessSpec& spec)
{
    sampleRate = spec.sampleRate;
    filter.prepare (spec);  chorus.prepare (spec);  reverb.prepare (spec);
    compressor.prepare (spec);  delayLine.prepare (spec);
    delayLine.setMaximumDelayInSamples ((int) sampleRate);
    using Coeffs = juce::dsp::IIR::ArrayCoefficients<float>;
    *lowShelf.state = Coeffs::makeLowShelf (sampleRate, 200.0f, 0.707f, 1.0f);
    *highShelf.state = Coeffs::makeHighShelf (sampleRate, 5000.0f, 0.707f, 1.0f);
    lowShelf.prepare (spec);  highShelf.prepare (spec);
    volume.reset (sampleRate, 0.02);  delayMix.reset (sampleRate, 0.05);  cutoff.reset (sampleRate, 0.03);
    volume.setCurrentAndTargetValue (0.75f);
    cutoff.setCurrentAndTargetValue (20000.0f);
}

void EffectsEngine::process (juce::AudioBuffer<float>& buffer, juce::AudioProcessorValueTreeState& state)
{
    auto p = [&state] (const char* id) { return state.getRawParameterValue (id)->load(); };
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    const int n = buffer.getNumSamples();
    const bool fx = p ("fxon") > 0.5f;

    // Filtro LP / HP
    filter.setType (p ("ftype") > 0.5f ? juce::dsp::StateVariableTPTFilterType::highpass
                                       : juce::dsp::StateVariableTPTFilterType::lowpass);
    filter.setResonance (p ("reso"));
    cutoff.setTargetValue (juce::jmin (p ("cutoff"), (float) sampleRate * 0.45f));
    for (int i = 0; i < n; ++i)
    {
        filter.setCutoffFrequency (cutoff.getNextValue());
        for (int ch = 0; ch < 2; ++ch)
            buffer.setSample (ch, i, filter.processSample (ch, buffer.getSample (ch, i)));
    }

    // Saturacion y distorsion
    const float satur = fx ? p ("satur") : 0.0f, dist = fx ? p ("dist") : 0.0f;
    if (satur > 0.001f || dist > 0.001f)
        for (int ch = 0; ch < 2; ++ch)
        {
            auto* d = buffer.getWritePointer (ch);
            for (int i = 0; i < n; ++i)
            {
                float x = d[i];
                const float drive = 1.0f + 4.0f * satur;
                x += satur * (std::tanh (x * drive) / std::tanh (drive) - x);
                x += dist * (juce::jlimit (-0.4f, 0.4f, x * (1.0f + 20.0f * dist)) - x);
                d[i] = x;
            }
        }

    using Coeffs = juce::dsp::IIR::ArrayCoefficients<float>;
    *lowShelf.state = Coeffs::makeLowShelf (sampleRate, 200.0f, 0.707f, juce::Decibels::decibelsToGain (p ("eqlow")));
    *highShelf.state = Coeffs::makeHighShelf (sampleRate, 5000.0f, 0.707f, juce::Decibels::decibelsToGain (p ("eqhigh")));
    lowShelf.process (context);
    highShelf.process (context);

    chorus.setRate (0.8f);  chorus.setDepth (0.3f);  chorus.setCentreDelay (7.0f);  chorus.setFeedback (0.0f);
    chorus.setMix (fx ? p ("chorus") * 0.5f : 0.0f);
    chorus.process (context);

    // Delay estereo con realimentacion
    delayMix.setTargetValue (fx ? p ("delay") : 0.0f);
    delayLine.setDelay ((float) sampleRate * 0.375f);
    for (int i = 0; i < n; ++i)
    {
        const float mix = delayMix.getNextValue();
        for (int ch = 0; ch < 2; ++ch)
        {
            const float dry = buffer.getSample (ch, i);
            const float wet = delayLine.popSample (ch);
            delayLine.pushSample (ch, dry + wet * 0.4f);
            buffer.setSample (ch, i, dry + wet * mix * 0.6f);
        }
    }

    const float rev = fx ? p ("reverb") : 0.0f;
    juce::dsp::Reverb::Parameters r;
    r.roomSize = p ("revsize");  r.damping = 0.4f;  r.width = 1.0f;
    r.wetLevel = rev * 0.33f;    r.dryLevel = 0.5f;
    reverb.setParameters (r);
    reverb.process (context);

    const float comp = fx ? p ("comp") : 0.0f;
    compressor.setThreshold (-24.0f * comp);  compressor.setRatio (1.0f + 3.0f * comp);
    compressor.setAttack (10.0f);             compressor.setRelease (120.0f);
    compressor.process (context);

    // Anchura, volumen y paneo
    const float width = p ("width"), pan = p ("pan");
    volume.setTargetValue (p ("volume"));
    for (int i = 0; i < n; ++i)
    {
        const float l = buffer.getSample (0, i), rr = buffer.getSample (1, i);
        const float mid = 0.5f * (l + rr), side = 0.5f * (l - rr) * width, g = volume.getNextValue();
        buffer.setSample (0, i, (mid + side) * g * juce::jmin (1.0f, 1.0f - pan));
        buffer.setSample (1, i, (mid - side) * g * juce::jmin (1.0f, 1.0f + pan));
    }
}
