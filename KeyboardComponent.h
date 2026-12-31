#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

class KeyboardComponent : public juce::MidiKeyboardComponent
{
public:
    explicit KeyboardComponent (juce::MidiKeyboardState& s)
        : juce::MidiKeyboardComponent (s, juce::MidiKeyboardComponent::horizontalKeyboard)
    {
        setAvailableRange (36, 96);
        setKeyWidth (32.0f);
        setScrollButtonsVisible (false);
        setColour (keyDownOverlayColourId, juce::Colour (0xffe0141f));
        setColour (mouseOverKeyOverlayColourId, juce::Colour (0x55e0141f));
    }
};
