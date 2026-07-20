#include "PluginProcessor.h"
#include "PluginEditor.h"

SovietSynthAudioProcessor::SovietSynthAudioProcessor()
    : juce::AudioProcessor (BusesProperties()
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

juce::AudioProcessorValueTreeState::ParameterLayout SovietSynthAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> params;

    auto waveChoices = StringArray { "Saw", "Square", "Triangle", "Sine", "Pulse", "Noise" };
    auto filterChoices = StringArray { "Low Pass", "High Pass", "Band Pass" };
    auto arpModeChoices = StringArray { "Up", "Down", "Up/Down", "Random", "Chord" };
    auto lfoWaveChoices = StringArray { "Sine", "Triangle", "Square", "Sample & Hold" };

    // --- Oscillators --------------------------------------------------
    params.push_back (std::make_unique<AudioParameterChoice> ("osc1Wave", "Osc 1 Wave", waveChoices, 0));
    params.push_back (std::make_unique<AudioParameterChoice> ("osc2Wave", "Osc 2 Wave", waveChoices, 1));
    params.push_back (std::make_unique<AudioParameterFloat>  ("osc2Semi", "Osc 2 Semitones",
        NormalisableRange<float> (-24.0f, 24.0f, 1.0f), -12.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("osc2Fine", "Osc 2 Fine (cents)",
        NormalisableRange<float> (-50.0f, 50.0f, 0.1f), 6.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("oscMix", "Osc Mix", 0.0f, 1.0f, 0.5f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("noiseLevel", "Noise Level", 0.0f, 1.0f, 0.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("drift", "Vintage Drift", 0.0f, 1.0f, 0.15f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("pulseWidth", "Pulse Width", 0.02f, 0.98f, 0.5f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("driveAmount", "Drive", 0.0f, 1.0f, 0.0f));

    // --- Filter ---------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterFloat>  ("filterCutoff", "Filter Cutoff",
        NormalisableRange<float> (20.0f, 20000.0f, 1.0f, 0.3f), 2000.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("filterResonance", "Resonance", 0.1f, 0.99f, 0.3f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("filterEnvAmount", "Filter Env Amount", -1.0f, 1.0f, 0.5f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("filterKeyTrack", "Key Track", 0.0f, 1.0f, 0.3f));
    params.push_back (std::make_unique<AudioParameterChoice> ("filterType", "Filter Type", filterChoices, 0));

    // --- Envelopes --------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterFloat> ("ampAttack",  "Amp Attack",  0.001f, 5.0f, 0.01f));
    params.push_back (std::make_unique<AudioParameterFloat> ("ampDecay",   "Amp Decay",   0.001f, 5.0f, 0.25f));
    params.push_back (std::make_unique<AudioParameterFloat> ("ampSustain", "Amp Sustain", 0.0f,   1.0f, 0.7f));
    params.push_back (std::make_unique<AudioParameterFloat> ("ampRelease", "Amp Release", 0.001f, 8.0f, 0.4f));

    params.push_back (std::make_unique<AudioParameterFloat> ("filtAttack",  "Filter Attack",  0.001f, 5.0f, 0.005f));
    params.push_back (std::make_unique<AudioParameterFloat> ("filtDecay",   "Filter Decay",   0.001f, 5.0f, 0.3f));
    params.push_back (std::make_unique<AudioParameterFloat> ("filtSustain", "Filter Sustain", 0.0f,   1.0f, 0.3f));
    params.push_back (std::make_unique<AudioParameterFloat> ("filtRelease", "Filter Release", 0.001f, 8.0f, 0.5f));

    // --- LFO ----------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterChoice> ("lfoWave", "LFO Wave", lfoWaveChoices, 0));
    params.push_back (std::make_unique<AudioParameterFloat>  ("lfoRate", "LFO Rate",
        NormalisableRange<float> (0.02f, 20.0f, 0.01f, 0.4f), 3.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("lfoToPitch",  "LFO to Pitch",   0.0f, 12.0f, 0.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("lfoToPWM",    "LFO to PWM",     0.0f, 1.0f,  0.0f));
    params.push_back (std::make_unique<AudioParameterFloat>  ("lfoToCutoff", "LFO to Cutoff",  0.0f, 1.0f,  0.0f));

    // --- Effects --------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterFloat> ("delayTime",     "Delay Time",     0.02f, 1.5f, 0.375f));
    params.push_back (std::make_unique<AudioParameterFloat> ("delayFeedback", "Delay Feedback", 0.0f,  0.95f, 0.35f));
    params.push_back (std::make_unique<AudioParameterFloat> ("delayMix",      "Delay Mix",      0.0f,  1.0f, 0.25f));
    params.push_back (std::make_unique<AudioParameterFloat> ("reverbSize",    "Reverb Size",    0.0f,  1.0f, 0.6f));
    params.push_back (std::make_unique<AudioParameterFloat> ("reverbDamping", "Reverb Damping", 0.0f,  1.0f, 0.4f));
    params.push_back (std::make_unique<AudioParameterFloat> ("reverbMix",     "Reverb Mix",     0.0f,  1.0f, 0.2f));

    // --- Arpeggiator ------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterBool>   ("arpOn",     "Arp On", false));
    params.push_back (std::make_unique<AudioParameterChoice> ("arpMode",   "Arp Mode", arpModeChoices, 0));
    params.push_back (std::make_unique<AudioParameterFloat>  ("arpRate",   "Arp Rate (Hz)", 0.5f, 20.0f, 4.0f));
    params.push_back (std::make_unique<AudioParameterInt>    ("arpOctaves","Arp Octaves", 1, 4, 1));
    params.push_back (std::make_unique<AudioParameterBool>   ("arpLatch",  "Arp Latch", false));
    params.push_back (std::make_unique<AudioParameterFloat>  ("arpSwing",  "Arp Swing", 0.0f, 0.75f, 0.0f));

    // --- Master -----------------------------------------------------------
    params.push_back (std::make_unique<AudioParameterFloat> ("masterVolume", "Master Volume", 0.0f, 1.0f, 0.8f));

    return { params.begin(), params.end() };
}

void SovietSynthAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    for (auto& v : voices)
        v.prepare (sampleRate);

    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, 2 };
    delayLine.prepare (spec);
    delayLine.setMaximumDelayInSamples ((int) (sampleRate * 2.0));
    reverb.setSampleRate (sampleRate);

    arpeggiator.setSampleRate (sampleRate);
    lfoPhase = 0.0;
}

bool SovietSynthAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

int SovietSynthAudioProcessor::findFreeVoice() const
{
    for (int i = 0; i < kNumVoices; ++i)
        if (voices[(size_t) i].isFree())
            return i;

    return 0; // steal voice 0 if all are busy (simple, predictable voice stealing)
}

float SovietSynthAudioProcessor::renderLfoSample()
{
    const float rate = apvts.getRawParameterValue ("lfoRate")->load();
    const int waveIdx = (int) apvts.getRawParameterValue ("lfoWave")->load();

    lfoPhase += rate / currentSampleRate;
    if (lfoPhase >= 1.0) lfoPhase -= 1.0;

    switch (waveIdx)
    {
        case 0: return (float) std::sin (lfoPhase * juce::MathConstants<double>::twoPi);
        case 1: return (float) (2.0 * std::abs (2.0 * lfoPhase - 1.0) - 1.0);
        case 2: return lfoPhase < 0.5 ? 1.0f : -1.0f;
        default: // Sample & Hold — updates roughly 8x per LFO cycle
        {
            static thread_local float held = 0.0f;
            static thread_local double lastPhaseBucket = -1.0;
            const double bucket = std::floor (lfoPhase * 8.0);
            if (bucket != lastPhaseBucket)
            {
                lastPhaseBucket = bucket;
                held = juce::Random::getSystemRandom().nextFloat() * 2.0f - 1.0f;
            }
            return held;
        }
    }
}

void SovietSynthAudioProcessor::updateVoiceParams()
{
    SovietSynthVoice::VoiceParams p;

    auto waveOf = [] (int idx)
    {
        switch (idx)
        {
            case 0: return OscWaveform::Saw;
            case 1: return OscWaveform::Square;
            case 2: return OscWaveform::Triangle;
            case 3: return OscWaveform::Sine;
            case 4: return OscWaveform::Pulse;
            default: return OscWaveform::Noise;
        }
    };

    auto v = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };

    p.osc1Wave = waveOf ((int) v ("osc1Wave"));
    p.osc2Wave = waveOf ((int) v ("osc2Wave"));
    p.osc2SemitoneOffset = v ("osc2Semi");
    p.osc2FineCents = v ("osc2Fine");
    p.oscMix = v ("oscMix");
    p.noiseLevel = v ("noiseLevel");
    p.driftAmount = v ("drift");
    p.pulseWidth = v ("pulseWidth");
    p.driveAmount = v ("driveAmount");

    p.filterCutoffHz = v ("filterCutoff");
    p.filterResonance = v ("filterResonance");
    p.filterEnvAmount = v ("filterEnvAmount");
    p.filterKeyTrack = v ("filterKeyTrack");
    p.filterType = (int) v ("filterType");

    p.ampADSR  = { v ("ampAttack"),  v ("ampDecay"),  v ("ampSustain"),  v ("ampRelease") };
    p.filtADSR = { v ("filtAttack"), v ("filtDecay"), v ("filtSustain"), v ("filtRelease") };

    p.lfoToPitchSemis = v ("lfoToPitch");
    p.lfoToPWM = v ("lfoToPWM");
    p.lfoToCutoff = v ("lfoToCutoff");

    p.outputGain = v ("masterVolume");

    for (auto& voice : voices)
        voice.setParams (p);
}

void SovietSynthAudioProcessor::handleMidiEvent (const juce::MidiMessage& m)
{
    const bool arpOn = apvts.getRawParameterValue ("arpOn")->load() > 0.5f;

    if (m.isNoteOn())
    {
        if (arpOn)
        {
            arpeggiator.noteOn (m.getNoteNumber(), m.getFloatVelocity());
        }
        else
        {
            const int idx = findFreeVoice();
            voices[(size_t) idx].startNote (m.getNoteNumber(), m.getFloatVelocity());
        }
    }
    else if (m.isNoteOff())
    {
        if (arpOn)
        {
            arpeggiator.noteOff (m.getNoteNumber());
        }
        else
        {
            for (auto& voice : voices)
                if (voice.getCurrentNote() == m.getNoteNumber() && voice.isVoiceActive())
                    voice.stopNote (true);
        }
    }
    else if (m.isPitchWheel())
    {
        for (auto& voice : voices)
            voice.setPitchWheel (m.getPitchWheelValue());
    }
}

void SovietSynthAudioProcessor::applyEffects (juce::AudioBuffer<float>& buffer)
{
    const float delayTimeSec = apvts.getRawParameterValue ("delayTime")->load();
    const float feedback = apvts.getRawParameterValue ("delayFeedback")->load();
    const float delayMix = apvts.getRawParameterValue ("delayMix")->load();

    const int delaySamples = (int) (delayTimeSec * currentSampleRate);
    delayLine.setDelay ((float) delaySamples);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float dry = data[i];
            const float wet = delayLine.popSample (ch);
            delayLine.pushSample (ch, dry + wet * feedback);
            data[i] = dry + wet * delayMix;
        }
    }

    juce::Reverb::Parameters rp;
    rp.roomSize = apvts.getRawParameterValue ("reverbSize")->load();
    rp.damping  = apvts.getRawParameterValue ("reverbDamping")->load();
    rp.wetLevel = apvts.getRawParameterValue ("reverbMix")->load();
    rp.dryLevel = 1.0f - rp.wetLevel * 0.5f;
    rp.width = 1.0f;
    reverb.setParameters (rp);

    if (buffer.getNumChannels() >= 2)
        reverb.processStereo (buffer.getWritePointer (0), buffer.getWritePointer (1), buffer.getNumSamples());
    else
        reverb.processMono (buffer.getWritePointer (0), buffer.getNumSamples());
}

void SovietSynthAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    updateVoiceParams();

    // Push arp settings each block (cheap; avoids needing a listener system for Stage 1)
    arpeggiator.setEnabled (apvts.getRawParameterValue ("arpOn")->load() > 0.5f);
    arpeggiator.setMode (static_cast<ArpMode> ((int) apvts.getRawParameterValue ("arpMode")->load()));
    arpeggiator.setRateHz (apvts.getRawParameterValue ("arpRate")->load());
    arpeggiator.setOctaveRange ((int) apvts.getRawParameterValue ("arpOctaves")->load());
    arpeggiator.setLatch (apvts.getRawParameterValue ("arpLatch")->load() > 0.5f);
    arpeggiator.setSwing (apvts.getRawParameterValue ("arpSwing")->load());

    for (const auto metadata : midiMessages)
        handleMidiEvent (metadata.getMessage());

    // The arpeggiator translates held chords into a stream of note on/offs
    // which we feed straight back through the same voice-allocation path.
    juce::MidiBuffer arpGenerated;
    arpeggiator.advance (buffer.getNumSamples(), arpGenerated);
    for (const auto metadata : arpGenerated)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn())
            voices[(size_t) findFreeVoice()].startNote (msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff())
            for (auto& voice : voices)
                if (voice.getCurrentNote() == msg.getNoteNumber() && voice.isVoiceActive())
                    voice.stopNote (true);
    }

    // Render all active voices, sample-by-sample-block, sharing one LFO.
    // (Simple block-granularity LFO here for Stage 1 — smoothing is handled
    // by the LFO's own low frequency content; a per-sample version can be
    // dropped in later without touching the parameter or GUI layers.)
    currentLfoValue = renderLfoSample();

    for (auto& voice : voices)
        if (voice.isVoiceActive())
            voice.renderNextBlock (buffer, 0, buffer.getNumSamples(), currentLfoValue);

    applyEffects (buffer);

    midiMessages.clear();
}

juce::AudioProcessorEditor* SovietSynthAudioProcessor::createEditor()
{
    return new SovietSynthAudioProcessorEditor (*this);
}

void SovietSynthAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto state = apvts.copyState(); true)
    {
        std::unique_ptr<juce::XmlElement> xml (state.createXml());
        copyXmlToBinary (*xml, destData);
    }
}

void SovietSynthAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

// This creates the plugin's instance — required by the JUCE plugin wrapper.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SovietSynthAudioProcessor();
}
