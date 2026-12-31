#include "PluginEditor.h"

static const juce::Colour red (0xffe0141f), panel (0xff121215);

SkyLook::SkyLook()
{
    setColour (juce::TextButton::buttonColourId, panel);
    setColour (juce::TextButton::buttonOnColourId, red);
    setColour (juce::ComboBox::backgroundColourId, panel);
    setColour (juce::TextEditor::backgroundColourId, panel);
    setColour (juce::PopupMenu::backgroundColourId, panel);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, red);
}

void SkyLook::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos,
                                float start, float end, juce::Slider&)
{
    auto area = juce::Rectangle<int> (x, y, w, h).toFloat().reduced (4.0f);
    const float radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f;
    const auto c = area.getCentre();
    const float angle = start + pos * (end - start);
    juce::Path track, value;
    track.addCentredArc (c.x, c.y, radius, radius, 0, start, end, true);
    value.addCentredArc (c.x, c.y, radius, radius, 0, start, angle, true);
    g.setColour (juce::Colour (0xff333338));
    g.strokePath (track, juce::PathStrokeType (3.0f));
    g.setColour (red);
    g.strokePath (value, juce::PathStrokeType (3.0f));
    const float r = radius - 6.0f;
    g.setGradientFill ({ juce::Colour (0xff9a9aa0), c.x, c.y - r, juce::Colour (0xff1c1c20), c.x, c.y + r, false });
    g.fillEllipse (c.x - r, c.y - r, 2 * r, 2 * r);
    g.setColour (juce::Colours::white);
    g.drawLine ({ c.getPointOnCircumference (r * 0.35f, angle), c.getPointOnCircumference (r, angle) }, 2.5f);
}

Knob::Knob (SkyKeysProcessor& p, const juce::String& paramID) : processor (p), id (paramID)
{
    setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
    setPopupDisplayEnabled (true, false, nullptr);
    label.setText (p.state.getParameter (paramID)->getName (20).toUpperCase(), juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (p.state, paramID, *this);
}

void Knob::mouseDown (const juce::MouseEvent& e)
{
    if (! e.mods.isPopupMenu()) { juce::Slider::mouseDown (e); return; }
    juce::PopupMenu menu;
    auto* proc = &processor;
    const auto param = id;
    menu.addItem ("MIDI Learn (mueve un control)", [proc, param] { proc->learn (param); });
    menu.addItem ("Borrar asignacion MIDI", [proc, param] { proc->forget (param); });
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this));
}

// Orden de perillas: 6 principales, 10 efectos, cutoff/reso, pitch/glide/humanize/octave/transpose
static const char* knobOrder[] = { "volume","pan","attack","decay","sustain","release",
    "reverb","revsize","delay","chorus","comp","satur","dist","eqlow","eqhigh","width",
    "cutoff","reso", "pitch","glide","humanize","octave","transpose" };

SkyContent::SkyContent (SkyKeysProcessor& p) : processor (p), browser (p.presets), keyboard (p.keyboardState)
{
    for (auto* id : knobOrder)
    {
        auto* k = knobs.add (new Knob (p, id));
        addAndMakeVisible (k);
        addAndMakeVisible (k->label);
    }
    for (auto* c : std::initializer_list<juce::Component*> { &browser, &keyboard, &previous, &next, &fav,
                                                             &save, &importButton, &mono, &fx, &filterType, &title })
        addAndMakeVisible (c);

    title.setJustificationType (juce::Justification::centred);
    mono.setClickingTogglesState (true);
    fx.setClickingTogglesState (true);
    filterType.addItemList ({ "Low Pass", "High Pass" }, 1);
    monoAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (p.state, "mono", mono);
    fxAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (p.state, "fxon", fx);
    filterAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (p.state, "ftype", filterType);

    previous.onClick = [this] { processor.presets.step (-1); };
    next.onClick = [this] { processor.presets.step (1); };
    fav.onClick = [this] { processor.presets.toggleFavorite(); browser.refresh(); };
    save.onClick = [this]
    {
        PresetManager::folder().createDirectory();
        chooser = std::make_unique<juce::FileChooser> ("Guardar preset", PresetManager::folder(), "*.skpreset");
        chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting,
            [this] (const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (file == juce::File()) return;
                processor.presets.save (file.withFileExtension ("skpreset"));
                browser.refresh();
            });
    };
    importButton.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser> ("Importar samples", juce::File(), "*.wav");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles
                              | juce::FileBrowserComponent::canSelectMultipleItems,
            [this] (const juce::FileChooser& fc) { processor.presets.importSamples (fc.getResults()); });
    };
    setSize (1200, 660);
    startTimerHz (15);
}

