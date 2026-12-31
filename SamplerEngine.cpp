#include "SamplerEngine.h"

void SamplerEngine::setSampleSet (SampleSet::Ptr newSet)
{
    if (newSet == nullptr) return;
    const juce::ScopedLock sl (retainedLock);
    retained.add (newSet.get());
    {
        const juce::SpinLock::ScopedLockType swapLock (lock);
        pending = newSet;
    }
    for (int i = retained.size(); --i >= 0;)
        if (retained.getObjectPointerUnchecked (i)->getReferenceCount() == 1)
            retained.remove (i);
}

void SamplerEngine::handle (const juce::MidiMessage& m, VoiceSettings& s)
{
    if (m.isNoteOn())                  voiceManager.noteOn (m.getNoteNumber(), m.getVelocity(), current, s);
    else if (m.isNoteOff())            voiceManager.noteOff (m.getNoteNumber());
    else if (m.isSustainPedalOn())     voiceManager.sustain (true);
    else if (m.isSustainPedalOff())    voiceManager.sustain (false);
    else if (m.isAllNotesOff() || m.isAllSoundOff()) voiceManager.allOff();
    else if (m.isPitchWheel())         s.bend = bend = (float) (m.getPitchWheelValue() - 8192) / 8192.0f * 2.0f;
}

void SamplerEngine::process (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi, VoiceSettings s)
{
    {
        const juce::SpinLock::ScopedTryLockType tryLock (lock);
        if (tryLock.isLocked()) current = pending;
    }
    s.bend = bend;
    int position = 0;
    for (const auto metadata : midi)
    {
        const int time = juce::jlimit (position, buffer.getNumSamples(), metadata.samplePosition);
        voiceManager.render (buffer, position, time - position, s);
        position = time;
        handle (metadata.getMessage(), s);
    }
    voiceManager.render (buffer, position, buffer.getNumSamples() - position, s);
}
