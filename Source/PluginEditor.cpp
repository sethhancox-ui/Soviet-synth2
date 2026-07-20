#include "PluginEditor.h"

using APVTS = juce::AudioProcessorValueTreeState;

SovietSynthAudioProcessorEditor::SovietSynthAudioProcessorEditor (SovietSynthAudioProcessor& p)
    : juce::AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&lookAndFeel);

    for (auto* panel : { &oscPanel, &filterPanel, &envPanel, &lfoPanel, &fxPanel, &arpPanel })
        addAndMakeVisible (panel);

    // ---- Oscillator panel -------------------------------------------------
    knobs.push_back (makeKnob ("oscMix",     "СМЕШ. ОСЦ"));
    knobs.push_back (makeKnob ("osc2Semi",   "ТРАНСПОН."));
    knobs.push_back (makeKnob ("osc2Fine",   "РАССТР."));
    knobs.push_back (makeKnob ("noiseLevel", "ШУМ"));
    knobs.push_back (makeKnob ("drift",      "НЕСТАБИЛЬНОСТЬ"));
    knobs.push_back (makeKnob ("pulseWidth", "ШИРИНА ИМП."));
    knobs.push_back (makeKnob ("driveAmount","ДРАЙВ"));
    for (int i = 0; i < 7; ++i) addKnobToPanel (oscPanel, *knobs[(size_t) i]);

    juce::StringArray waveNames { "ПИЛА", "МЕАНДР", "ТРЕУГ.", "СИНУС", "ИМПУЛЬС", "ШУМ" };
    int idn = 1;
    for (auto& n : waveNames) { osc1WaveBox.addItem (n, idn); osc2WaveBox.addItem (n, idn); ++idn; }

    addAndMakeVisible (osc1WaveBox); addAndMakeVisible (osc2WaveBox);
    osc1WaveLabel.setText ("ОСЦИЛЛЯТОР 1", juce::dontSendNotification);
    osc2WaveLabel.setText ("ОСЦИЛЛЯТОР 2", juce::dontSendNotification);
    osc1WaveLabel.setJustificationType (juce::Justification::centred);
    osc2WaveLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (osc1WaveLabel); addAndMakeVisible (osc2WaveLabel);
    osc1WaveAttach = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, "osc1Wave", osc1WaveBox);
    osc2WaveAttach = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, "osc2Wave", osc2WaveBox);

    // ---- Filter panel ------------------------------------------------
    knobs.push_back (makeKnob ("filterCutoff",     "СРЕЗ"));
    knobs.push_back (makeKnob ("filterResonance",  "РЕЗОНАНС"));
    knobs.push_back (makeKnob ("filterEnvAmount",  "ОГИБ. ФИЛЬТРА"));
    knobs.push_back (makeKnob ("filterKeyTrack",   "СЛЕД. КЛАВИШ"));
    for (int i = 7; i < 11; ++i) addKnobToPanel (filterPanel, *knobs[(size_t) i]);

    juce::StringArray filterNames { "НЧ ФИЛЬТР", "ВЧ ФИЛЬТР", "ПОЛОСОВОЙ" };
    idn = 1; for (auto& n : filterNames) filterTypeBox.addItem (n, idn++);
    addAndMakeVisible (filterTypeBox);
    filterTypeLabel.setText ("ФИЛЬТР", juce::dontSendNotification);
    filterTypeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (filterTypeLabel);
    filterTypeAttach = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, "filterType", filterTypeBox);

    // ---- Envelope panel (amp + filter ADSR) -------------------------------
    knobs.push_back (makeKnob ("ampAttack",  "АТАКА"));
    knobs.push_back (makeKnob ("ampDecay",   "СПАД"));
    knobs.push_back (makeKnob ("ampSustain", "УРОВЕНЬ"));
    knobs.push_back (makeKnob ("ampRelease", "ЗАТУХ."));
    knobs.push_back (makeKnob ("filtAttack",  "Ф.АТАКА"));
    knobs.push_back (makeKnob ("filtDecay",   "Ф.СПАД"));
    knobs.push_back (makeKnob ("filtSustain", "Ф.УРОВЕНЬ"));
    knobs.push_back (makeKnob ("filtRelease", "Ф.ЗАТУХ."));
    for (int i = 11; i < 19; ++i) addKnobToPanel (envPanel, *knobs[(size_t) i]);

    // ---- LFO panel ---------------------------------------------------
    knobs.push_back (makeKnob ("lfoRate",     "СКОРОСТЬ"));
    knobs.push_back (makeKnob ("lfoToPitch",  "→ ВЫСОТА"));
    knobs.push_back (makeKnob ("lfoToPWM",    "→ ШИМ"));
    knobs.push_back (makeKnob ("lfoToCutoff", "→ СРЕЗ"));
    for (int i = 19; i < 23; ++i) addKnobToPanel (lfoPanel, *knobs[(size_t) i]);

    juce::StringArray lfoNames { "СИНУС", "ТРЕУГ.", "МЕАНДР", "СЭМПЛ-ХОЛД" };
    idn = 1; for (auto& n : lfoNames) lfoWaveBox.addItem (n, idn++);
    addAndMakeVisible (lfoWaveBox);
    lfoWaveLabel.setText ("НЧ ГЕНЕРАТОР", juce::dontSendNotification);
    lfoWaveLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (lfoWaveLabel);
    lfoWaveAttach = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, "lfoWave", lfoWaveBox);

    // ---- Effects panel -------------------------------------------------
    knobs.push_back (makeKnob ("delayTime",     "ЗАДЕРЖКА ВРЕМЯ"));
    knobs.push_back (makeKnob ("delayFeedback", "ЗАДЕРЖКА ОС"));
    knobs.push_back (makeKnob ("delayMix",      "ЗАДЕРЖКА МИКС"));
    knobs.push_back (makeKnob ("reverbSize",    "РЕВЕРБ РАЗМЕР"));
    knobs.push_back (makeKnob ("reverbDamping", "РЕВЕРБ ДЕМПФЕР"));
    knobs.push_back (makeKnob ("reverbMix",     "РЕВЕРБ МИКС"));
    knobs.push_back (makeKnob ("masterVolume",  "ГРОМКОСТЬ"));
    for (int i = 23; i < 30; ++i) addKnobToPanel (fxPanel, *knobs[(size_t) i]);

    // ---- Arpeggiator panel -------------------------------------------
    knobs.push_back (makeKnob ("arpRate",    "СКОРОСТЬ АРП."));
    knobs.push_back (makeKnob ("arpOctaves", "ОКТАВЫ"));
    knobs.push_back (makeKnob ("arpSwing",   "СВИНГ"));
    for (int i = 30; i < 33; ++i) addKnobToPanel (arpPanel, *knobs[(size_t) i]);

    juce::StringArray arpNames { "ВВЕРХ", "ВНИЗ", "ВВЕРХ/ВНИЗ", "СЛУЧАЙНО", "АККОРД" };
    idn = 1; for (auto& n : arpNames) arpModeBox.addItem (n, idn++);
    addAndMakeVisible (arpModeBox);
    arpModeLabel.setText ("АРПЕДЖИАТОР", juce::dontSendNotification);
    arpModeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (arpModeLabel);
    arpModeAttach = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, "arpMode", arpModeBox);

    addAndMakeVisible (arpOnButton);
    addAndMakeVisible (arpLatchButton);
    arpOnAttach    = std::make_unique<APVTS::ButtonAttachment> (processor.apvts, "arpOn", arpOnButton);
    arpLatchAttach = std::make_unique<APVTS::ButtonAttachment> (processor.apvts, "arpLatch", arpLatchButton);

    // ---- Preset browser --------------------------------------------------
    for (int i = 0; i < processor.presetManager.getNumPresets(); ++i)
        presetBox.addItem (processor.presetManager.getPreset (i).name, i + 1);
    presetBox.setSelectedItemIndex (0, juce::dontSendNotification);
    presetBox.onChange = [this]
    {
        processor.presetManager.loadPreset (presetBox.getSelectedItemIndex());
    };
    addAndMakeVisible (presetBox);
    presetLabel.setText ("ПРЕСЕТЫ", juce::dontSendNotification);
    presetLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (presetLabel);

    setSize (1180, 760);
    setResizable (true, true);
    setResizeLimits (900, 600, 1600, 1000);
}

