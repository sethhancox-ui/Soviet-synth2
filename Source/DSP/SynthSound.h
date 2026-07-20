#pragma once
#include <JuceHeader.h>

/** A single "instrument" — here the whole synth responds to every note/channel. */
class SovietSynthSound : public juce::SynthesiserSound
{
public:
    bool appliesToNote (int) override        { return true; }
    bool appliesToChannel (int) override     { return true; }
};
