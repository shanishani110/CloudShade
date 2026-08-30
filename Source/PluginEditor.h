/*
    PluginEditor.h
    ---------------
    CloudShade's real interface, built to match the approved UI blueprint
    zone for zone: a single-view, two-row panel (row 1: Input / Early
    Reflections / Morph Pad / Output -- what you reach for while
    listening; row 2: Diffusion Network / Reverb Tank / Tone-EQ -- the
    deeper network-shaping controls you set once and leave), with the
    Freeze/Bypass/Reseed performance switches pinned below both rows so
    they're always visible, and a header carrying "Shani Arshad" centred
    above the "CloudShade" wordmark at all times (not just in the About
    panel), plus the small "i" About button in the corner.

    One simplification from the literal blueprint drawing: the blueprint's
    dashed zone borders and the small numbered "balloon" callouts next to
    each zone title were reference annotations for its own zone-legend
    section (see the blueprint's "02 - Zone Legend" table) -- documentation
    aids, not real UI elements, so neither is drawn here. Everything a
    musician actually touches -- the knobs, the fader, the morph pad, the
    switches, the colours, the layout -- matches the blueprint exactly.
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "MorphPadComponent.h"
#include "AboutView.h"

//==============================================================================
class CloudShadeAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    explicit CloudShadeAudioProcessorEditor (CloudShadeAudioProcessor&);
    ~CloudShadeAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct KnobWithLabel
    {
        juce::Slider slider { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox };
        juce::Label  label;
    };

    void setupKnob (KnobWithLabel&, const juce::String& labelText);
    void setupFader (juce::Slider&, juce::Label&, const juce::String& labelText);
    void setupSwitch (juce::ToggleButton&, juce::Label&, const juce::String& labelText);
    void setupZoneTitle (juce::Label&, const juce::String& text);

    // Draws "CloudShade" centred in `bounds`, "Cloud" in line colour and
    // "Shade" in cyan, at the given font size -- shared by the header (see
    // wordmarkBounds above).
    static void paintWordmark (juce::Graphics&, juce::Rectangle<int> bounds, float fontSize);

    void refreshPresetDisplay();
    void aboutButtonClicked();
    void setNormalControlsVisible (bool visible);

    CloudShadeAudioProcessor& processorRef;

    // Declared before any component that points at it, so it's destroyed
    // after every one of them.
    CloudShadeLookAndFeel lookAndFeel;

    // ---- Cached zone/panel bounds, computed in resized(), drawn in paint() ----
    juce::Rectangle<int> headerBounds, presetBarBounds, mainPanelBounds, footerBounds;
    juce::Rectangle<int> inputZone, earlyZone, morphZone, outputZone;
    juce::Rectangle<int> diffusionZone, tankZone, toneZone;

    // ---- Header ----
    juce::Label bylineLabel; // "Shani Arshad"
    // "CloudShade" itself isn't a juce::Label -- it's drawn directly in
    // paint() as two-tone text ("Cloud" in line colour, "Shade" in cyan,
    // matching the header's --cyan span in the blueprint's wordmark CSS),
    // the same technique AboutView.cpp uses for its own copy of the same
    // wordmark. wordmarkBounds is cached here in resized() so paint()
    // knows where to draw it.
    juce::Rectangle<int> wordmarkBounds;
    juce::TextButton aboutButton;

    // ---- Preset display ----
    juce::TextButton prevPresetButton, nextPresetButton;
    juce::Label presetLcdLabel;

    // ---- Row 1: Input ----
    juce::Label inputTitle;
    KnobWithLabel inputMixKnob, lowCutKnob, highCutKnob;

    // ---- Row 1: Early Reflections ----
    juce::Label earlyTitle;
    KnobWithLabel tapCountKnob, tapDecayKnob, tapPredelayKnob, tapLengthKnob;

    // ---- Row 1: Morph Pad ----
    juce::Label morphTitle;
    std::unique_ptr<MorphPadComponent> morphPad;

    // ---- Row 1: Output ----
    juce::Label outputTitle;
    juce::Slider dryOutSlider, earlyOutSlider, lateOutSlider;
    juce::Label dryOutLabel, earlyOutLabel, lateOutLabel;

    // ---- Row 2: Diffusion Network ----
    juce::Label diffusionTitle;
    KnobWithLabel earlyCountKnob, earlyFeedbackKnob, earlyModKnob,
                  lateCountKnob, lateFeedbackKnob, lateModKnob;

    // ---- Row 2: Reverb Tank ----
    juce::Label tankTitle;
    KnobWithLabel lineCountKnob, lineSizeKnob, lineDecayKnob, modAmountKnob, modRateKnob;
    juce::ToggleButton prePostSwitch;
    juce::Label prePostLabel;

    // ---- Row 2: Tone / EQ ----
    juce::Label toneTitle;
    KnobWithLabel lowShelfKnob, highShelfKnob, lowpassKnob, crossSeedKnob;

    // ---- Performance (always visible, below both rows) ----
    juce::Label performanceCaption;
    juce::ToggleButton freezeSwitch, bypassSwitch;
    juce::Label freezeLabel, bypassLabel;
    juce::TextButton reseedButton;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> inputMixAttachment, lowCutAttachment, highCutAttachment,
                                       tapCountAttachment, tapDecayAttachment, tapPredelayAttachment, tapLengthAttachment,
                                       earlyCountAttachment, earlyFeedbackAttachment, earlyModAttachment,
                                       lateCountAttachment, lateFeedbackAttachment, lateModAttachment,
                                       lineCountAttachment, lineSizeAttachment, lineDecayAttachment,
                                       modAmountAttachment, modRateAttachment,
                                       lowShelfAttachment, highShelfAttachment, lowpassAttachment, crossSeedAttachment,
                                       dryOutAttachment, earlyOutAttachment, lateOutAttachment;
    std::unique_ptr<ButtonAttachment> prePostAttachment, freezeAttachment, bypassAttachment;

    // ---- ABOUT screen -- see AboutView.h. Same "flip the whole UI"
    // pattern as the rest of the plugin family: aboutButton toggles
    // between the normal control view and aboutView, which fills this
    // editor's whole fixed bounds while shown. ----
    AboutView aboutView;
    bool showingAbout = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CloudShadeAudioProcessorEditor)
};
