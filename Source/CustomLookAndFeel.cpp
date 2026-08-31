#include "CustomLookAndFeel.h"
#include <BinaryData.h>

//==============================================================================
juce::Typeface::Ptr CloudShadeFonts::getBebasNeueTypeface()
{
    static juce::Typeface::Ptr typeface = juce::Typeface::createSystemTypefaceFor (
        BinaryData::BebasNeueRegular_ttf, BinaryData::BebasNeueRegular_ttfSize);
    return typeface;
}

//==============================================================================
CloudShadeLookAndFeel::CloudShadeLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, CloudShadeColours::line);
    setColour (juce::Label::textColourId, CloudShadeColours::line);
    setColour (juce::ResizableWindow::backgroundColourId, CloudShadeColours::background);
    setColour (juce::TextButton::buttonColourId, CloudShadeColours::panelAlt);
    setColour (juce::TextButton::textColourOffId, CloudShadeColours::cyan);
    setColour (juce::TextButton::textColourOnId, CloudShadeColours::cyan);

    // ---- LOAD menu (PopupMenu) -- same navy/cyan language as everything
    // else, rather than the OS's own default popup styling. ----
    setColour (juce::PopupMenu::backgroundColourId, CloudShadeColours::panelAlt);
    setColour (juce::PopupMenu::textColourId, CloudShadeColours::line);
    setColour (juce::PopupMenu::headerTextColourId, CloudShadeColours::muted);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, CloudShadeColours::cyan.withAlpha (0.22f));
    setColour (juce::PopupMenu::highlightedTextColourId, CloudShadeColours::cyan);
}

juce::Font CloudShadeLookAndFeel::getPopupMenuFont()
{
    return juce::Font (juce::FontOptions (14.0f, juce::Font::plain));
}

//==============================================================================
void CloudShadeLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPos, float rotaryStartAngle,
                                               float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (3.0f);
    const auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    const auto centre = bounds.getCentre();
    const auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Soft outer halo -- the blueprint's ".knob" box-shadow glow
    // (0 0 9px rgba(cyan,0.35)), faked here as a wide low-alpha fill
    // behind the knob body rather than an expensive real blur.
    g.setColour (CloudShadeColours::cyan.withAlpha (0.12f));
    g.fillEllipse (centre.x - radius * 1.2f, centre.y - radius * 1.2f, radius * 2.4f, radius * 2.4f);

    // Knob body -- "radial-gradient(circle at 35% 30%, cyan-tinted
    // highlight, near-black panel colour 72%)", straight off the
    // blueprint's own .knob background rule.
    juce::ColourGradient bodyGradient (CloudShadeColours::cyan.withAlpha (0.30f),
                                        centre.x - radius * 0.3f, centre.y - radius * 0.4f,
                                        CloudShadeColours::panel.withAlpha (0.98f),
                                        centre.x, centre.y, true);
    g.setGradientFill (bodyGradient);
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (CloudShadeColours::cyan);
    g.drawEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 1.6f);

    // Pointer -- a single glowing line from near the centre out toward
    // the rim, rotated to the current value. Matches the blueprint's
    // ".knob::after" indicator (a 2px line, glowing, rotating around
    // --angle) exactly, just drawn twice (a soft wide pass then a bright
    // core pass) to fake the glow.
    const float lineInner = radius * 0.12f;
    const float lineOuter = radius * 0.82f;
    const auto rotation = juce::AffineTransform::rotation (toAngle).translated (centre.x, centre.y);

    juce::Point<float> p1 (0.0f, -lineInner), p2 (0.0f, -lineOuter);
    p1.applyTransform (rotation);
    p2.applyTransform (rotation);

    g.setColour (CloudShadeColours::cyan.withAlpha (0.5f));
    g.drawLine ({ p1, p2 }, 3.4f);
    g.setColour (CloudShadeColours::line);
    g.drawLine ({ p1, p2 }, 1.6f);
}

