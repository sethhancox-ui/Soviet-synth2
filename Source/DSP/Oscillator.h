#pragma once
#include <JuceHeader.h>
#include <random>

/**
    Waveform choices exposed to the host / GUI.
    Saw, Square and Triangle are PolyBLEP band-limited to avoid aliasing.
    Sine is pure. Noise is white noise (per-oscillator so it can be
    detuned/mixed like any other source, giving "tape hiss" style pads).
*/
enum class OscWaveform
{
    Saw = 0,
    Square,
    Triangle,
    Sine,
    Pulse,
    Noise
};

/**
    A single analogue-modelled oscillator.

    Design notes:
    - PolyBLEP (Polynomial Band-Limited Step) is used instead of naive
      naive sawtooth/square generation to remove aliasing without the
      CPU cost of oversampling every oscillator.
    - "Drift" simulates the slow pitch wobble of an uncalibrated Soviet
      analogue VCO: a slow random walk applied to the phase increment.
    - PWM (pulse-width modulation) is supported for Square/Pulse shapes.
*/
class AnalogOscillator
{
public:
    AnalogOscillator() = default;

    void prepare (double sampleRate)
    {
        sr = sampleRate;
        phase = 0.0;
        driftValue = 0.0;
        driftTarget = 0.0;
        driftCounter = 0;
    }

    void setWaveform (OscWaveform w)       { waveform = w; }
    void setPulseWidth (float pw)          { pulseWidth = juce::jlimit (0.02f, 0.98f, pw); }

    /** driftAmount: 0 = perfectly stable, 1 = wobbly vintage Soviet VCO */
    void setDriftAmount (float amt)        { driftAmount = amt; }

    /** Advance one sample and return the raw (unscaled, -1..1) output. */
    float renderSample (double frequencyHz)
    {
        if (driftAmount > 0.0001f)
            updateDrift();

        const double driftedFreq = frequencyHz * (1.0 + driftValue * driftAmount * 0.01);
        const double inc = driftedFreq / sr;

        float out = 0.0f;

        switch (waveform)
        {
            case OscWaveform::Sine:
                out = (float) std::sin (phase * juce::MathConstants<double>::twoPi);
                break;

            case OscWaveform::Saw:
            {
                out = (float) (2.0 * phase - 1.0);
                out -= polyBlep (phase, inc);
                break;
            }

            case OscWaveform::Square:
            case OscWaveform::Pulse:
            {
                const double width = (waveform == OscWaveform::Pulse) ? pulseWidth : 0.5;
                out = phase < width ? 1.0f : -1.0f;
                out += polyBlep (phase, inc);
                double shiftedPhase = phase + (1.0 - width);
                if (shiftedPhase >= 1.0) shiftedPhase -= 1.0;
                out -= polyBlep (shiftedPhase, inc);
                break;
            }

            case OscWaveform::Triangle:
            {
                // Integrate a PolyBLEP square wave for a band-limited triangle.
                double sq = phase < 0.5 ? 1.0 : -1.0;
                sq += polyBlep (phase, inc);
                double shifted = phase + 0.5;
                if (shifted >= 1.0) shifted -= 1.0;
                sq -= polyBlep (shifted, inc);

                triIntegrator = (float) (inc * sq * 4.0 + (1.0 - inc) * triIntegrator);
                out = triIntegrator;
                break;
            }

            case OscWaveform::Noise:
                out = noiseDist (rng);
                break;
        }

        phase += inc;
        if (phase >= 1.0)
            phase -= 1.0;

        return out;
    }

    void resetPhase (float initialPhase01 = 0.0f) { phase = initialPhase01; }

private:
    double polyBlep (double t, double dt)
    {
        if (t < dt)
        {
            t /= dt;
            return (float) (t + t - t * t - 1.0);
        }
        else if (t > 1.0 - dt)
        {
            t = (t - 1.0) / dt;
            return (float) (t * t + t + t + 1.0);
        }
        return 0.0;
    }

    void updateDrift()
    {
        // Slow random-walk LFO-ish wander, recalculated every ~0.5s worth
        // of samples, smoothed in between — recreates the thermal /
        // component-tolerance drift of an unstabilised Soviet oscillator.
        if (--driftCounter <= 0)
        {
            driftCounter = (int) (sr * 0.5);
            driftTarget = driftDist (rng);
        }
        driftValue += (driftTarget - driftValue) * 0.0005;
    }

    double sr = 44100.0;
    double phase = 0.0;
    float triIntegrator = 0.0f;

    OscWaveform waveform = OscWaveform::Saw;
    float pulseWidth = 0.5f;
    float driftAmount = 0.0f;

    double driftValue = 0.0;
    double driftTarget = 0.0;
    int driftCounter = 0;

    std::mt19937 rng { std::random_device{}() };
    std::uniform_real_distribution<double> noiseDist { -1.0, 1.0 };
    std::uniform_real_distribution<double> driftDist { -1.0, 1.0 };
};
