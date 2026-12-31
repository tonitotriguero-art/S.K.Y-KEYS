#include "VoiceManager.h"

void VoiceManager::prepare (double newSampleRate)
{
    sampleRate = newSampleRate;
    for (auto& v : voices) { v.env.setSampleRate (sampleRate); v.env.reset(); v.active = false; }
    stackSize = 0;
    pedal = false;
    lastNote = -1;
}

void VoiceManager::removeFromStack (int note)
{
    int w = 0;
    for (int r = 0; r < stackSize; ++r)
        if (monoStack[(size_t) r] != note) monoStack[(size_t) w++] = monoStack[(size_t) r];
    stackSize = w;
}

VoiceManager::Voice& VoiceManager::allocate()
{
    int count = 0;
    Voice* oldest = nullptr;
    for (auto& v : voices)
        if (v.active && ! v.killing)
        {
            ++count;
            if (oldest == nullptr || v.age < oldest->age) oldest = &v;
        }
    if (count >= maxNotes && oldest != nullptr) oldest->killing = true;

    for (auto& v : voices) if (! v.active) return v;
    Voice* quietest = &voices[0];
    for (auto& v : voices) if (v.killing && v.fade < quietest->fade) quietest = &v;
    return *quietest;
}

void VoiceManager::noteOn (int note, int velocity, const SampleSet::Ptr& set, const VoiceSettings& s)
{
    if (set == nullptr) return;
    removeFromStack (note);
    if (stackSize < 128) monoStack[(size_t) stackSize++] = note;

    monoMode = s.mono;
    if (s.mono)
    {
        for (auto& v : voices)
            if (v.active && v.held && ! v.killing)       // legato
            {
                v.note = note;
                v.target = (float) note;
                if (s.glide <= 0.001f) v.current = v.target;
                lastNote = v.target;
                return;
            }
        for (auto& v : voices) if (v.active) v.killing = true;
    }

    const auto* sample = set->find (juce::jlimit (0, 127, note + s.transpose), velocity);
    if (sample == nullptr) return;

    auto& v = allocate();
    v.env.reset();
    v.env.setParameters (s.adsr);
    v.env.noteOn();
    v.set = set;
    v.sample = sample;
    v.position = 0;
    v.note = note;
    v.target = (float) note;
    v.current = (s.glide > 0.001f && lastNote >= 0) ? lastNote : v.target;
    v.gain = ((float) velocity / 127.0f) * (1.0f - s.humanize * 0.2f * random.nextFloat());
    v.detune = s.humanize * 0.12f * (random.nextFloat() * 2.0f - 1.0f);
    v.fade = 1.0f;
    v.active = v.held = true;
    v.sustained = v.killing = false;
    v.age = ++counter;
    lastNote = v.target;
}

void VoiceManager::release (Voice& v)
{
    v.held = false;
    if (pedal) v.sustained = true;
    else v.env.noteOff();
}

void VoiceManager::noteOff (int note)
{
    removeFromStack (note);
    for (auto& v : voices)
        if (v.active && v.held && ! v.killing && v.note == note)
        {
            if (monoMode && stackSize > 0)
            {
                v.note = monoStack[(size_t) (stackSize - 1)];
                v.target = lastNote = (float) v.note;
            }
            else
                release (v);
        }
}

void VoiceManager::sustain (bool down)
{
    pedal = down;
    if (! down)
        for (auto& v : voices)
            if (v.active && v.sustained) { v.sustained = false; v.env.noteOff(); }
}

void VoiceManager::allOff()
{
    stackSize = 0;
    pedal = false;
    for (auto& v : voices) if (v.active) v.killing = true;
}

void VoiceManager::render (juce::AudioBuffer<float>& out, int start, int num, const VoiceSettings& s)
{
    const float killStep = 1.0f / (float) (0.005 * sampleRate);
    const float glideCoeff = s.glide > 0.001f ? 1.0f - std::exp (-1.0f / (float) (s.glide * 0.25 * sampleRate)) : 1.0f;

    for (auto& v : voices)
    {
        if (! v.active) continue;
        v.env.setParameters (s.adsr);

        const auto& smp = *v.sample;
        const int length = smp.data.getNumSamples();
        const bool looped = smp.loopEnd > smp.loopStart;
        const int loopLength = smp.loopEnd - smp.loopStart;
        const float* left = smp.data.getReadPointer (0);
        const float* right = smp.data.getReadPointer (smp.data.getNumChannels() > 1 ? 1 : 0);
        double step = 0;

        for (int i = 0; i < num; ++i)
        {
            v.current += (v.target - v.current) * glideCoeff;
            if (i % 16 == 0)
            {
                const float semis = v.current + (float) s.transpose + s.pitch + s.bend + v.detune - (float) smp.root;
                step = std::pow (2.0, semis / 12.0) * smp.rate / sampleRate;
            }

            const int index = (int) v.position;
            const float t = (float) (v.position - index);
            auto at = [&] (const float* d, int n)
            {
                if (looped && n >= smp.loopEnd) n -= loopLength;
                return d[juce::jlimit (0, length - 1, n)];
            };
            auto hermite = [&] (const float* d)
            {
                const float a = at (d, index - 1), b = at (d, index), c = at (d, index + 1), e = at (d, index + 2);
                const float c1 = 0.5f * (c - a), c2 = a - 2.5f * b + 2.0f * c - 0.5f * e, c3 = 0.5f * (e - a) + 1.5f * (b - c);
                return ((c3 * t + c2) * t + c1) * t + b;
            };

            float amp = v.env.getNextSample() * v.gain * v.fade;
            if (! looped) amp *= juce::jlimit (0.0f, 1.0f, (float) (length - v.position) / 256.0f);
            out.addSample (0, start + i, hermite (left) * amp);
            out.addSample (1, start + i, hermite (right) * amp);

            v.position += step;
            if (looped)
                while (v.position >= smp.loopEnd) v.position -= loopLength;
            if (v.killing) v.fade -= killStep;

            if (! v.env.isActive() || v.fade <= 0.0f || (! looped && v.position >= length))
            {
                v.active = v.held = false;
                break;
            }
        }
    }
}
