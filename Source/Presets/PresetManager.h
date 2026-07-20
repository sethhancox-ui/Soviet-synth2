#pragma once
#include <JuceHeader.h>
#include <vector>

/** Metadata + parameter snapshot for a single factory or user preset. */
struct SovietPreset
{
    juce::String name;          // Cyrillic display name, e.g. "Красная Ночь"
    juce::String category;      // Bass / Lead / Pad / Post Punk / Cassette / etc.
    juce::String tags;          // comma separated
    juce::String description;
    juce::String author = "GlavZvukProm";
    juce::String version = "1.0";

    /** Parameter ID -> normalised value (0..1) or raw value depending on param. */
    std::map<juce::String, float> paramValues;
};

/**
    Owns the factory preset bank and (later) user preset save/load to disk.
    Stage 1 ships a curated set of ~10 factory presets defined in code;
    the architecture supports growing this to 500+ via external .xml/.json
    banks without changing the API.
*/
class PresetManager
{
public:
    PresetManager (juce::AudioProcessorValueTreeState& state);

    int getNumPresets() const                          { return (int) presets.size(); }
    const SovietPreset& getPreset (int index) const     { return presets[(size_t) index]; }
    juce::StringArray getPresetNames() const;
    juce::StringArray getCategories() const;

    void loadPreset (int index);
    int  getCurrentPresetIndex() const                  { return currentIndex; }

private:
    void buildFactoryBank();

    juce::AudioProcessorValueTreeState& apvts;
    std::vector<SovietPreset> presets;
    int currentIndex = 0;
};
