#pragma once
#include <juce_core/juce_core.h>
#include <vector>

struct ParamDef { const char* id; const char* name; float min, max, def, skew; };

// Parametros continuos: una sola tabla para el plugin, los presets y la interfaz
inline const std::vector<ParamDef>& paramDefs()
{
    static const std::vector<ParamDef> defs {
        { "volume", "Volume", 0, 1, 0.75f, 1 },      { "pan", "Pan", -1, 1, 0, 1 },
        { "attack", "Attack", 0.001f, 5, 0.005f, 0.3f }, { "decay", "Decay", 0.01f, 8, 1.2f, 0.4f },
        { "sustain", "Sustain", 0, 1, 0.6f, 1 },     { "release", "Release", 0.01f, 8, 0.4f, 0.4f },
        { "reverb", "Reverb", 0, 1, 0.2f, 1 },       { "revsize", "Size", 0, 1, 0.8f, 1 },
        { "delay", "Delay", 0, 1, 0, 1 },            { "chorus", "Chorus", 0, 1, 0, 1 },
        { "comp", "Comp", 0, 1, 0.2f, 1 },           { "satur", "Saturation", 0, 1, 0, 1 },
        { "dist", "Distortion", 0, 1, 0, 1 },        { "eqlow", "EQ Low", -12, 12, 0, 1 },
        { "eqhigh", "EQ High", -12, 12, 0, 1 },      { "width", "Width", 0, 2, 1, 1 },
        { "cutoff", "Cutoff", 20, 20000, 20000, 0.3f }, { "reso", "Resonance", 0.3f, 8, 0.707f, 0.5f },
        { "pitch", "Pitch", -12, 12, 0, 1 },         { "glide", "Glide", 0, 2, 0, 0.4f },
        { "humanize", "Humanize", 0, 1, 0.1f, 1 },   { "octave", "Octave", -3, 3, 0, 1 },
        { "transpose", "Transpose", -12, 12, 0, 1 } };
    return defs;
}

struct Preset { juce::String name, category; int index = 0, timbre = 0; };

inline std::vector<Preset> makeFactoryPresets()
{
    struct Cat { const char* name; int count, timbre; };
    const Cat cats[] = { {"Keys",45,0}, {"Chords",30,0}, {"Pads",40,2}, {"Plucks",35,1}, {"Leads",30,1},
        {"Synths",35,1}, {"Vintage Tape",25,2}, {"Acoustic",20,0}, {"Effected",20,2}, {"Lo-Fi",20,0},
        {"Pianos",40,0}, {"Rhodes",35,0}, {"Bells",30,3}, {"Ambient",35,2}, {"Textures",30,2}, {"Experimental",30,3} };
    const char* pianos[] = { "Trap Premium", "Melodico", "Gospel", "Rnb", "Vintage", "Cloud", "Dream", "Duro",
                             "Suave", "Urbano", "Sentimental", "Romantico" };
    const char* moods[] = { "Noche", "Cielo", "Urbano", "Dorado", "Suave", "Oscuro", "Neon", "Lluvia", "Fuego", "Luna" };

    std::vector<Preset> list;
    for (const auto& c : cats)
        for (int i = 0; i < c.count; ++i)
        {
            juce::String name = juce::String (c.name) + " " + moods[i % 10] + " " + juce::String (i / 10 + 1);
            if (juce::String (c.name) == "Keys" && i < 12) name = juce::String ("Piano ") + pianos[i];
            list.push_back ({ name, c.name, (int) list.size(), c.timbre });
        }
    return list;    // 500
}
