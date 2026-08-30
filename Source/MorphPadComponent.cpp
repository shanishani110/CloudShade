#include "MorphPadComponent.h"
#include "CustomLookAndFeel.h"

MorphPadComponent::MorphPadComponent (juce::RangedAudioParameter& xParam, juce::RangedAudioParameter& yParam,
                                       juce::String xAxisLabel, juce::String yAxisLabel)
    : xAttachment (xParam, [this] (float v) { xValue = v; repaint(); }, nullptr),
      yAttachment (yParam, [this] (float v) { yValue = v; repaint(); }, nullptr),
      xAxisText (std::move (xAxisLabel)),
      yAxisText (std::move (yAxisLabel))
{
    // Picks up whatever the parameters' current values actually are (a
    // reloaded session, a loaded preset) rather than assuming dead-centre
    // -- xValue/yValue get set for real the moment this fires, via the
    // callbacks above.
    xAttachment.sendInitialUpdate();
    yAttachment.sendInitialUpdate();
}

MorphPadComponent::~MorphPadComponent() = default;

//==============================================================================
void MorphPadComponent::resized()
{
    auto area = getLocalBounds().toFloat();
    axisLabelBounds = area.removeFromBottom (14.0f);

    // A square pad, as large as the remaining space allows, centred in
    // whatever's left -- matches the blueprint's fixed 146x146 .xy-pad,
    // just sized to fit this zone's actual slot instead of a hardcoded
    // pixel count.
    const float side = juce::jmin (area.getWidth(), area.getHeight());
    padBounds = juce::Rectangle<float> (side, side).withCentre (area.getCentre());
}

void MorphPadComponent::paint (juce::Graphics& g)
{
    // Pad background + faint grid, matching the blueprint's ".xy-pad"
    // repeating-linear-gradient grid lines every 20px.
    g.setColour (CloudShadeColours::panel.withAlpha (0.6f));
    g.fillRoundedRectangle (padBounds, 6.0f);

    g.setColour (CloudShadeColours::line.withAlpha (0.07f));
    const float step = 20.0f;
    for (float gx = padBounds.getX() + step; gx < padBounds.getRight(); gx += step)
        g.drawVerticalLine ((int) gx, padBounds.getY(), padBounds.getBottom());
    for (float gy = padBounds.getY() + step; gy < padBounds.getBottom(); gy += step)
        g.drawHorizontalLine ((int) gy, padBounds.getX(), padBounds.getRight());

    g.setColour (CloudShadeColours::cyan);
    g.drawRoundedRectangle (padBounds.reduced (1.0f), 6.0f, 2.0f);

    // The dot -- X sweeps left (0) to right (1) same as the parameter's
    // own normalised range; Y is drawn inverted (1 = top) so dragging
    // upward reads as "more", the natural way an X/Y pad is expected to
    // behave, even though the underlying parameter itself has no
    // intrinsic up/down meaning.
    const auto dotX = padBounds.getX() + xValue * padBounds.getWidth();
    const auto dotY = padBounds.getY() + (1.0f - yValue) * padBounds.getHeight();
    const float dotR = 6.0f;

    g.setColour (CloudShadeColours::cyan.withAlpha (0.35f));
    g.fillEllipse (dotX - dotR * 2.4f, dotY - dotR * 2.4f, dotR * 4.8f, dotR * 4.8f);
    g.setColour (CloudShadeColours::cyan);
    g.fillEllipse (dotX - dotR, dotY - dotR, dotR * 2.0f, dotR * 2.0f);

    g.setColour (CloudShadeColours::muted);
    g.setFont (juce::Font (juce::FontOptions (9.5f)));
    g.drawText (xAxisText + "  \xc2\xb7  " + yAxisText, axisLabelBounds.toNearestInt(),
                juce::Justification::centred, false);
}

//==============================================================================
void MorphPadComponent::updateFromMouse (const juce::MouseEvent& e)
{
    if (padBounds.getWidth() <= 0.0f || padBounds.getHeight() <= 0.0f)
        return;

    const float nx = juce::jlimit (0.0f, 1.0f, (e.position.x - padBounds.getX()) / padBounds.getWidth());
    const float ny = 1.0f - juce::jlimit (0.0f, 1.0f, (e.position.y - padBounds.getY()) / padBounds.getHeight());

    xAttachment.setValueAsPartOfGesture (nx);
    yAttachment.setValueAsPartOfGesture (ny);
}

void MorphPadComponent::mouseDown (const juce::MouseEvent& e)
{
    xAttachment.beginGesture();
    yAttachment.beginGesture();
    updateFromMouse (e);
}

void MorphPadComponent::mouseDrag (const juce::MouseEvent& e)
{
    updateFromMouse (e);
}

void MorphPadComponent::mouseUp (const juce::MouseEvent&)
{
    xAttachment.endGesture();
    yAttachment.endGesture();
}
