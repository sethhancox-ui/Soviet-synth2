#pragma once
#include <JuceHeader.h>
#include "Oscillator.h"
#include "SynthSound.h"

/**
    One polyphonic voice of Sputnik-1980.

    Signal path:
        Osc 1 ─┐
        Osc 2 ─┼─► mix ─► SVF filter (env + key-track + LFO mod) ─► amp env ─► out
        Noise ─┘

    A single shared vibrato/PWM LFO is passed in per-block from the processor
    so all voices stay phase-locked (typical of analogue Soviet polysynths
    that shared one LFO board across voice cards).

    Polyphony is managed manually by the processor (see SovietSynthEngine) —
    this class does NOT inherit from juce::SynthesiserVoice because voices
    here need the shared LFO value pushed in every block, which the stock
    juce::Synthesiser render loop has no hook for.
*/
class SovietSynthVoice
{
public:
    SovietSynthVoice() = default;

    void prepare (double sampleRate)
    {
        sr = sampleRate;
        osc1.prepare (sampleRate);
        osc2.prepare (sampleRate);
        noiseOsc.prepare (sampleRate);
        noiseOsc.setWaveform (OscWaveform::Noise);

        filter.prepare ({ sampleRate, 512, 1 });
        filter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

        ampEnv.setSampleRate (sampleRate);
        filterEnv.setSampleRate (sampleRate);
    }

    void startNote (int midiNoteNumber, float velocity)
    {
        active = true;
        currentVelocity = velocity;
        noteFrequency = juce::MidiMessage::getMidiNoteInHertz (midiNoteNumber);
        currentMidiNote = midiNoteNumber;

        osc1.resetPhase (0.0f);
        osc2.resetPhase (0.25f); // slight phase offset for a fuller unison-like blend

        ampEnv.noteOn();
        filterEnv.noteOn();
    }

    void stopNote (bool allowTailOff)
    {
        if (allowTailOff)
        {
            ampEnv.noteOff();
            filterEnv.noteOff();
        }
        else
        {
            active = false;
            ampEnv.reset();
            filterEnv.reset();
        }
    }

    void setPitchWheel (int newPitchWheelValue)
    {
        // +/- 2 semitones default bend range
        pitchBendSemitones = ((newPitchWheelValue - 8192) / 8192.0f) * 2.0f;
    }

    bool isVoiceActive() const       { return active && ampEnv.isActive(); }
    bool isFree() const              { return ! active && ! ampEnv.isActive(); }
    int  getCurrentNote() const      { return currentMidiNote; }

    // ---- Parameters pushed in from the processor once per block ----------
    struct VoiceParams
    {
        OscWaveform osc1Wave = OscWaveform::Saw;
        OscWaveform osc2Wave = OscWaveform::Square;
        float osc2SemitoneOffset = -12.0f;
        float osc2FineCents = 6.0f;
        float oscMix = 0.5f;          // 0 = osc1 only, 1 = osc2 only
        float noiseLevel = 0.0f;
        float driftAmount = 0.15f;    // vintage instability, 0..1
        float pulseWidth = 0.5f;

        float filterCutoffHz = 2000.0f;
        float filterResonance = 0.3f;
        float filterEnvAmount = 0.5f; // -1..1
        float filterKeyTrack = 0.5f;  // 0..1
        int   filterType = 0;         // 0=LP 1=HP 2=BP

        juce::ADSR::Parameters ampADSR   { 0.01f, 0.25f, 0.7f, 0.4f };
        juce::ADSR::Parameters filtADSR  { 0.005f, 0.3f, 0.3f, 0.5f };

        float lfoToPitchSemis = 0.0f;   // vibrato depth from shared LFO
        float lfoToPWM = 0.0f;
        float lfoToCutoff = 0.0f;       // 0..1 -> mapped to Hz range in render

        float outputGain = 0.8f;
        float driveAmount = 0.0f;       // pre-filter analogue saturation
    };

    void setParams (const VoiceParams& p) { params = p; }

    void renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample,
                          int numSamples, float sharedLfoValue)
    {
        ampEnv.setParameters (params.ampADSR);
        filterEnv.setParameters (params.filtADSR);

        osc1.setWaveform (params.osc1Wave);
        osc2.setWaveform (params.osc2Wave);
        osc1.setDriftAmount (params.driftAmount);
        osc2.setDriftAmount (params.driftAmount);

        const float pwmMod = juce::jlimit (0.02f, 0.98f,
            params.pulseWidth + sharedLfoValue * params.lfoToPWM * 0.45f);
        osc1.setPulseWidth (pwmMod);
        osc2.setPulseWidth (pwmMod);

        for (int i = 0; i < numSamples; ++i)
        {
            const float vibratoSemis = sharedLfoValue * params.lfoToPitchSemis;
            const float totalSemis = pitchBendSemitones + vibratoSemis;
            const double freq1 = noteFrequency * std::pow (2.0, totalSemis / 12.0);
            const double freq2 = noteFrequency * std::pow (2.0,
                (totalSemis + params.osc2SemitoneOffset + params.osc2FineCents / 100.0) / 12.0);

            const float s1 = osc1.renderSample (freq1);
            const float s2 = osc2.renderSample (freq2);
            const float sn = params.noiseLevel > 0.0001f ? noiseOsc.renderSample (freq1) : 0.0f;

            float mixed = s1 * (1.0f - params.oscMix) + s2 * params.oscMix;
            mixed += sn * params.noiseLevel;

            // Simple analogue-style soft saturation before the filter.
            if (params.driveAmount > 0.001f)
            {
                const float d = 1.0f + params.driveAmount * 4.0f;
                mixed = std::tanh (mixed * d) / std::tanh (d);
            }

            const float envFilt = filterEnv.getNextSample();
            const float envAmp  = ampEnv.getNextSample();

            // Key tracking: higher notes push cutoff up proportionally.
            const float keyTrackHz = (float) noteFrequency * params.filterKeyTrack;
            float cutoff = params.filterCutoffHz
                         + keyTrackHz
                         + envFilt * params.filterEnvAmount * 8000.0f
                         + sharedLfoValue * params.lfoToCutoff * 4000.0f;
            cutoff = juce::jlimit (20.0f, (float) (sr * 0.45), cutoff);

            filter.setCutoffFrequency (cutoff);
            filter.setResonance (juce::jlimit (0.1f, 0.99f, params.filterResonance));
            filter.setType (params.filterType == 0 ? juce::dsp::StateVariableTPTFilterType::lowpass
                           : params.filterType == 1 ? juce::dsp::StateVariableTPTFilterType::highpass
                                                     : juce::dsp::StateVariableTPTFilterType::bandpass);

            float filtered = filter.processSample (0, mixed);

            const float sample = filtered * envAmp * currentVelocity * params.outputGain;

            for (int ch = 0; ch < outputBuffer.getNumChannels(); ++ch)
                outputBuffer.addSample (ch, startSample + i, sample);

            if (! ampEnv.isActive())
            {
                active = false;
                break;
            }
        }
    }

private:
    bool active = false;
    double sr = 44100.0;
    double noteFrequency = 440.0;
    int currentMidiNote = 60;
    float currentVelocity = 1.0f;
    float pitchBendSemitones = 0.0f;

    AnalogOscillator osc1, osc2, noiseOsc;
    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::ADSR ampEnv, filterEnv;

    VoiceParams params;
};
