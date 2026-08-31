/*
    CustomLookAndFeel.h
    --------------------
    CloudShade's own look, drawn from scratch to match the approved UI
    blueprint's "cyan wireframe on dark navy" language exactly -- this is
    NOT a reuse of Shaverb's brushed-metal knob style (see
    ShaverbLookAndFeel in that project for comparison). Every shape here
    traces straight back to one rule in the blueprint's CSS:

        .knob            -> drawRotarySlider()   (circle + radial glow + pointer)
        .fader-track/fill -> drawLinearSlider()   (vertical bar, cyan fill from the bottom)
        .switch / .led    -> drawToggleButton()   (pill outline, sliding glow dot)
        .about-btn / chevrons -> drawButtonBackground() (round/pill outline, same family)

    One instance is shared by every control in the editor -- unlike
    Shaverb's per-panel accent colours (teal/amber/violet/crimson), the
    blueprint uses a single cyan accent everywhere (amber is reserved for
    the LCD preset readout only, which is drawn as a plain juce::Label
    rather than through this class -- see PluginEditor.cpp).
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace CloudShadeColours
{
    static const juce::Colour background   { 0xff081c33 }; // --bp-bg
    static const juce::Colour panel        { 0xff0d2947 }; // --bp-panel
    static const juce::Colour panelAlt     { 0xff113459 }; // --bp-panel-alt
    static const juce::Colour line         { 0xffdff1fb }; // --line
    static const juce::Colour cyan         { 0xff4fd8ff }; // --cyan
    static const juce::Colour amber        { 0xffffb454 }; // --amber
    static const juce::Colour muted        { 0xff7ea3c4 }; // --muted
    static const juce::Colour borderFaint  { 0x24dff1fb }; // --border-faint  (alpha ~0.14)
    static const juce::Colour borderFaint2 { 0x38dff1fb }; // --border-faint2 (alpha ~0.22)
    static const juce::Colour lcdBackground{ 0xff04101d };
}

//==============================================================================
// The one embedded display font the plugin family shares: Bebas Neue,
// used for the "SHANI ARSHAD" byline (header + About screen credit) so it
// renders identically everywhere, regardless of whether that font happens
// to be installed on the machine running the plugin. See
// CloudShadeFonts::getBebasNeueTypeface() in CustomLookAndFeel.cpp.
namespace CloudShadeFonts
{
    juce::Typeface::Ptr getBebasNeueTypeface();
}

//==============================================================================
class CloudShadeLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CloudShadeLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                            float sliderPosProportional, float rotaryStartAngle,
                            float rotaryEndAngle, juce::Slider&) override;

    void drawLinearSlider (juce::Graphics&, int x, int y, int width, int height,
                            float sliderPos, float minSliderPos, float maxSliderPos,
                            const juce::Slider::SliderStyle, juce::Slider&) override;

    void drawToggleButton (juce::Graphics&, juce::ToggleButton&,
                            bool shouldDrawButtonAsHighlighted,
                            bool shouldDrawButtonAsDown) override;

    // Shared by every plain juce::TextButton in the editor (the About
    // button, the preset LCD's prev/next chevrons, and Reseed) -- draws
    // the same pill/circle cyan-outline shape the toggle switches use, so
    // every clickable control in the plugin reads as one visual family.
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour& backgroundColour,
                                bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    // The LOAD menu (see PluginEditor.cpp's showLoadPresetMenu()) is a
    // real OS-level popup window, not a child component of the editor --
    // so it draws with LookAndFeel_V4's own default look/size unless
    // this is explicitly given to PopupMenu::setLookAndFeel() before the
    // menu is shown (see the constructor's PopupMenu colours above for
    // the rest of the theming; this covers the font, since the base
    // class's own default -- 17pt -- reads noticeably bigger than
    // everything else in the plugin).
    juce::Font getPopupMenuFont() override;
};
