#pragma once
#include <JuceHeader.h>
#include <vector>
#include <algorithm>
#include <random>

enum class ArpMode { Up = 0, Down, UpDown, Random, Chord };

/**
    Tempo-synced arpeggiator. Feed it held-note information from the MIDI
    stream; call advance() once per audio block with the number of samples
    elapsed, and it will emit note-on/note-off events into the supplied
    MidiBuffer at the correct sub-division boundaries.
*/
class Arpeggiator
{
public:
    void setSampleRate (double sr) { sampleRate = sr; }
    void setEnabled (bool e)       { enabled = e; if (! e) reset(); }
    void setMode (ArpMode m)       { mode = m; }
    void setLatch (bool l)         { latch = l; }
    void setRateHz (double hz)     { stepPeriodSamples = sampleRate / juce::jmax (0.01, hz); }
    void setOctaveRange (int oct)  { octaveRange = juce::jlimit (1, 4, oct); }
    void setGate (float g)         { gate = juce::jlimit (0.05f, 1.0f, g); }
    void setSwing (float s)        { swing = juce::jlimit (0.0f, 0.75f, s); }

    void noteOn (int note, float velocity)
    {
        if (! latch)
            heldNotes.erase (std::remove_if (heldNotes.begin(), heldNotes.end(),
                [] (auto&) { return false; }), heldNotes.end());

        heldNotes.push_back ({ note, velocity });
        rebuildPattern();
    }

    void noteOff (int note)
    {
        if (latch) return; // in latch mode notes keep playing until re-triggered
        heldNotes.erase (std::remove_if (heldNotes.begin(), heldNotes.end(),
            [note] (const HeldNote& h) { return h.note == note; }), heldNotes.end());
        rebuildPattern();
    }

    void clearAll()
    {
        heldNotes.clear();
        pattern.clear();
        reset();
    }

    /** Call once per block. Emits noteOn/noteOff MIDI messages with sample offsets. */
    void advance (int numSamples, juce::MidiBuffer& midiOut)
    {
        if (! enabled || pattern.empty())
            return;

        int samplesLeft = numSamples;
        int offset = 0;

        while (samplesLeft > 0)
        {
            const double thisStepLen = stepPeriodSamples *
                (stepIndexIsOdd() ? (1.0 + swing) : (1.0 - swing * 0.5));

            const int samplesToNextEvent = (int) std::ceil (thisStepLen - samplePos);
            const int chunk = juce::jmin (samplesLeft, samplesToNextEvent);

            samplePos += chunk;
            offset += chunk;
            samplesLeft -= chunk;

            if (samplePos >= thisStepLen)
            {
                samplePos = 0.0;

                // Turn off previous note(s)
                for (int n : currentlySounding)
                    midiOut.addEvent (juce::MidiMessage::noteOff (1, n), offset);
                currentlySounding.clear();

                // Advance to next step
                stepCounter = (stepCounter + 1) % (int) pattern.size();
                const auto& step = pattern[(size_t) stepCounter];

                for (auto& n : step)
                {
                    midiOut.addEvent (juce::MidiMessage::noteOn (1, n.note, n.velocity), offset);
                    currentlySounding.push_back (n.note);
                }
            }
        }
    }

private:
    struct HeldNote { int note; float velocity; };

    bool stepIndexIsOdd() const { return (stepCounter % 2) == 1; }

    void rebuildPattern()
    {
        pattern.clear();
        if (heldNotes.empty()) return;

        std::vector<HeldNote> sorted = heldNotes;
        std::sort (sorted.begin(), sorted.end(),
            [] (const HeldNote& a, const HeldNote& b) { return a.note < b.note; });

        std::vector<HeldNote> expanded;
        for (int oct = 0; oct < octaveRange; ++oct)
            for (auto& n : sorted)
                expanded.push_back ({ n.note + 12 * oct, n.velocity });

        switch (mode)
        {
            case ArpMode::Up:
                for (auto& n : expanded) pattern.push_back ({ n });
                break;
            case ArpMode::Down:
                std::reverse (expanded.begin(), expanded.end());
                for (auto& n : expanded) pattern.push_back ({ n });
                break;
            case ArpMode::UpDown:
            {
                for (auto& n : expanded) pattern.push_back ({ n });
                for (auto it = expanded.rbegin() + 1; it + 1 != expanded.rend(); ++it)
                    pattern.push_back ({ *it });
                break;
            }
            case ArpMode::Random:
            {
                std::shuffle (expanded.begin(), expanded.end(), rng);
                for (auto& n : expanded) pattern.push_back ({ n });
                break;
            }
            case ArpMode::Chord:
                pattern.push_back (expanded);
                break;
        }
    }

    void reset()
    {
        stepCounter = -1;
        samplePos = 0.0;
        currentlySounding.clear();
    }

    double sampleRate = 44100.0;
    double stepPeriodSamples = 44100.0 * 0.25;
    double samplePos = 0.0;
    int stepCounter = -1;

    bool enabled = false;
    bool latch = false;
    ArpMode mode = ArpMode::Up;
    int octaveRange = 1;
    float gate = 0.7f;
    float swing = 0.0f;

    std::vector<HeldNote> heldNotes;
    std::vector<std::vector<HeldNote>> pattern;
    std::vector<int> currentlySounding;

    std::mt19937 rng { std::random_device{}() };
};
