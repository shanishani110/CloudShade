#include "AboutView.h"
#include "CustomLookAndFeel.h"

namespace
{
    const juce::String descriptionText = "Ambient / Space Reverb -- CloudSeed Engine";

    const juce::String licenseText =
        "Reverb core (c) Ghost Note Audio, used under the MIT License -- "
        "CloudShade is an independent product built on their open-source "
        "CloudSeedCore engine.";
}

//==============================================================================
AboutView::AboutView() = default;

void AboutView::resized()
{
    auto area = getLocalBounds().toFloat();
    const float plateWidth  = juce::jmin (480.0f, area.getWidth() - 40.0f);
    const float plateHeight = juce::jmin (320.0f, area.getHeight() - 40.0f);
    plateBounds = juce::Rectangle<float> (plateWidth, plateHeight).withCentre (area.getCentre());
}

void AboutView::paint (juce::Graphics& g)
{
    // Same near-opaque dark scrim + panel the blueprint's own
    // ".about-overlay" uses (background:rgba(4,16,29,0.97)).
    g.setColour (CloudShadeColours::lcdBackground.withAlpha (0.97f));
    g.fillRoundedRectangle (getLocalBounds().toFloat(), 10.0f);

    g.setColour (CloudShadeColours::cyan.withAlpha (0.5f));
    g.drawRoundedRectangle (plateBounds.reduced (0.5f), 8.0f, 1.4f);

    auto content = plateBounds.reduced (24.0f);

    // ---- Wordmark: "Cloud" in line colour, "Shade" in cyan, matching
    // the header's own brand-block treatment exactly. ----
    auto wordmarkArea = content.removeFromTop (46.0f);
    juce::GlyphArrangement glyphs;
    auto wordmarkFont = juce::Font (juce::FontOptions (30.0f, juce::Font::bold)).withExtraKerningFactor (0.05f);

    // Measure both halves so the two-colour wordmark can be centred as
    // one unit rather than each half centring independently.
    juce::GlyphArrangement measuring;
    measuring.addLineOfText (wordmarkFont, "CloudShade", 0.0f, 0.0f);
    const float totalWidth = measuring.getBoundingBox (0, -1, true).getWidth();
    const float startX = wordmarkArea.getCentreX() - totalWidth * 0.5f;
    const float baselineY = wordmarkArea.getCentreY() + wordmarkFont.getHeight() * 0.32f;

    juce::GlyphArrangement cloudGlyphs;
    cloudGlyphs.addLineOfText (wordmarkFont, "Cloud", startX, baselineY);
    const float cloudWidth = cloudGlyphs.getBoundingBox (0, -1, true).getWidth();

    g.setColour (CloudShadeColours::line);
    cloudGlyphs.draw (g);

    juce::GlyphArrangement shadeGlyphs;
    shadeGlyphs.addLineOfText (wordmarkFont, "Shade", startX + cloudWidth, baselineY);
    g.setColour (CloudShadeColours::cyan);
    shadeGlyphs.draw (g);

    content.removeFromTop (6.0f);

    // ---- Description ----
    g.setColour (CloudShadeColours::muted);
    g.setFont (juce::Font (juce::FontOptions (14.0f)));
    g.drawText (descriptionText, content.removeFromTop (22.0f).toNearestInt(), juce::Justification::centred, false);

    // ---- Version ----
    g.setColour (CloudShadeColours::muted);
    g.setFont (juce::Font (juce::FontOptions (11.5f)));
    g.drawText ("Version " + juce::String (JucePlugin_VersionString), content.removeFromTop (20.0f).toNearestInt(),
                juce::Justification::centred, false);

    content.removeFromTop (14.0f);

    // ---- Developer credit -- Bebas Neue, matching the header byline's
    // treatment of the company name (see CloudShadeFonts) ----
    g.setColour (CloudShadeColours::line);
    g.setFont (juce::Font (juce::FontOptions (CloudShadeFonts::getBebasNeueTypeface())).withHeight (16.0f));
    g.drawText ("DEVELOPED BY SHANI ARSHAD", content.removeFromTop (22.0f).toNearestInt(),
                juce::Justification::centred, false);

    content.removeFromTop (16.0f);

    // ---- Engine license credit -- per Ghost Note Audio's own README
    // request, and the MIT license's attribution requirement (see
    // Source/cloudseed-core/LICENSE.txt). ----
    g.setColour (CloudShadeColours::muted);
    g.setFont (juce::Font (juce::FontOptions (11.0f)));
    g.drawFittedText (licenseText, content.toNearestInt(), juce::Justification::centredTop, 4);
}
