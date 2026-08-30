/*
    Presets.h
    ---------
    CloudShade's factory preset library -- 20 hand-designed starting
    points covering a broad range of the plugin's sonic range (short
    tight rooms through vast ambient washes, bright shimmer through
    total darkness), browsed with the LCD's prev/next arrows or the
    LOAD button's "Factory Presets" submenu. On top of these, a separate
    user preset system (see PluginProcessor.h's getUserPresetsFolder()
    and friends, and the LOAD/SAVE buttons in PluginEditor.cpp) lets you
    save and recall your own tweaks the same way.

    Every preset here deliberately keeps Mix at 100% wet (see
    ParamIDs::mix) -- these are reverb-character presets, not dry/wet
    balance presets; how much of your own dry signal to blend back in
    is left as a separate decision for whatever's actually in the
    session, made with the Mix knob itself once one of these is loaded.

    Every one of these is a first pass, tuned by ear during design
    rather than against real source material in a mix -- treat them as
    strong starting points worth adjusting further, the same spirit the
    plugin's very first two presets (long since replaced by this
    fuller set) were built in.
*/

#pragma once

#include <juce_core/juce_core.h>
#include <vector>
#include <utility>
#include "PluginProcessor.h"

struct FactoryPreset
{
    juce::String name;
    std::vector<std::pair<juce::String, float>> values;
};