//==============================================================================
void CloudShadeLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPos, float minSliderPos, float maxSliderPos,
                                               const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style, slider);

    // Used only for the Output zone's three vertical faders (Dry/Early/
    // Late) -- matches the blueprint's ".fader-track"/".fader-fill": a
    // cyan-bordered track, filled from the bottom up to the current
    // value, same as a real physical fader.
    auto trackBounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height);

    g.setColour (CloudShadeColours::panel.withAlpha (0.7f));
    g.fillRoundedRectangle (trackBounds, 4.0f);

    // sliderPos here is the Y pixel of the current value for a vertical
    // slider (JUCE convention: smaller Y = higher value) -- fill from
    // that point down to the bottom of the track.
    auto filled = trackBounds.withTop (juce::jlimit (trackBounds.getY(), trackBounds.getBottom(), sliderPos));
    g.setColour (CloudShadeColours::cyan.withAlpha (0.55f));
    g.fillRoundedRectangle (filled, 4.0f);

    g.setColour (CloudShadeColours::cyan);
    g.drawRoundedRectangle (trackBounds.reduced (1.0f), 4.0f, 1.6f);

    // A brighter cap line right at the fill's top edge -- reads as the
    // fader cap/handle without needing a separate thumb shape.
    g.setColour (CloudShadeColours::line);
    g.drawLine (trackBounds.getX() + 2.0f, filled.getY(), trackBounds.getRight() - 2.0f, filled.getY(), 2.0f);
}

//==============================================================================
void CloudShadeLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                               bool shouldDrawButtonAsHighlighted, bool)
{
    // Freeze, Bypass, and the Reverb Tank's Pre/Post switch all draw
    // through here -- matches the blueprint's ".switch"/".led": a pill-
    // shaped outline with a glowing dot that slides from the left (off)
    // to the right (on), the natural JUCE equivalent of a static two-
    // state LED indicator.
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);
    const bool isOn = button.getToggleState();

    g.setColour (CloudShadeColours::panel.withAlpha (0.75f));
    g.fillRoundedRectangle (bounds, bounds.getHeight() * 0.5f);

    g.setColour (isOn ? CloudShadeColours::cyan
                       : (shouldDrawButtonAsHighlighted ? CloudShadeColours::muted
                                                         : CloudShadeColours::cyan.withAlpha (0.55f)));
    g.drawRoundedRectangle (bounds.reduced (0.5f), bounds.getHeight() * 0.5f, 1.6f);

    const float ledDiameter = bounds.getHeight() * 0.44f;
    const float ledY = bounds.getCentreY() - ledDiameter * 0.5f;
    const float margin = bounds.getHeight() * 0.18f;
    const float ledX = isOn ? bounds.getRight() - ledDiameter - margin : bounds.getX() + margin;

    g.setColour (CloudShadeColours::cyan.withAlpha (isOn ? 0.4f : 0.12f));
    g.fillEllipse (ledX - 3.0f, ledY - 3.0f, ledDiameter + 6.0f, ledDiameter + 6.0f);
    g.setColour (isOn ? CloudShadeColours::cyan : CloudShadeColours::muted);
    g.fillEllipse (ledX, ledY, ledDiameter, ledDiameter);
}

//==============================================================================
void CloudShadeLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                   const juce::Colour&,
                                                   bool shouldDrawButtonAsHighlighted,
                                                   bool shouldDrawButtonAsDown)
{
    // Shared by the About button, the preset LCD's prev/next chevrons,
    // and Reseed -- a plain pill/circle outline in the same cyan-wireframe
    // family as the toggle switches above, just without the LED dot
    // (these are momentary actions, not on/off state).
    auto bounds = button.getLocalBounds().toFloat().reduced (1.0f);

    g.setColour (CloudShadeColours::panel.withAlpha (shouldDrawButtonAsDown ? 0.95f : 0.75f));
    g.fillRoundedRectangle (bounds, bounds.getHeight() * 0.5f);

    g.setColour (shouldDrawButtonAsHighlighted ? CloudShadeColours::cyan
                                                : CloudShadeColours::cyan.withAlpha (0.6f));
    g.drawRoundedRectangle (bounds.reduced (0.5f), bounds.getHeight() * 0.5f, 1.4f);
}
