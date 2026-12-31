#pragma once
#include <juce_core/juce_core.h>
class SkyKeysProcessor;

namespace StateManager
{
    void save (SkyKeysProcessor&, juce::MemoryBlock&);
    void restore (SkyKeysProcessor&, const void* data, int size);
}
