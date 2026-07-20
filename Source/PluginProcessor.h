#pragma once
#include <JuceHeader.h>
#include "DSP/SynthVoice.h"
#include "DSP/Arpeggiator.h"
#include "Presets/PresetManager.h"

/**
    SOVIET SYNTH — "Sputnik-1980"
    Stage 1 core engine: 2 oscillators + noise per voice, SVF filter,
    dual ADSR, one shared LFO, tape delay + reverb + drive, arpeggiator,
    8-voice polyphony.

    Everything is driven from a single juce::AudioProcessorValueTreeState
    so the GUI, host automation, and preset system all read/write the
    exact same parameter objects — no duplicated state, no sync bugs.
*/
class SovietSynthAudioProcessor : public juce::AudioProcessor
{
public:
    SovietSynthAudioProcessor();
    ~SovietSynthAudioProcessor() override = default;

    // ---- juce::AudioProcessor overrides -----------------------------------
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    int getNumPrograms() override { return juce::jmax (1, presetManager.getNumPresets()); }
    int getCurrentProgram() override { return presetManager.getCurrentPresetIndex(); }
    void setCurrentProgram (int index) override { presetManager.loadPreset (index); }
    const juce::String getProgramName (int index) override
    {
        return index < presetManager.getNumPresets() ? presetManager.getPreset (index).name : "";
    }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "PARAMS", createParameterLayout() };
    PresetManager presetManager { apvts };

private:
    static constexpr int kNumVoices = 8;

    std::array<SovietSynthVoice, kNumVoices> voices;
    Arpeggiator arpeggiator;

    // Shared LFO (one board feeding all voices, as on real Soviet polysynths)
    double lfoPhase = 0.0;
    float  currentLfoValue = 0.0f;

    // Effects
    juce::dsp::DelayLine<float> delayLine { 96000 };
    juce::dsp::Reverb reverb;
    float delaySmoothedFeedback = 0.35f;

    double currentSampleRate = 44100.0;

    int findFreeVoice() const;
    void updateVoiceParams();
    float renderLfoSample();
    void handleMidiEvent (const juce::MidiMessage& m);
    void applyEffects (juce::AudioBuffer<float>& buffer);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SovietSynthAudioProcessor)
};