SovietSynthAudioProcessorEditor::~SovietSynthAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

std::unique_ptr<SovietSynthAudioProcessorEditor::KnobWithLabel>
SovietSynthAudioProcessorEditor::makeKnob (const juce::String& paramID, const juce::String& cyrillicLabel)
{
    auto k = std::make_unique<KnobWithLabel>();
    k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 16);
    k->label.setText (cyrillicLabel, juce::dontSendNotification);
    k->label.setJustificationType (juce::Justification::centred);
    k->label.setFont (juce::Font (juce::FontOptions (11.5f)));
    k->attachment = std::make_unique<APVTS::SliderAttachment> (processor.apvts, paramID, k->slider);
    return k;
}

void SovietSynthAudioProcessorEditor::addKnobToPanel (juce::Component& panel, KnobWithLabel& knob)
{
    panel.addAndMakeVisible (knob.slider);
    panel.addAndMakeVisible (knob.label);
}

void SovietSynthAudioProcessorEditor::paint (juce::Graphics& g)
{
    using LF = SovietLookAndFeel;
    g.fillAll (LF::steelDark);

    // Brushed-steel texture: faint horizontal streaks
    g.setColour (LF::steelLight.withAlpha (0.06f));
    for (int y = 0; y < getHeight(); y += 3)
        g.drawHorizontalLine (y, 0.0f, (float) getWidth());

    // Title plate
    auto title = getLocalBounds().removeFromTop (56).reduced (12, 6);
    g.setColour (LF::militaryGreenDark);
    g.fillRoundedRectangle (title.toFloat(), 4.0f);
    g.setColour (LF::steelLight);
    g.drawRoundedRectangle (title.toFloat(), 4.0f, 1.5f);

    // Five-point star motif, left of the title
    {
        juce::Path star;
        const float cx = (float) title.getX() + 26.0f, cy = (float) title.getCentreY();
        const float outerR = 16.0f, innerR = 6.5f;
        for (int i = 0; i < 10; ++i)
        {
            const float r = (i % 2 == 0) ? outerR : innerR;
            const float a = juce::MathConstants<float>::pi * i / 5.0f - juce::MathConstants<float>::halfPi;
            juce::Point<float> pt (cx + std::cos (a) * r, cy + std::sin (a) * r);
            if (i == 0) star.startNewSubPath (pt); else star.lineTo (pt);
        }
        star.closeSubPath();
        g.setColour (LF::redAccent);
        g.fillPath (star);
    }

    g.setColour (LF::creamLabel);
    g.setFont (juce::Font (juce::FontOptions (26.0f).withStyle ("Bold")));
    g.drawText ("СПУТНИК-1980", title.withTrimmedLeft (56), juce::Justification::centredLeft);
    g.setFont (juce::Font (juce::FontOptions (12.0f)));
    g.drawText ("АНАЛОГОВЫЙ СИНТЕЗАТОР ЗАВОДА \"ГЛАВЗВУКПРОМ\"", title.withTrimmedLeft (56),
               juce::Justification::bottomLeft);

    // Panel plates
    auto drawPanel = [&] (juce::Component& panel, const juce::String& caption)
    {
        auto b = panel.getBounds().toFloat();
        g.setColour (LF::militaryGreen.withAlpha (0.9f));
        g.fillRoundedRectangle (b, 5.0f);
        g.setColour (LF::steelLight);
        g.drawRoundedRectangle (b, 5.0f, 1.5f);
        g.setColour (LF::creamLabel);
        g.setFont (juce::Font (juce::FontOptions (13.0f).withStyle ("Bold")));
        g.drawText (caption, b.withHeight (20.0f).translated (0, 4.0f), juce::Justification::centred);

        // corner rivets — a small industrial-hardware detail
        g.setColour (LF::steelDark);
        for (auto corner : { juce::Point<float> (b.getX() + 8, b.getY() + 8),
                              juce::Point<float> (b.getRight() - 8, b.getY() + 8),
                              juce::Point<float> (b.getX() + 8, b.getBottom() - 8),
                              juce::Point<float> (b.getRight() - 8, b.getBottom() - 8) })
            g.fillEllipse (corner.x - 2.5f, corner.y - 2.5f, 5.0f, 5.0f);
    };

    drawPanel (oscPanel,    "ОСЦИЛЛЯТОР");
    drawPanel (filterPanel, "ФИЛЬТР");
    drawPanel (envPanel,    "ОГИБАЮЩАЯ");
    drawPanel (lfoPanel,    "МОДУЛЯЦИЯ");
    drawPanel (fxPanel,     "ЭФФЕКТЫ");
    drawPanel (arpPanel,    "АРПЕДЖИАТОР");
}

void SovietSynthAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (60); // title plate

    auto topRow = area.removeFromTop ((int) (area.getHeight() * 0.42f));
    auto oscArea    = topRow.removeFromLeft (topRow.getWidth() / 3).reduced (6);
    auto filterArea = topRow.removeFromLeft (topRow.getWidth() / 2).reduced (6);
    auto envArea    = topRow.reduced (6);

    oscPanel.setBounds (oscArea);
    filterPanel.setBounds (filterArea);
    envPanel.setBounds (envArea);

    auto bottomRow = area;
    auto lfoArea = bottomRow.removeFromLeft (bottomRow.getWidth() / 3).reduced (6);
    auto fxArea  = bottomRow.removeFromLeft (bottomRow.getWidth() / 2).reduced (6);
    auto arpArea = bottomRow.reduced (6);

    lfoPanel.setBounds (lfoArea);
    fxPanel.setBounds (fxArea);
    arpPanel.setBounds (arpArea);

    // --- lay out knobs evenly within each panel in a simple flow grid ---
    auto layoutKnobsInPanel = [] (juce::Component& panel, int startIdx, int endIdx,
                                  std::vector<std::unique_ptr<KnobWithLabel>>& allKnobs,
                                  int reserveTopForCombo)
    {
        auto b = panel.getLocalBounds().withTrimmedTop (24 + reserveTopForCombo).reduced (8);
        const int count = endIdx - startIdx;
        if (count <= 0) return;
        const int cols = juce::jmin (count, 4);
        const int rows = (count + cols - 1) / cols;
        const int cellW = b.getWidth() / cols;
        const int cellH = b.getHeight() / juce::jmax (1, rows);

        for (int i = startIdx; i < endIdx; ++i)
        {
            const int local = i - startIdx;
            const int col = local % cols;
            const int row = local / cols;
            juce::Rectangle<int> cell (b.getX() + col * cellW, b.getY() + row * cellH, cellW, cellH);
            auto& k = allKnobs[(size_t) i];
            k->label.setBounds (cell.removeFromTop (16));
            k->slider.setBounds (cell.reduced (4));
        }
    };

    // Oscillator panel: wave selectors on top, then knobs
    {
        auto b = oscPanel.getLocalBounds().withTrimmedTop (24).reduced (8);
        auto waveRow = b.removeFromTop (44);
        osc1WaveLabel.setBounds (waveRow.removeFromLeft (waveRow.getWidth() / 2).removeFromTop (14));
        osc2WaveLabel.setBounds (waveRow.removeFromTop (14));
    }
    {
        auto b = oscPanel.getLocalBounds().withTrimmedTop (24).reduced (8);
        auto waveRow = b.removeFromTop (44);
        auto left = waveRow.removeFromLeft (waveRow.getWidth() / 2).reduced (4);
        auto right = waveRow.reduced (4);
        osc1WaveBox.setBounds (left.withTrimmedTop (14));
        osc2WaveBox.setBounds (right.withTrimmedTop (14));
    }
    layoutKnobsInPanel (oscPanel, 0, 7, knobs, 44);

    {
        auto b = filterPanel.getLocalBounds().withTrimmedTop (24).reduced (8);
        auto row = b.removeFromTop (40);
        filterTypeLabel.setBounds (row.removeFromTop (14));
        filterTypeBox.setBounds (row.reduced (4));
    }
    layoutKnobsInPanel (filterPanel, 7, 11, knobs, 40);

    layoutKnobsInPanel (envPanel, 11, 19, knobs, 0);

    {
        auto b = lfoPanel.getLocalBounds().withTrimmedTop (24).reduced (8);
        auto row = b.removeFromTop (40);
        lfoWaveLabel.setBounds (row.removeFromTop (14));
        lfoWaveBox.setBounds (row.reduced (4));
    }
    layoutKnobsInPanel (lfoPanel, 19, 23, knobs, 40);

    layoutKnobsInPanel (fxPanel, 23, 30, knobs, 0);

    {
        auto b = arpPanel.getLocalBounds().withTrimmedTop (24).reduced (8);
        auto row = b.removeFromTop (40);
        auto left = row.removeFromLeft (row.getWidth() * 2 / 3);
        arpModeLabel.setBounds (left.removeFromTop (14));
        arpModeBox.setBounds (left.reduced (4));
        auto toggles = row.reduced (2);
        arpOnButton.setBounds (toggles.removeFromTop (18));
        arpLatchButton.setBounds (toggles.removeFromTop (18));
    }
    layoutKnobsInPanel (arpPanel, 30, 33, knobs, 40);

    // Preset browser docked bottom-right of the title bar area — placed here
    // since it needs the full editor bounds, not a sub-panel.
    presetLabel.setBounds (getWidth() - 260, 8, 90, 16);
    presetBox.setBounds (getWidth() - 260 + 90, 6, 160, 22);
}
