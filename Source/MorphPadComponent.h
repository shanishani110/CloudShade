/*
    MorphPadComponent.h
    --------------------
    The X/Y morph pad from the approved blueprint's "Morph Pad" zone --
    one finger (or click-drag) sweeps two macro axes at once instead of
    turning two knobs. Bound directly to the morphX/morphY APVTS
    parameters via juce::ParameterAttachment, the same idiom JUCE's own
    SliderAttachment/ButtonAttachment use internally, so host automation
    and undo work on this control exactly like any normal knob -- see
    PluginProcessor.h's big top-of-file comment for how morphX/morphY are
    actually used once they reach the engine (they're a relative offset on
    top of existing knobs, not a native CloudSeed control at all).

    Dragging is clamped to the pad's own bounds and reported as a proper
    JUCE parameter gesture (beginGesture/setValueAsPartOfGesture/
    endGesture), so a host recording automation sees one clean gesture per
    drag rather than a discontinuous jump.
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class MorphPadComponent : public juce::Component
{
public:
    // xParam/yParam must outlive this component -- same lifetime contract
    // juce::ParameterAttachment itself has, and the same one every other
    // attachment in this project relies on (they're all owned by
    // PluginEditor, which is destroyed before the processor's apvts is).
    MorphPadComponent (juce::RangedAudioParameter& xParam, juce::RangedAudioParameter& yParam,
                        juce::String xAxisLabel, juce::String yAxisLabel);
    ~MorphPadComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

private:
    void updateFromMouse (const juce::MouseEvent&);

    juce::ParameterAttachment xAttachment, yAttachment;
    float xValue = 0.5f;
    float yValue = 0.5f;

    juce::String xAxisText, yAxisText;

    // Computed once in resized(), used by both paint() and the mouse
    // handlers so the pad's clickable area and its drawn area are always
    // exactly the same rectangle.
    juce::Rectangle<float> padBounds;
    juce::Rectangle<float> axisLabelBounds;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MorphPadComponent)
};
