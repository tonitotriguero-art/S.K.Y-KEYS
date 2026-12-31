#include "PresetManager.h"

juce::File PresetManager::folder()
{
    return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("SkyKeys");
}

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s, SamplerEngine& e) : state (s), engine (e)
{
    folder().getChildFile ("favorites.txt").readLines (favorites);
    load (0);
}

void PresetManager::setValue (const juce::String& id, float value)
{
    if (auto* p = state.getParameter (id))
        p->setValueNotifyingHost (p->convertTo0to1 (value));
}

// Busca WAV en Documentos/SkyKeys/Samples/<Categoria>/<Nombre>/ ; si no hay, sonido generado
void PresetManager::useSamples (int timbre)
{
    juce::Array<juce::File> files;
    if (juce::isPositiveAndBelow (current, (int) factory.size()))
    {
        const auto& preset = factory[(size_t) current];
        folder().getChildFile ("Samples").getChildFile (preset.category).getChildFile (preset.name)
                .findChildFiles (files, juce::File::findFiles, false, "*.wav");
    }
    auto set = samples.loadFiles (files);
    engine.setSampleSet (set != nullptr ? set : SampleManager::makeFallback (timbre));
}

void PresetManager::load (int index)
{
    current = juce::jlimit (0, (int) factory.size() - 1, index);
    const auto& preset = factory[(size_t) current];
    currentName = preset.name;
    sampleFiles.clear();

    juce::Random r (1000 + preset.index);
    auto range = [&r] (float a, float b) { return a + (b - a) * r.nextFloat(); };
    for (const auto& d : paramDefs())
        if (juce::String (d.id) != "volume") setValue (d.id, d.def);
    setValue ("mono", preset.category == "Leads" ? 1.0f : 0.0f);
    setValue ("ftype", 0);
    setValue ("fxon", 1);

    const bool slow = preset.category == "Pads" || preset.category == "Ambient" || preset.category == "Textures";
    const bool short_ = preset.category == "Plucks" || preset.category == "Bells";
    setValue ("attack",  slow ? range (0.3f, 1.5f) : range (0.002f, 0.02f));
    setValue ("decay",   short_ ? range (0.2f, 0.9f) : range (1.0f, 3.0f));
    setValue ("sustain", slow ? range (0.7f, 1.0f) : short_ ? 0.0f : range (0.2f, 0.6f));
    setValue ("release", slow ? range (1.0f, 3.0f) : range (0.2f, 0.8f));
    setValue ("cutoff",  preset.category == "Lo-Fi" ? range (1500, 4000) : range (4000, 18000));
    setValue ("reverb",  range (0.05f, slow ? 0.7f : 0.35f));
    setValue ("chorus",  preset.category == "Rhodes" || slow ? range (0.3f, 0.8f) : 0.0f);
    setValue ("delay",   short_ || preset.category == "Effected" ? range (0.1f, 0.5f) : 0.0f);
    setValue ("satur",   preset.category == "Vintage Tape" || preset.category == "Lo-Fi" ? range (0.2f, 0.6f) : 0.0f);
    useSamples (preset.timbre);
}

void PresetManager::step (int delta)
{
    const int n = (int) factory.size();
    load ((current + delta + n) % n);
}

bool PresetManager::importSamples (const juce::Array<juce::File>& files)
{
    auto set = samples.loadFiles (files);
    if (set == nullptr) return false;
    engine.setSampleSet (set);
    sampleFiles.clear();
    for (auto& f : files) sampleFiles.add (f.getFullPathName());
    currentName = files.getFirst().getFileNameWithoutExtension();
    return true;
}

void PresetManager::restore (const juce::String& name, const juce::StringArray& paths)
{
    juce::Array<juce::File> files;
    for (auto& path : paths)
        if (juce::File::isAbsolutePath (path)) files.add (juce::File (path));

    current = 0;
    for (const auto& p : factory)
        if (p.name == name) current = p.index;

    auto set = samples.loadFiles (files);
    if (set != nullptr) { engine.setSampleSet (set); sampleFiles = paths; }
    else { sampleFiles.clear(); useSamples (factory[(size_t) current].timbre); }
    currentName = name.isNotEmpty() ? name : factory[0].name;
}

void PresetManager::save (const juce::File& file)
{
    auto tree = state.copyState();
    const bool factoryPreset = sampleFiles.isEmpty();
    tree.setProperty ("preset", factoryPreset ? currentName : file.getFileNameWithoutExtension(), nullptr);
    tree.setProperty ("samples", sampleFiles.joinIntoString ("\n"), nullptr);
    if (auto xml = tree.createXml()) xml->writeTo (file);
}

void PresetManager::loadUser (const juce::File& file)
{
    auto xml = juce::parseXML (file);
    if (xml == nullptr || ! xml->hasTagName (state.state.getType())) return;
    auto tree = juce::ValueTree::fromXml (*xml);
    state.replaceState (tree);
    restore (tree.getProperty ("preset").toString(),
             juce::StringArray::fromLines (tree.getProperty ("samples").toString()));
    currentName = file.getFileNameWithoutExtension();
}

void PresetManager::toggleFavorite()
{
    if (favorites.contains (currentName)) favorites.removeString (currentName);
    else favorites.add (currentName);
    folder().createDirectory();
    folder().getChildFile ("favorites.txt").replaceWithText (favorites.joinIntoString ("\n"));
}