void SkyContent::timerCallback()
{
    const auto& name = processor.presets.currentName;
    if (title.getText() != name) { title.setText (name, juce::dontSendNotification); browser.repaint(); }
    fav.setToggleState (processor.presets.isFavorite (name), juce::dontSendNotification);
    mono.setButtonText (mono.getToggleState() ? "MONO" : "POLY");
}

void SkyContent::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff070708));
    g.setGradientFill ({ red.withAlpha (0.35f), 560, 210, juce::Colours::transparentBlack, 560, 470, true });
    g.fillRect (300, 60, 520, 390);

    auto box = [&g] (juce::Rectangle<int> r, const juce::String& heading)
    {
        g.setColour (panel.withAlpha (0.9f));
        g.fillRoundedRectangle (r.toFloat(), 10.0f);
        g.setColour (juce::Colour (0xff55555c));
        g.drawRoundedRectangle (r.toFloat(), 10.0f, 1.0f);
        g.setColour (juce::Colours::white);
        g.setFont (juce::Font (juce::FontOptions (15.0f, juce::Font::bold)));
        g.drawText (heading, r.removeFromTop (26), juce::Justification::centred);
    };
    box ({ 640, 62, 550, 120 }, "CONTROLES PRINCIPALES");
    box ({ 640, 190, 550, 210 }, "EFECTOS AVANZADOS");
    box ({ 640, 408, 550, 120 }, "FILTRO, PITCH Y MODOS");

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (58.0f, juce::Font::bold | juce::Font::italic)));
    g.drawText ("SKY KEYS", 300, 190, 330, 64, juce::Justification::centred);
    g.setColour (red);
    g.setFont (juce::Font (juce::FontOptions (40.0f, juce::Font::italic)));
    g.drawText ("Dj Tony", 300, 250, 330, 46, juce::Justification::centred);
    for (int i = 0; i < 33; ++i)    // marca propia: onda de sonido
    {
        const float h = 6.0f + 40.0f * std::abs (std::sin ((float) i * 0.55f)) * std::sin (3.14159f * (float) (i + 1) / 34.0f);
        g.fillRoundedRectangle (333.0f + (float) i * 8.0f, 350.0f - h * 0.5f, 4.0f, h, 2.0f);
    }
}

void SkyContent::resized()
{
    previous.setBounds (360, 14, 36, 34);
    title.setBounds (400, 14, 360, 34);
    next.setBounds (764, 14, 36, 34);
    fav.setBounds (860, 14, 70, 34);
    save.setBounds (940, 14, 80, 34);
    importButton.setBounds (1030, 14, 110, 34);
    browser.setBounds (10, 62, 280, 466);

    auto place = [this] (int index, int x, int y)
    {
        knobs[index]->setBounds (x, y, 66, 56);
        knobs[index]->label.setBounds (x - 8, y + 54, 82, 18);
    };
    for (int i = 0; i < 6; ++i)  place (i, 660 + i * 88, 92);
    for (int i = 0; i < 10; ++i) place (6 + i, 672 + (i % 5) * 104, 218 + (i / 5) * 76);
    fx.setBounds (1110, 196, 70, 22);
    for (int i = 0; i < 7; ++i)  place (16 + i, 646 + i * 67, 436);
    filterType.setBounds (660, 510, 130, 16);
    mono.setBounds (1115, 450, 68, 34);
    keyboard.setBounds (10, 540, 1180, 110);
    keyboard.setKeyWidth (1180.0f / 36.0f);
}

SkyKeysEditor::SkyKeysEditor (SkyKeysProcessor& p) : AudioProcessorEditor (p), processor (p)
{
    setLookAndFeel (&look);
    content = std::make_unique<SkyContent> (p);
    addAndMakeVisible (*content);
    setResizable (true, true);
    setResizeLimits (900, 495, 1800, 990);
    getConstrainer()->setFixedAspectRatio (1200.0 / 660.0);
    setSize (1200, 660);
}

void SkyKeysEditor::resized()
{
    if (content != nullptr)
        content->setTransform (juce::AffineTransform::scale ((float) getWidth() / 1200.0f));
}

bool SkyKeysEditor::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (auto& f : files) if (f.endsWithIgnoreCase (".wav")) return true;
    return false;
}

void SkyKeysEditor::filesDropped (const juce::StringArray& files, int, int)
{
    juce::Array<juce::File> list;
    for (auto& f : files) if (f.endsWithIgnoreCase (".wav")) list.add (juce::File (f));
    processor.presets.importSamples (list);
}
