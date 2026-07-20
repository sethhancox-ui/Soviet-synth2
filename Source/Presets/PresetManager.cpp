#include "PresetManager.h"

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& state) : apvts (state)
{
    buildFactoryBank();
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (auto& p : presets) names.add (p.name);
    return names;
}

juce::StringArray PresetManager::getCategories() const
{
    juce::StringArray cats;
    for (auto& p : presets)
        if (! cats.contains (p.category))
            cats.add (p.category);
    return cats;
}

void PresetManager::loadPreset (int index)
{
    if (index < 0 || index >= (int) presets.size())
        return;

    currentIndex = index;
    const auto& preset = presets[(size_t) index];

    for (auto& [paramID, value] : preset.paramValues)
    {
        if (auto* param = apvts.getParameter (paramID))
        {
            const float normalised = param->convertTo0to1 (value);
            param->beginChangeGesture();
            param->setValueNotifyingHost (normalised);
            param->endChangeGesture();
        }
    }
}

// ----------------------------------------------------------------------
// Factory bank — Stage 1 ships a curated set of 10 presets spanning the
// core moods requested (post-punk bass/lead, cold pads, cassette texture,
// industrial pluck, arctic drone). Architecture supports growing this to
// 500+ by loading from an external .xml bank without any API changes —
// buildFactoryBank() would simply parse a bundled resource instead.
// ----------------------------------------------------------------------
void PresetManager::buildFactoryBank()
{
    auto add = [this] (juce::String name, juce::String category, juce::String tags,
                       juce::String description, std::map<juce::String, float> values)
    {
        SovietPreset p;
        p.name = std::move (name);
        p.category = std::move (category);
        p.tags = std::move (tags);
        p.description = std::move (description);
        p.paramValues = std::move (values);
        presets.push_back (std::move (p));
    };

    add ("\u041a\u0440\u0430\u0441\u043d\u0430\u044f \u041d\u043e\u0447\u044c", // Krasnaya Noch (Red Night)
        "Post Punk", "bass,dark,driving",
        "Growling detuned post-punk bass with tape drift and short filter decay.",
        {
            {"osc1Wave", 0}, {"osc2Wave", 0}, {"osc2Semi", -12}, {"osc2Fine", 8},
            {"oscMix", 0.45f}, {"noiseLevel", 0.02f}, {"drift", 0.3f}, {"driveAmount", 0.35f},
            {"filterCutoff", 900.0f}, {"filterResonance", 0.4f}, {"filterEnvAmount", 0.6f},
            {"filterKeyTrack", 0.5f}, {"filterType", 0},
            {"ampAttack", 0.005f}, {"ampDecay", 0.18f}, {"ampSustain", 0.55f}, {"ampRelease", 0.2f},
            {"filtAttack", 0.002f}, {"filtDecay", 0.15f}, {"filtSustain", 0.1f}, {"filtRelease", 0.2f},
            {"delayMix", 0.1f}, {"reverbMix", 0.15f}, {"masterVolume", 0.85f}
        });

    add ("\u041a\u0438\u043d\u043e \u041b\u0438\u0434", // Kino Lid
        "Lead", "lead,bright,80s",
        "Cutting mono-style lead with vibrato, inspired by 80s Leningrad synth-rock.",
        {
            {"osc1Wave", 1}, {"osc2Wave", 3}, {"osc2Semi", 0}, {"osc2Fine", 5},
            {"oscMix", 0.3f}, {"drift", 0.1f}, {"pulseWidth", 0.4f},
            {"filterCutoff", 4200.0f}, {"filterResonance", 0.35f}, {"filterEnvAmount", 0.3f},
            {"filterKeyTrack", 0.6f}, {"filterType", 0},
            {"ampAttack", 0.01f}, {"ampDecay", 0.3f}, {"ampSustain", 0.8f}, {"ampRelease", 0.3f},
            {"lfoRate", 5.5f}, {"lfoToPitch", 0.15f},
            {"delayTime", 0.3f}, {"delayFeedback", 0.3f}, {"delayMix", 0.25f},
            {"reverbMix", 0.2f}, {"masterVolume", 0.8f}
        });

    add ("\u041b\u0435\u0434\u044f\u043d\u043e\u0439 \u041f\u044d\u0434", // Ledyanoy Ped (Icy Pad)
        "Pad", "pad,cold,ambient",
        "Slow-attack detuned pad with heavy chorus-like drift and long reverb tail.",
        {
            {"osc1Wave", 0}, {"osc2Wave", 2}, {"osc2Semi", 7}, {"osc2Fine", -9},
            {"oscMix", 0.55f}, {"drift", 0.4f},
            {"filterCutoff", 2600.0f}, {"filterResonance", 0.2f}, {"filterEnvAmount", 0.15f},
            {"filterType", 0},
            {"ampAttack", 1.4f}, {"ampDecay", 1.0f}, {"ampSustain", 0.85f}, {"ampRelease", 2.5f},
            {"lfoRate", 0.4f}, {"lfoToCutoff", 0.25f},
            {"reverbSize", 0.85f}, {"reverbDamping", 0.3f}, {"reverbMix", 0.45f},
            {"delayMix", 0.2f}, {"masterVolume", 0.75f}
        });

    add ("\u041a\u0430\u0441\u0441\u0435\u0442\u0430 1986", // Kasseta 1986
        "Cassette", "lofi,tape,texture",
        "Lo-fi cassette-warped keys patch: wobbly pitch, noisy tape hiss, dulled highs.",
        {
            {"osc1Wave", 3}, {"osc2Wave", 0}, {"osc2Semi", 12}, {"osc2Fine", 15},
            {"oscMix", 0.35f}, {"noiseLevel", 0.08f}, {"drift", 0.6f},
            {"filterCutoff", 1800.0f}, {"filterResonance", 0.25f}, {"filterType", 0},
            {"ampAttack", 0.02f}, {"ampDecay", 0.4f}, {"ampSustain", 0.6f}, {"ampRelease", 0.6f},
            {"lfoRate", 0.8f}, {"lfoToPitch", 0.2f},
            {"delayTime", 0.18f}, {"delayFeedback", 0.2f}, {"delayMix", 0.15f},
            {"reverbMix", 0.15f}, {"masterVolume", 0.7f}
        });

    add ("\u0417\u0430\u0432\u043e\u0434\u0441\u043a\u043e\u0439 \u041f\u044d\u0434", // Zavodskoy Ped (Factory Pad)
        "Industrial", "industrial,metallic,drone",
        "Metallic band-passed drone evoking a distant Soviet factory floor.",
        {
            {"osc1Wave", 1}, {"osc2Wave", 1}, {"osc2Semi", 5}, {"osc2Fine", 20},
            {"oscMix", 0.5f}, {"noiseLevel", 0.05f}, {"drift", 0.35f},
            {"filterCutoff", 1500.0f}, {"filterResonance", 0.7f}, {"filterType", 2},
            {"filterEnvAmount", 0.2f},
            {"ampAttack", 0.8f}, {"ampDecay", 0.5f}, {"ampSustain", 0.9f}, {"ampRelease", 1.8f},
            {"lfoRate", 0.2f}, {"lfoToCutoff", 0.4f},
            {"reverbSize", 0.7f}, {"reverbMix", 0.3f}, {"masterVolume", 0.7f}
        });

    add ("\u0425\u043e\u043b\u043e\u0434\u043d\u0430\u044f \u0412\u043e\u043b\u043d\u0430", // Kholodnaya Volna (Cold Wave)
        "Coldwave", "coldwave,minimal,driving",
        "Minimal coldwave arp-bass hybrid — tight decay, subtle drive, dry-ish mix.",
        {
            {"osc1Wave", 0}, {"osc2Wave", 4}, {"osc2Semi", -12}, {"osc2Fine", 0},
            {"oscMix", 0.4f}, {"pulseWidth", 0.3f}, {"drift", 0.1f}, {"driveAmount", 0.2f},
            {"filterCutoff", 1100.0f}, {"filterResonance", 0.45f}, {"filterEnvAmount", 0.5f},
            {"filterType", 0},
            {"ampAttack", 0.002f}, {"ampDecay", 0.12f}, {"ampSustain", 0.3f}, {"ampRelease", 0.1f},
            {"filtAttack", 0.001f}, {"filtDecay", 0.1f}, {"filtSustain", 0.05f}, {"filtRelease", 0.1f},
            {"delayMix", 0.1f}, {"reverbMix", 0.1f}, {"masterVolume", 0.85f}
        });

    add ("\u0421\u0438\u0431\u0438\u0440\u0441\u043a\u0438\u0439 \u0425\u043e\u0440\u0443\u0441", // Sibirskiy Chorus
        "Strings", "strings,ensemble,wide",
        "Wide detuned ensemble strings with slow attack and PWM shimmer.",
        {
            {"osc1Wave", 4}, {"osc2Wave", 4}, {"osc2Semi", 0}, {"osc2Fine", 14},
            {"oscMix", 0.5f}, {"pulseWidth", 0.35f}, {"drift", 0.2f},
            {"filterCutoff", 3200.0f}, {"filterResonance", 0.2f}, {"filterType", 0},
            {"ampAttack", 0.6f}, {"ampDecay", 0.4f}, {"ampSustain", 0.8f}, {"ampRelease", 1.2f},
            {"lfoRate", 4.0f}, {"lfoToPWM", 0.3f},
            {"reverbSize", 0.6f}, {"reverbMix", 0.3f}, {"delayMix", 0.15f}, {"masterVolume", 0.78f}
        });

    add ("\u0421\u043f\u0443\u0442\u043d\u0438\u043a", // Sputnik
        "Arps", "arp,space,bright",
        "Bright plucky arp voice with fast decay, designed for the built-in arpeggiator.",
        {
            {"osc1Wave", 3}, {"osc2Wave", 1}, {"osc2Semi", 12}, {"osc2Fine", 0},
            {"oscMix", 0.25f}, {"drift", 0.05f},
            {"filterCutoff", 5000.0f}, {"filterResonance", 0.3f}, {"filterEnvAmount", 0.4f},
            {"filterType", 0},
            {"ampAttack", 0.001f}, {"ampDecay", 0.15f}, {"ampSustain", 0.0f}, {"ampRelease", 0.1f},
            {"filtAttack", 0.001f}, {"filtDecay", 0.1f}, {"filtSustain", 0.0f}, {"filtRelease", 0.1f},
            {"arpOn", 1.0f}, {"arpMode", 0}, {"arpRate", 8.0f}, {"arpOctaves", 2},
            {"delayTime", 0.19f}, {"delayFeedback", 0.4f}, {"delayMix", 0.3f}, {"masterVolume", 0.8f}
        });

    add ("\u041f\u043e\u043b\u044f\u0440\u043d\u0430\u044f \u0417\u0432\u0435\u0437\u0434\u0430", // Polyarnaya Zvezda (Polar Star)
        "Ambient", "drone,arctic,slow",
        "Very slow evolving arctic drone with heavy reverb and subtle noise bed.",
        {
            {"osc1Wave", 5}, {"osc2Wave", 0}, {"osc2Semi", -5}, {"osc2Fine", 3},
            {"oscMix", 0.15f}, {"noiseLevel", 0.12f}, {"drift", 0.5f},
            {"filterCutoff", 1400.0f}, {"filterResonance", 0.15f}, {"filterType", 0},
            {"ampAttack", 2.5f}, {"ampDecay", 1.5f}, {"ampSustain", 0.9f}, {"ampRelease", 4.0f},
            {"lfoRate", 0.1f}, {"lfoToCutoff", 0.3f},
            {"reverbSize", 0.95f}, {"reverbDamping", 0.2f}, {"reverbMix", 0.6f}, {"masterVolume", 0.65f}
        });

    add ("\u041c\u0430\u044f\u043a", // Mayak (Lighthouse / Beacon)
        "Keys", "keys,warm,vintage",
        "Warm vintage synth-keys patch with moderate drift and gentle chorus-like detune.",
        {
            {"osc1Wave", 0}, {"osc2Wave", 2}, {"osc2Semi", 0}, {"osc2Fine", 7},
            {"oscMix", 0.45f}, {"drift", 0.2f},
            {"filterCutoff", 2800.0f}, {"filterResonance", 0.25f}, {"filterEnvAmount", 0.25f},
            {"filterType", 0},
            {"ampAttack", 0.02f}, {"ampDecay", 0.5f}, {"ampSustain", 0.6f}, {"ampRelease", 0.8f},
            {"lfoRate", 3.0f}, {"lfoToPitch", 0.05f},
            {"reverbMix", 0.25f}, {"delayMix", 0.1f}, {"masterVolume", 0.8f}
        });
}
