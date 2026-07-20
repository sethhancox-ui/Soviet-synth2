#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "GUI/SovietLookAndFeel.h"

/**
    Soviet-industrial control panel for Sputnik-1980.

    Stage 1 layout: OSCILLATOR / FILTER / ENVELOPE / LFO / EFFECTS / ARP rows
    of Bakelite-style knobs, a preset browser, and a title plate with a
    decorative star motif. Later stages add the oscilloscope, spectrum
    analyser, VU meter and full patch browser called for in the brief.
*/
class SovietSynthAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SovietSynthAudioProcessorEditor (SovietSynthAudioProcessor&);
    ~SovietSynthAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // Helper that builds a labelled rotary knob bound to an APVTS parameter.
    struct KnobWithLabel
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    std::unique_ptr<KnobWithLabel> makeKnob (const juce::String& paramID, const juce::String& cyrillicLabel);
    void addKnobToPanel (juce::Component& panel, KnobWithLabel& knob);

    SovietSynthAudioProcessor& processor;
    SovietLookAndFeel lookAndFeel;

    // Panels (drawn as recessed military-green plates)
    juce::Component oscPanel, filterPanel, envPanel, lfoPanel, fxPanel, arpPanel;

    std::vector<std::unique_ptr<KnobWithLabel>> knobs;

    juce::ComboBox osc1WaveBox, osc2WaveBox, filterTypeBox, lfoWaveBox, arpModeBox, presetBox;
    juce::Label osc1WaveLabel, osc2WaveLabel, filterTypeLabel, lfoWaveLabel, arpModeLabel, presetLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> osc1WaveAttach, osc2WaveAttach,
        filterTypeAttach, lfoWaveAttach, arpModeAttach;

    juce::ToggleButton arpOnButton { "ВКЛ" }, arpLatchButton { "УДЕРЖ" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> arpOnAttach, arpLatchAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SovietSynthAudioProcessorEditor)
};
