#pragma once
#include <JuceHeader.h>

/**
    Visual identity for Sputnik-1980:
    - Brushed dark-steel panel background
    - Military green control plates
    - Deep red accent indicators / pointers
    - Cream (aged paper) label text, Cyrillic-friendly
    - "Bakelite" knob bodies: dark moulded disc + red pointer line + rim highlight
*/
class SovietLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SovietLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;

    void drawToggleButton (juce::Graphics&, juce::ToggleButton&,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox&) override;

    juce::Font getLabelFont (juce::Label&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;

    // Soviet palette, exposed for the editor to reuse in custom drawing.
    static const juce::Colour steelDark;
    static const juce::Colour steelLight;
    static const juce::Colour militaryGreen;
    static const juce::Colour militaryGreenDark;
    static const juce::Colour redAccent;
    static const juce::Colour creamLabel;
    static const juce::Colour bakeliteBody;
};
