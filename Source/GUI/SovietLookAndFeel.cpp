#include "SovietLookAndFeel.h"

const juce::Colour SovietLookAndFeel::steelDark        { 0xff1c1f1c };
const juce::Colour SovietLookAndFeel::steelLight       { 0xff33372f };
const juce::Colour SovietLookAndFeel::militaryGreen    { 0xff3c4a30 };
const juce::Colour SovietLookAndFeel::militaryGreenDark{ 0xff29331f };
const juce::Colour SovietLookAndFeel::redAccent        { 0xffb0201a };
const juce::Colour SovietLookAndFeel::creamLabel       { 0xffe8dcb8 };
const juce::Colour SovietLookAndFeel::bakeliteBody     { 0xff141310 };

SovietLookAndFeel::SovietLookAndFeel()
{
    setColour (juce::ResizableWindow::backgroundColourId, steelDark);
    setColour (juce::Slider::thumbColourId, redAccent);
    setColour (juce::Slider::rotarySliderFillColourId, redAccent);
    setColour (juce::Slider::rotarySliderOutlineColourId, militaryGreenDark);
    setColour (juce::Label::textColourId, creamLabel);
    setColour (juce::ComboBox::backgroundColourId, militaryGreenDark);
    setColour (juce::ComboBox::textColourId, creamLabel);
    setColour (juce::ComboBox::outlineColourId, steelLight);
    setColour (juce::TextButton::buttonColourId, militaryGreenDark);
    setColour (juce::TextButton::textColourOffId, creamLabel);
    setColour (juce::PopupMenu::backgroundColourId, steelDark);
    setColour (juce::PopupMenu::textColourId, creamLabel);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, redAccent);
}

void SovietLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                          juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (4.0f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto centre = bounds.getCentre();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Outer steel rim
    g.setColour (steelLight);
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    // Bakelite body (slightly inset, dark moulded plastic look via radial-ish shading)
    const float bodyRadius = radius * 0.86f;
    juce::ColourGradient grad (bakeliteBody.brighter (0.15f), centre.x - bodyRadius, centre.y - bodyRadius,
                               bakeliteBody.darker (0.3f), centre.x + bodyRadius, centre.y + bodyRadius, false);
    g.setGradientFill (grad);
    g.fillEllipse (centre.x - bodyRadius, centre.y - bodyRadius, bodyRadius * 2.0f, bodyRadius * 2.0f);

    // Engraved tick marks around the rim (industrial dial styling)
    g.setColour (creamLabel.withAlpha (0.35f));
    for (int i = 0; i <= 10; ++i)
    {
        const float t = (float) i / 10.0f;
        const float a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
        juce::Point<float> p1 (centre.x + std::cos (a - juce::MathConstants<float>::halfPi) * bodyRadius * 0.92f,
                               centre.y + std::sin (a - juce::MathConstants<float>::halfPi) * bodyRadius * 0.92f);
        juce::Point<float> p2 (centre.x + std::cos (a - juce::MathConstants<float>::halfPi) * bodyRadius * 1.0f,
                               centre.y + std::sin (a - juce::MathConstants<float>::halfPi) * bodyRadius * 1.0f);
        g.drawLine ({ p1, p2 }, 1.2f);
    }

    // Red pointer — the defining "Soviet dial" gesture
    juce::Path pointer;
    const float pointerLength = bodyRadius * 0.82f;
    const float pointerThickness = 3.2f;
    pointer.addRoundedRectangle (-pointerThickness * 0.5f, -pointerLength, pointerThickness, pointerLength * 0.9f, 1.5f);
    g.setColour (redAccent);
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));

    // Centre cap
    g.setColour (steelLight);
    g.fillEllipse (centre.x - 4.0f, centre.y - 4.0f, 8.0f, 8.0f);
}

void SovietLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                          bool isHighlighted, bool isDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (2.0f);

    g.setColour (militaryGreenDark);
    g.fillRoundedRectangle (bounds, 3.0f);

    g.setColour (button.getToggleState() ? redAccent : steelLight.withAlpha (0.5f));
    g.fillRoundedRectangle (bounds.reduced (bounds.getHeight() * 0.18f), bounds.getHeight() * 0.3f);

    if (isHighlighted || isDown)
    {
        g.setColour (creamLabel.withAlpha (0.15f));
        g.fillRoundedRectangle (bounds, 3.0f);
    }

    g.setColour (creamLabel);
    g.setFont (juce::Font (juce::FontOptions (13.0f)));
    g.drawText (button.getButtonText(), button.getLocalBounds().withTrimmedLeft ((int) bounds.getHeight() + 6),
               juce::Justification::centredLeft);
}

void SovietLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool,
                                      int, int, int, int, juce::ComboBox& box)
{
    juce::Rectangle<float> bounds (0, 0, (float) width, (float) height);
    g.setColour (militaryGreenDark);
    g.fillRoundedRectangle (bounds.reduced (1.0f), 2.0f);
    g.setColour (steelLight);
    g.drawRoundedRectangle (bounds.reduced (1.0f), 2.0f, 1.2f);

    // Little arrow
    juce::Path arrow;
    auto arrowZone = bounds.removeFromRight (height * 1.0f).reduced (height * 0.3f);
    arrow.addTriangle (arrowZone.getX(), arrowZone.getY(),
                       arrowZone.getRight(), arrowZone.getY(),
                       arrowZone.getCentreX(), arrowZone.getBottom());
    g.setColour (redAccent);
    g.fillPath (arrow);
    juce::ignoreUnused (box);
}

juce::Font SovietLookAndFeel::getLabelFont (juce::Label&)
{
    return juce::Font (juce::FontOptions (14.0f).withStyle ("Bold"));
}

juce::Font SovietLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return juce::Font (juce::FontOptions (13.0f));
}

juce::Font SovietLookAndFeel::getPopupMenuFont()
{
    return juce::Font (juce::FontOptions (13.0f));
}