inline const std::vector<FactoryPreset>& getFactoryPresets()
{
    static const std::vector<FactoryPreset> presets
    {
        {
            "Glass Chapel",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.55f },
                { ParamIDs::highCut,  0.35f },

                { ParamIDs::tapCount,    0.35f },
                { ParamIDs::tapDecay,    0.85f },
                { ParamIDs::tapPredelay, 0.05f },
                { ParamIDs::tapLength,   0.9f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.4f },
                { ParamIDs::earlyFeedback, 0.75f },
                { ParamIDs::earlyMod,      0.2f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.82f },
                { ParamIDs::lateMod,       0.2f },

                { ParamIDs::lineCount, 0.9f },
                { ParamIDs::lineSize,  0.75f },
                { ParamIDs::lineDecay, 0.8f },
                { ParamIDs::modAmount, 0.3f },
                { ParamIDs::modRate,   0.25f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.5f },
                { ParamIDs::highShelf, 0.82f },
                { ParamIDs::lowpass,   0.95f },
                { ParamIDs::crossSeed, 0.15f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.5f },
                { ParamIDs::lateOut,  0.65f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.2f },
                { ParamIDs::seedDiffusion,     0.55f },
                { ParamIDs::seedDelay,         0.3f },
                { ParamIDs::seedPostDiffusion, 0.7f },
            }
        },
        {
            "Velvet Room",
            {
                { ParamIDs::inputMix, 0.25f },
                { ParamIDs::lowCut,   0.6f },
                { ParamIDs::highCut,  0.3f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.6f },
                { ParamIDs::tapPredelay, 0.0f },
                { ParamIDs::tapLength,   0.5f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.6f },
                { ParamIDs::earlyMod,      0.1f },
                { ParamIDs::lateCount,     0.3f },
                { ParamIDs::lateFeedback,  0.55f },
                { ParamIDs::lateMod,       0.1f },

                { ParamIDs::lineCount, 0.6f },
                { ParamIDs::lineSize,  0.35f },
                { ParamIDs::lineDecay, 0.4f },
                { ParamIDs::modAmount, 0.15f },
                { ParamIDs::modRate,   0.18f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.6f },
                { ParamIDs::highShelf, 0.55f },
                { ParamIDs::lowpass,   0.8f },
                { ParamIDs::crossSeed, 0.05f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.55f },
                { ParamIDs::lateOut,  0.4f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.45f },
                { ParamIDs::seedDiffusion,     0.1f },
                { ParamIDs::seedDelay,         0.6f },
                { ParamIDs::seedPostDiffusion, 0.25f },
            }
        },
        {
            "Shimmer Veil",
            {
                { ParamIDs::inputMix, 0.2f },
                { ParamIDs::lowCut,   0.45f },
                { ParamIDs::highCut,  0.55f },

                { ParamIDs::tapCount,    0.25f },
                { ParamIDs::tapDecay,    0.7f },
                { ParamIDs::tapPredelay, 0.08f },
                { ParamIDs::tapLength,   0.75f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.3f },
                { ParamIDs::earlyFeedback, 0.7f },
                { ParamIDs::earlyMod,      0.45f },
                { ParamIDs::lateCount,     0.4f },
                { ParamIDs::lateFeedback,  0.78f },
                { ParamIDs::lateMod,       0.5f },

                { ParamIDs::lineCount, 0.8f },
                { ParamIDs::lineSize,  0.6f },
                { ParamIDs::lineDecay, 0.7f },
                { ParamIDs::modAmount, 0.55f },
                { ParamIDs::modRate,   0.45f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.4f },
                { ParamIDs::highShelf, 0.85f },
                { ParamIDs::lowpass,   0.97f },
                { ParamIDs::crossSeed, 0.35f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.45f },
                { ParamIDs::lateOut,  0.7f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.8f },
                { ParamIDs::seedDiffusion,     0.3f },
                { ParamIDs::seedDelay,         0.15f },
                { ParamIDs::seedPostDiffusion, 0.6f },
            }
        },
        {
            "Midnight Cave",
            {
                { ParamIDs::inputMix, 0.35f },
                { ParamIDs::lowCut,   0.7f },
                { ParamIDs::highCut,  0.15f },

                { ParamIDs::tapCount,    0.2f },
                { ParamIDs::tapDecay,    0.9f },
                { ParamIDs::tapPredelay, 0.1f },
                { ParamIDs::tapLength,   0.95f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.3f },
                { ParamIDs::earlyFeedback, 0.7f },
                { ParamIDs::earlyMod,      0.1f },
                { ParamIDs::lateCount,     0.45f },
                { ParamIDs::lateFeedback,  0.85f },
                { ParamIDs::lateMod,       0.1f },

                { ParamIDs::lineCount, 0.85f },
                { ParamIDs::lineSize,  0.8f },
                { ParamIDs::lineDecay, 0.88f },
                { ParamIDs::modAmount, 0.2f },
                { ParamIDs::modRate,   0.15f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.65f },
                { ParamIDs::highShelf, 0.3f },
                { ParamIDs::lowpass,   0.55f },
                { ParamIDs::crossSeed, 0.1f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.4f },
                { ParamIDs::lateOut,  0.7f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.1f },
                { ParamIDs::seedDiffusion,     0.75f },
                { ParamIDs::seedDelay,         0.4f },
                { ParamIDs::seedPostDiffusion, 0.2f },
            }
        },
        {
            "Vocal Plate",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.55f },
                { ParamIDs::highCut,  0.4f },

                { ParamIDs::tapCount,    0.45f },
                { ParamIDs::tapDecay,    0.65f },
                { ParamIDs::tapPredelay, 0.02f },
                { ParamIDs::tapLength,   0.55f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.5f },
                { ParamIDs::earlyFeedback, 0.72f },
                { ParamIDs::earlyMod,      0.18f },
                { ParamIDs::lateCount,     0.4f },
                { ParamIDs::lateFeedback,  0.68f },
                { ParamIDs::lateMod,       0.16f },

                { ParamIDs::lineCount, 0.7f },
                { ParamIDs::lineSize,  0.45f },
                { ParamIDs::lineDecay, 0.55f },
                { ParamIDs::modAmount, 0.25f },
                { ParamIDs::modRate,   0.22f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.5f },
                { ParamIDs::highShelf, 0.78f },
                { ParamIDs::lowpass,   0.92f },
                { ParamIDs::crossSeed, 0.1f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.58f },
                { ParamIDs::lateOut,  0.5f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.35f },
                { ParamIDs::seedDiffusion,     0.65f },
                { ParamIDs::seedDelay,         0.5f },
                { ParamIDs::seedPostDiffusion, 0.4f },
            }
        },
        {
            "Drum Chamber",
            {
                { ParamIDs::inputMix, 0.4f },
                { ParamIDs::lowCut,   0.5f },
                { ParamIDs::highCut,  0.35f },

                { ParamIDs::tapCount,    0.55f },
                { ParamIDs::tapDecay,    0.5f },
                { ParamIDs::tapPredelay, 0.0f },
                { ParamIDs::tapLength,   0.35f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.6f },
                { ParamIDs::earlyFeedback, 0.65f },
                { ParamIDs::earlyMod,      0.1f },
                { ParamIDs::lateCount,     0.25f },
                { ParamIDs::lateFeedback,  0.45f },
                { ParamIDs::lateMod,       0.08f },

                { ParamIDs::lineCount, 0.5f },
                { ParamIDs::lineSize,  0.25f },
                { ParamIDs::lineDecay, 0.3f },
                { ParamIDs::modAmount, 0.1f },
                { ParamIDs::modRate,   0.15f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.55f },
                { ParamIDs::highShelf, 0.6f },
                { ParamIDs::lowpass,   0.85f },
                { ParamIDs::crossSeed, 0.0f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.65f },
                { ParamIDs::lateOut,  0.3f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.55f },
                { ParamIDs::seedDiffusion,     0.2f },
                { ParamIDs::seedDelay,         0.7f },
                { ParamIDs::seedPostDiffusion, 0.1f },
            }
        },
        {
            "Ambient Horizon",
            {
                { ParamIDs::inputMix, 0.2f },
                { ParamIDs::lowCut,   0.5f },
                { ParamIDs::highCut,  0.45f },

                { ParamIDs::tapCount,    0.2f },
                { ParamIDs::tapDecay,    0.8f },
                { ParamIDs::tapPredelay, 0.15f },
                { ParamIDs::tapLength,   0.9f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.25f },
                { ParamIDs::earlyFeedback, 0.65f },
                { ParamIDs::earlyMod,      0.25f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.82f },
                { ParamIDs::lateMod,       0.3f },

                { ParamIDs::lineCount, 0.95f },
                { ParamIDs::lineSize,  0.85f },
                { ParamIDs::lineDecay, 0.82f },
                { ParamIDs::modAmount, 0.35f },
                { ParamIDs::modRate,   0.12f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.45f },
                { ParamIDs::highShelf, 0.7f },
                { ParamIDs::lowpass,   0.9f },
                { ParamIDs::crossSeed, 0.45f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.4f },
                { ParamIDs::lateOut,  0.68f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.65f },
                { ParamIDs::seedDiffusion,     0.45f },
                { ParamIDs::seedDelay,         0.85f },
                { ParamIDs::seedPostDiffusion, 0.3f },
            }
        },
        {
            "Frozen Lake",
            {
                { ParamIDs::inputMix, 0.25f },
                { ParamIDs::lowCut,   0.4f },
                { ParamIDs::highCut,  0.55f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.6f },
                { ParamIDs::tapPredelay, 0.03f },
                { ParamIDs::tapLength,   0.6f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.68f },
                { ParamIDs::earlyMod,      0.3f },
                { ParamIDs::lateCount,     0.35f },
                { ParamIDs::lateFeedback,  0.65f },
                { ParamIDs::lateMod,       0.28f },

                { ParamIDs::lineCount, 0.7f },
                { ParamIDs::lineSize,  0.5f },
                { ParamIDs::lineDecay, 0.58f },
                { ParamIDs::modAmount, 0.3f },
                { ParamIDs::modRate,   0.3f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.35f },
                { ParamIDs::highShelf, 0.88f },
                { ParamIDs::lowpass,   0.97f },
                { ParamIDs::crossSeed, 0.25f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.5f },
                { ParamIDs::lateOut,  0.55f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.25f },
                { ParamIDs::seedDiffusion,     0.5f },
                { ParamIDs::seedDelay,         0.75f },
                { ParamIDs::seedPostDiffusion, 0.55f },
            }
        },
        {
            "Ghost Choir",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.55f },
                { ParamIDs::highCut,  0.35f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.8f },
                { ParamIDs::tapPredelay, 0.1f },
                { ParamIDs::tapLength,   0.85f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.75f },
                { ParamIDs::earlyMod,      0.55f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.8f },
                { ParamIDs::lateMod,       0.6f },

                { ParamIDs::lineCount, 0.85f },
                { ParamIDs::lineSize,  0.65f },
                { ParamIDs::lineDecay, 0.78f },
                { ParamIDs::modAmount, 0.6f },
                { ParamIDs::modRate,   0.4f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.5f },
                { ParamIDs::highShelf, 0.7f },
                { ParamIDs::lowpass,   0.88f },
                { ParamIDs::crossSeed, 0.3f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.45f },
                { ParamIDs::lateOut,  0.62f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.4f },
                { ParamIDs::seedDiffusion,     0.85f },
                { ParamIDs::seedDelay,         0.2f },
                { ParamIDs::seedPostDiffusion, 0.65f },
            }
        },
        {
            "Stone Hall",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.58f },
                { ParamIDs::highCut,  0.3f },

                { ParamIDs::tapCount,    0.35f },
                { ParamIDs::tapDecay,    0.75f },
                { ParamIDs::tapPredelay, 0.04f },
                { ParamIDs::tapLength,   0.8f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.4f },
                { ParamIDs::earlyFeedback, 0.73f },
                { ParamIDs::earlyMod,      0.2f },
                { ParamIDs::lateCount,     0.45f },
                { ParamIDs::lateFeedback,  0.78f },
                { ParamIDs::lateMod,       0.18f },

                { ParamIDs::lineCount, 0.8f },
                { ParamIDs::lineSize,  0.6f },
                { ParamIDs::lineDecay, 0.68f },
                { ParamIDs::modAmount, 0.28f },
                { ParamIDs::modRate,   0.24f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.55f },
                { ParamIDs::highShelf, 0.72f },
                { ParamIDs::lowpass,   0.9f },
                { ParamIDs::crossSeed, 0.15f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.5f },
                { ParamIDs::lateOut,  0.58f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.5f },
                { ParamIDs::seedDiffusion,     0.5f },
                { ParamIDs::seedDelay,         0.5f },
                { ParamIDs::seedPostDiffusion, 0.5f },
            }
        },
        {
            "Underwater Drift",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.65f },
                { ParamIDs::highCut,  0.1f },

                { ParamIDs::tapCount,    0.2f },
                { ParamIDs::tapDecay,    0.7f },
                { ParamIDs::tapPredelay, 0.12f },
                { ParamIDs::tapLength,   0.7f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.25f },
                { ParamIDs::earlyFeedback, 0.6f },
                { ParamIDs::earlyMod,      0.35f },
                { ParamIDs::lateCount,     0.35f },
                { ParamIDs::lateFeedback,  0.7f },
                { ParamIDs::lateMod,       0.3f },

                { ParamIDs::lineCount, 0.7f },
                { ParamIDs::lineSize,  0.6f },
                { ParamIDs::lineDecay, 0.72f },
                { ParamIDs::modAmount, 0.4f },
                { ParamIDs::modRate,   0.1f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.7f },
                { ParamIDs::highShelf, 0.2f },
                { ParamIDs::lowpass,   0.35f },
                { ParamIDs::crossSeed, 0.2f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.35f },
                { ParamIDs::lateOut,  0.55f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.15f },
                { ParamIDs::seedDiffusion,     0.35f },
                { ParamIDs::seedDelay,         0.55f },
                { ParamIDs::seedPostDiffusion, 0.75f },
            }
        },
        {
            "Crystal Cathedral",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.5f },
                { ParamIDs::highCut,  0.4f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.9f },
                { ParamIDs::tapPredelay, 0.08f },
                { ParamIDs::tapLength,   0.95f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.78f },
                { ParamIDs::earlyMod,      0.22f },
                { ParamIDs::lateCount,     0.55f },
                { ParamIDs::lateFeedback,  0.88f },
                { ParamIDs::lateMod,       0.2f },

                { ParamIDs::lineCount, 1.0f },
                { ParamIDs::lineSize,  0.9f },
                { ParamIDs::lineDecay, 0.9f },
                { ParamIDs::modAmount, 0.32f },
                { ParamIDs::modRate,   0.2f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.45f },
                { ParamIDs::highShelf, 0.85f },
                { ParamIDs::lowpass,   0.96f },
                { ParamIDs::crossSeed, 0.2f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.45f },
                { ParamIDs::lateOut,  0.7f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.3f },
                { ParamIDs::seedDiffusion,     0.6f },
                { ParamIDs::seedDelay,         0.9f },
                { ParamIDs::seedPostDiffusion, 0.45f },
            }
        },
        {
            "Analog Spring",
            {
                { ParamIDs::inputMix, 0.35f },
                { ParamIDs::lowCut,   0.5f },
                { ParamIDs::highCut,  0.45f },

                { ParamIDs::tapCount,    0.5f },
                { ParamIDs::tapDecay,    0.45f },
                { ParamIDs::tapPredelay, 0.0f },
                { ParamIDs::tapLength,   0.3f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.55f },
                { ParamIDs::earlyFeedback, 0.6f },
                { ParamIDs::earlyMod,      0.4f },
                { ParamIDs::lateCount,     0.3f },
                { ParamIDs::lateFeedback,  0.5f },
                { ParamIDs::lateMod,       0.45f },

                { ParamIDs::lineCount, 0.5f },
                { ParamIDs::lineSize,  0.2f },
                { ParamIDs::lineDecay, 0.32f },
                { ParamIDs::modAmount, 0.5f },
                { ParamIDs::modRate,   0.5f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.4f },
                { ParamIDs::highShelf, 0.75f },
                { ParamIDs::lowpass,   0.88f },
                { ParamIDs::crossSeed, 0.3f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.6f },
                { ParamIDs::lateOut,  0.35f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.7f },
                { ParamIDs::seedDiffusion,     0.15f },
                { ParamIDs::seedDelay,         0.85f },
                { ParamIDs::seedPostDiffusion, 0.5f },
            }
        },
        {
            "Nebula Wash",
            {
                { ParamIDs::inputMix, 0.2f },
                { ParamIDs::lowCut,   0.48f },
                { ParamIDs::highCut,  0.5f },

                { ParamIDs::tapCount,    0.2f },
                { ParamIDs::tapDecay,    0.85f },
                { ParamIDs::tapPredelay, 0.15f },
                { ParamIDs::tapLength,   0.92f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.25f },
                { ParamIDs::earlyFeedback, 0.68f },
                { ParamIDs::earlyMod,      0.3f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.85f },
                { ParamIDs::lateMod,       0.35f },

                { ParamIDs::lineCount, 0.95f },
                { ParamIDs::lineSize,  0.88f },
                { ParamIDs::lineDecay, 0.85f },
                { ParamIDs::modAmount, 0.4f },
                { ParamIDs::modRate,   0.1f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.4f },
                { ParamIDs::highShelf, 0.75f },
                { ParamIDs::lowpass,   0.93f },
                { ParamIDs::crossSeed, 0.5f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.38f },
                { ParamIDs::lateOut,  0.68f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.55f },
                { ParamIDs::seedDiffusion,     0.75f },
                { ParamIDs::seedDelay,         0.35f },
                { ParamIDs::seedPostDiffusion, 0.9f },
            }
        },
        {
            "Tight Studio",
            {
                { ParamIDs::inputMix, 0.4f },
                { ParamIDs::lowCut,   0.55f },
                { ParamIDs::highCut,  0.3f },

                { ParamIDs::tapCount,    0.4f },
                { ParamIDs::tapDecay,    0.4f },
                { ParamIDs::tapPredelay, 0.0f },
                { ParamIDs::tapLength,   0.25f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.45f },
                { ParamIDs::earlyFeedback, 0.5f },
                { ParamIDs::earlyMod,      0.05f },
                { ParamIDs::lateCount,     0.2f },
                { ParamIDs::lateFeedback,  0.35f },
                { ParamIDs::lateMod,       0.05f },

                { ParamIDs::lineCount, 0.4f },
                { ParamIDs::lineSize,  0.15f },
                { ParamIDs::lineDecay, 0.2f },
                { ParamIDs::modAmount, 0.08f },
                { ParamIDs::modRate,   0.12f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.55f },
                { ParamIDs::highShelf, 0.6f },
                { ParamIDs::lowpass,   0.8f },
                { ParamIDs::crossSeed, 0.0f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.6f },
                { ParamIDs::lateOut,  0.25f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.3f },
                { ParamIDs::seedDiffusion,     0.3f },
                { ParamIDs::seedDelay,         0.3f },
                { ParamIDs::seedPostDiffusion, 0.3f },
            }
        },
        {
            "Dark Matter",
            {
                { ParamIDs::inputMix, 0.3f },
                { ParamIDs::lowCut,   0.75f },
                { ParamIDs::highCut,  0.08f },

                { ParamIDs::tapCount,    0.18f },
                { ParamIDs::tapDecay,    0.95f },
                { ParamIDs::tapPredelay, 0.1f },
                { ParamIDs::tapLength,   0.97f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.25f },
                { ParamIDs::earlyFeedback, 0.78f },
                { ParamIDs::earlyMod,      0.12f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.9f },
                { ParamIDs::lateMod,       0.1f },

                { ParamIDs::lineCount, 0.9f },
                { ParamIDs::lineSize,  0.85f },
                { ParamIDs::lineDecay, 0.92f },
                { ParamIDs::modAmount, 0.22f },
                { ParamIDs::modRate,   0.1f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.75f },
                { ParamIDs::highShelf, 0.15f },
                { ParamIDs::lowpass,   0.4f },
                { ParamIDs::crossSeed, 0.1f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.35f },
                { ParamIDs::lateOut,  0.68f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.05f },
                { ParamIDs::seedDiffusion,     0.85f },
                { ParamIDs::seedDelay,         0.6f },
                { ParamIDs::seedPostDiffusion, 0.25f },
            }
        },
        {
            "Silver Mist",
            {
                { ParamIDs::inputMix, 0.28f },
                { ParamIDs::lowCut,   0.5f },
                { ParamIDs::highCut,  0.45f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.65f },
                { ParamIDs::tapPredelay, 0.05f },
                { ParamIDs::tapLength,   0.65f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.68f },
                { ParamIDs::earlyMod,      0.28f },
                { ParamIDs::lateCount,     0.35f },
                { ParamIDs::lateFeedback,  0.68f },
                { ParamIDs::lateMod,       0.25f },

                { ParamIDs::lineCount, 0.7f },
                { ParamIDs::lineSize,  0.5f },
                { ParamIDs::lineDecay, 0.58f },
                { ParamIDs::modAmount, 0.32f },
                { ParamIDs::modRate,   0.28f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.45f },
                { ParamIDs::highShelf, 0.78f },
                { ParamIDs::lowpass,   0.93f },
                { ParamIDs::crossSeed, 0.2f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.5f },
                { ParamIDs::lateOut,  0.5f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.6f },
                { ParamIDs::seedDiffusion,     0.4f },
                { ParamIDs::seedDelay,         0.7f },
                { ParamIDs::seedPostDiffusion, 0.35f },
            }
        },
        {
            "Cathedral Bloom",
            {
                { ParamIDs::inputMix, 0.25f },
                { ParamIDs::lowCut,   0.52f },
                { ParamIDs::highCut,  0.38f },

                { ParamIDs::tapCount,    0.3f },
                { ParamIDs::tapDecay,    0.82f },
                { ParamIDs::tapPredelay, 0.22f },
                { ParamIDs::tapLength,   0.88f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.35f },
                { ParamIDs::earlyFeedback, 0.76f },
                { ParamIDs::earlyMod,      0.25f },
                { ParamIDs::lateCount,     0.5f },
                { ParamIDs::lateFeedback,  0.84f },
                { ParamIDs::lateMod,       0.22f },

                { ParamIDs::lineCount, 0.88f },
                { ParamIDs::lineSize,  0.78f },
                { ParamIDs::lineDecay, 0.8f },
                { ParamIDs::modAmount, 0.3f },
                { ParamIDs::modRate,   0.18f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.5f },
                { ParamIDs::highShelf, 0.78f },
                { ParamIDs::lowpass,   0.94f },
                { ParamIDs::crossSeed, 0.25f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.42f },
                { ParamIDs::lateOut,  0.65f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.45f },
                { ParamIDs::seedDiffusion,     0.55f },
                { ParamIDs::seedDelay,         0.4f },
                { ParamIDs::seedPostDiffusion, 0.8f },
            }
        },
        {
            "Broken Radio",
            {
                { ParamIDs::inputMix, 0.5f },
                { ParamIDs::lowCut,   0.35f },
                { ParamIDs::highCut,  0.7f },

                { ParamIDs::tapCount,    0.35f },
                { ParamIDs::tapDecay,    0.5f },
                { ParamIDs::tapPredelay, 0.0f },
                { ParamIDs::tapLength,   0.4f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.3f },
                { ParamIDs::earlyFeedback, 0.55f },
                { ParamIDs::earlyMod,      0.15f },
                { ParamIDs::lateCount,     0.25f },
                { ParamIDs::lateFeedback,  0.5f },
                { ParamIDs::lateMod,       0.12f },

                { ParamIDs::lineCount, 0.45f },
                { ParamIDs::lineSize,  0.3f },
                { ParamIDs::lineDecay, 0.35f },
                { ParamIDs::modAmount, 0.18f },
                { ParamIDs::modRate,   0.35f },
                { ParamIDs::prePost,   0.0f },

                { ParamIDs::lowShelf,  0.3f },
                { ParamIDs::highShelf, 0.35f },
                { ParamIDs::lowpass,   0.5f },
                { ParamIDs::crossSeed, 0.55f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.55f },
                { ParamIDs::lateOut,  0.3f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.9f },
                { ParamIDs::seedDiffusion,     0.05f },
                { ParamIDs::seedDelay,         0.95f },
                { ParamIDs::seedPostDiffusion, 0.1f },
            }
        },
        {
            "Infinite Sky",
            {
                { ParamIDs::inputMix, 0.22f },
                { ParamIDs::lowCut,   0.48f },
                { ParamIDs::highCut,  0.42f },

                { ParamIDs::tapCount,    0.22f },
                { ParamIDs::tapDecay,    0.95f },
                { ParamIDs::tapPredelay, 0.12f },
                { ParamIDs::tapLength,   0.98f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.28f },
                { ParamIDs::earlyFeedback, 0.8f },
                { ParamIDs::earlyMod,      0.3f },
                { ParamIDs::lateCount,     0.55f },
                { ParamIDs::lateFeedback,  0.92f },
                { ParamIDs::lateMod,       0.28f },

                { ParamIDs::lineCount, 1.0f },
                { ParamIDs::lineSize,  0.95f },
                { ParamIDs::lineDecay, 0.95f },
                { ParamIDs::modAmount, 0.35f },
                { ParamIDs::modRate,   0.15f },
                { ParamIDs::prePost,   1.0f },

                { ParamIDs::lowShelf,  0.48f },
                { ParamIDs::highShelf, 0.75f },
                { ParamIDs::lowpass,   0.95f },
                { ParamIDs::crossSeed, 0.35f },

                { ParamIDs::mix,      1.0f },
                { ParamIDs::earlyOut, 0.4f },
                { ParamIDs::lateOut,  0.72f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.5f },
                { ParamIDs::seedDiffusion,     0.9f },
                { ParamIDs::seedDelay,         0.25f },
                { ParamIDs::seedPostDiffusion, 0.65f },
            }
        },
    };

    return presets;
}
