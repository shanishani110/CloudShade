/*
    Presets.h
    ---------
    A small, hand-picked starter library -- not the full save-your-own-preset
    browser the LCD's prev/next arrows are laid out to eventually drive
    (see the "Preset Display" row in the UI blueprint: "Save/browse
    behavior to confirm once a preset format exists"). For now this is
    just two built-in starting points, cycled with the LCD's arrows, so
    the plugin is useful the moment it loads rather than opening on a
    blank slate. A proper save/load-your-own-preset system (matching
    Shaverb's file-based one) is the natural next step once these two
    have been listened to and tuned.

    "Deep Tide" is CloudShade's default -- the same values Ghost Note
    Audio's own "Dark Plate" factory program in CloudSeedCore ships with,
    carried over through CloudShade's curated knob set (see the big
    comment at the top of PluginProcessor.h for how that mapping works).
    It's a well-tested, good-sounding starting point rather than a guess.

    "Faint Signal" is a sparser, more spacious second option -- more
    early-reflection presence, a bigger/slower tank, less dense
    diffusion. Not from any external source -- a first pass at a
    contrasting ambient texture, worth tuning further by ear.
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
            "Deep Tide",
            {
                { ParamIDs::inputMix,    0.235f },
                { ParamIDs::lowCut,      0.64f  },
                { ParamIDs::highCut,     0.29f  },

                { ParamIDs::tapCount,    0.196f },
                { ParamIDs::tapDecay,    1.0f   },
                { ParamIDs::tapPredelay, 0.0f   },
                { ParamIDs::tapLength,   0.987f },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.296f },
                { ParamIDs::earlyFeedback, 0.771f },
                { ParamIDs::earlyMod,      0.144f },
                { ParamIDs::lateCount,     0.488f },
                { ParamIDs::lateFeedback,  0.851f },
                { ParamIDs::lateMod,       0.147f },

                { ParamIDs::lineCount,  1.0f   },
                { ParamIDs::lineSize,   0.469f },
                { ParamIDs::lineDecay,  0.635f },
                { ParamIDs::modAmount,  0.272f },
                { ParamIDs::modRate,    0.229f },
                { ParamIDs::prePost,    1.0f   },

                { ParamIDs::lowShelf,   0.556f },
                { ParamIDs::highShelf,  0.768f },
                { ParamIDs::lowpass,    0.976f },
                { ParamIDs::crossSeed,  0.0f   },

                { ParamIDs::dryOut,   0.871f },
                { ParamIDs::earlyOut, 0.45f  },
                { ParamIDs::lateOut,  0.661f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.334f },
                { ParamIDs::seedDiffusion,     0.185f },
                { ParamIDs::seedDelay,         0.218f },
                { ParamIDs::seedPostDiffusion, 0.365f },
            }
        },
        {
            "Faint Signal",
            {
                { ParamIDs::inputMix,    0.3f  },
                { ParamIDs::lowCut,      0.5f  },
                { ParamIDs::highCut,     0.6f  },

                { ParamIDs::tapCount,    0.4f  },
                { ParamIDs::tapDecay,    0.7f  },
                { ParamIDs::tapPredelay, 0.15f },
                { ParamIDs::tapLength,   0.8f  },

                { ParamIDs::morphX, 0.5f },
                { ParamIDs::morphY, 0.5f },

                { ParamIDs::earlyCount,    0.5f  },
                { ParamIDs::earlyFeedback, 0.6f  },
                { ParamIDs::earlyMod,      0.3f  },
                { ParamIDs::lateCount,     0.35f },
                { ParamIDs::lateFeedback,  0.65f },
                { ParamIDs::lateMod,       0.25f },

                { ParamIDs::lineCount,  0.7f  },
                { ParamIDs::lineSize,   0.75f },
                { ParamIDs::lineDecay,  0.85f },
                { ParamIDs::modAmount,  0.4f  },
                { ParamIDs::modRate,    0.35f },
                { ParamIDs::prePost,    0.0f  },

                { ParamIDs::lowShelf,   0.45f },
                { ParamIDs::highShelf,  0.6f  },
                { ParamIDs::lowpass,    0.85f },
                { ParamIDs::crossSeed,  0.4f  },

                { ParamIDs::dryOut,   0.75f },
                { ParamIDs::earlyOut, 0.6f  },
                { ParamIDs::lateOut,  0.55f },

                { ParamIDs::freeze, 0.0f },
                { ParamIDs::bypass, 0.0f },

                { ParamIDs::seedTap,           0.6f  },
                { ParamIDs::seedDiffusion,     0.42f },
                { ParamIDs::seedDelay,         0.71f },
                { ParamIDs::seedPostDiffusion, 0.15f },
            }
        },
    };

    return presets;
}
