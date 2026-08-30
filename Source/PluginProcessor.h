/*
    PluginProcessor.h
    ------------------
    CloudShade's engine room. The reverb itself is Ghost Note Audio's
    CloudSeedCore engine (MIT licensed, vendored under
    Source/cloudseed-core/ -- see the LICENSE.txt in that folder), driven
    through its ReverbController class. This file's job is everything
    around that: turning CloudShade's curated, blueprint-approved knob set
    into the engine's underlying parameters, plus the things the engine
    doesn't have built in at all -- Freeze, Bypass, and Reseed.

    HOW THE PARAMETER SET MAPS ONTO THE ENGINE
    -------------------------------------------
    CloudSeedCore itself exposes 45 raw parameters (see cloudseed-core/
    Parameters.h). CloudShade's approved UI blueprint deliberately shows
    fewer knobs than that -- 25 knobs, one Pre/Post switch, and the X/Y
    morph pad -- grouped the way a musician thinks about a reverb, not the
    way the engine's parameter table is laid out. Three kinds of knobs
    below:

      - MOST knobs map straight onto one native engine parameter
        (inputMixParam -> Parameter::InputMix, etc).
      - A few "combo" knobs stand in for a pair the blueprint condensed
        into one control (earlyModParam -> EarlyDiffuseModAmount only;
        EarlyDiffuseModRate and EarlyDiffuseDelay are held fixed at good
        preset-derived values below instead of getting their own knobs).
      - Several engine parameters are pure on/off "Enabled" flags with no
        equivalent in the blueprint at all (LowCutEnabled, TapEnabled,
        EqLowShelfEnabled, etc). Those are simply always left on --
        turning a knob to its "no effect" extreme does the same job a
        separate Enabled switch would have.

    MORPH PAD: not a native engine control at all. It's a RELATIVE offset
    layered on top of two pairs of existing knobs, not a replacement for
    them -- so the individual knobs still work normally when the pad sits
    at its center (0.5, 0.5), and dragging the pad sweeps around wherever
    those knobs are currently set rather than fighting them. See
    computeMorphedParams() in the .cpp for the exact math.

    FREEZE: CloudSeedCore has no freeze parameter, so this fakes the same
    "grab the tail and hold it" effect Shaverb's Freeze uses: while frozen,
    silence is fed into the engine (no new material comes in) and the
    tank's decay and diffuser feedback are pushed to their maximum via
    SetParameter, so whatever's already circulating keeps circulating
    instead of decaying. CloudSeedCore's decay parameter tops out at 60
    seconds -- a very long hold, not a literally infinite one, same
    honest caveat Shaverb's own Freeze comment makes.
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <array>

// Ghost Note Audio's CloudSeedCore reverb engine (MIT licensed, vendored
// -- see cloudseed-core/LICENSE.txt).
#include "cloudseed-core/DSP/ReverbController.h"

//==============================================================================
// Every parameter's internal ID lives here, in one place, so the processor,
// the editor, and presets all refer to the exact same spelling.
//==============================================================================
namespace ParamIDs
{
    // ---- Input ----
    static const juce::String inputMix   { "inputMix" };
    static const juce::String lowCut     { "lowCut" };
    static const juce::String highCut    { "highCut" };

    // ---- Early Reflections ----
    static const juce::String tapCount     { "tapCount" };
    static const juce::String tapDecay     { "tapDecay" };
    static const juce::String tapPredelay  { "tapPredelay" };
    static const juce::String tapLength    { "tapLength" };

    // ---- Morph Pad (custom macro, not a native engine parameter -- see
    // the big comment at the top of this file) ----
    static const juce::String morphX { "morphX" };
    static const juce::String morphY { "morphY" };

    // ---- Diffusion Network ----
    static const juce::String earlyCount     { "earlyDiffuseCount" };
    static const juce::String earlyFeedback  { "earlyDiffuseFeedback" };
    static const juce::String earlyMod       { "earlyDiffuseMod" };
    static const juce::String lateCount      { "lateDiffuseCount" };
    static const juce::String lateFeedback   { "lateDiffuseFeedback" };
    static const juce::String lateMod        { "lateDiffuseMod" };

    // ---- Reverb Tank ----
    static const juce::String lineCount   { "lineCount" };
    static const juce::String lineSize    { "lineSize" };
    static const juce::String lineDecay   { "lineDecay" };
    static const juce::String modAmount   { "lineModAmount" };
    static const juce::String modRate     { "lineModRate" };
    static const juce::String prePost     { "prePost" };   // off = Pre, on = Post

    // ---- Tone / EQ ----
    static const juce::String lowShelf    { "lowShelfGain" };
    static const juce::String highShelf   { "highShelfGain" };
    static const juce::String lowpass     { "lowpassCutoff" };
    static const juce::String crossSeed   { "crossSeed" };

    // ---- Output ----
    static const juce::String mix { "mix" };
    static const juce::String earlyOut { "earlyOut" };
    static const juce::String lateOut  { "lateOut" };

    // ---- Performance ----
    static const juce::String freeze { "freeze" };
    static const juce::String bypass { "bypass" };
    // Reseed isn't a knob with a value worth automating -- it's a one-shot
    // "roll new dice" action (see PluginProcessor::reseedTexture()). The
    // four seed values it randomises ARE stored as parameters below, so
    // whatever texture you land on is saved and recalled with the session
    // -- they're just never shown as knobs in the editor.
    static const juce::String seedTap           { "seedTap" };
    static const juce::String seedDiffusion     { "seedDiffusion" };
    static const juce::String seedDelay         { "seedDelay" };
    static const juce::String seedPostDiffusion { "seedPostDiffusion" };
}

//==============================================================================
class CloudShadeAudioProcessor  : public juce::AudioProcessor
{
public:
    CloudShadeAudioProcessor();
    ~CloudShadeAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts;

    // Rolls the four hidden seed parameters to new random values, so the
    // texture of the diffusion/tank changes without touching any of the
    // knobs you've already dialled in. Called directly from the editor's
    // Reseed button.
    void reseedTexture();

    // Applies one of the built-in factory presets (see Presets.h) --
    // updates every parameter via setValueNotifyingHost() so the editor's
    // knobs, and any host automation lane watching them, all catch up.
    void loadFactoryPreset (int index);
    int  getCurrentPresetIndex() const noexcept { return currentPresetIndex; }

    // ---- User presets --------------------------------------------
    // A simple, self-contained "type a name, pick it from a list" user
    // preset system, layered on TOP of the factory presets above rather
    // than replacing them (see PluginEditor.cpp's LOAD/SAVE buttons for
    // the UI side of this) -- every preset is one small XML file, named
    // after the preset itself, living in getUserPresetsFolder() -- the
    // standard per-user application-data location every other Shani
    // Arshad plugin's own settings/data already uses.
    static juce::File getUserPresetsFolder();

    // Sorted (case-insensitive alphabetical), read straight off disk each
    // time -- there are only ever a handful of these, so there's no need
    // to cache the list or watch the folder for changes.
    juce::StringArray getUserPresetNames() const;

    // Saves the CURRENT parameter state under this name (overwriting any
    // existing preset with the same name) and makes it the current
    // preset. Returns false if name is blank after trimming, or if the
    // preset folder couldn't be created/written to.
    bool saveCurrentStateAsUserPreset (const juce::String& name);

    // name must be exactly one of getUserPresetNames()'s own return
    // values (that's the only place a valid name can come from -- see
    // saveCurrentStateAsUserPreset()'s own filename-sanitising). Returns
    // false, leaving the current state untouched, if no such preset
    // exists or its file isn't a valid CloudShade preset.
    bool loadUserPreset (const juce::String& name);

    // Copies an externally-picked .cloudshadepreset file (see
    // PluginEditor.cpp's "Import from file..." LOAD menu item, which lets
    // the user browse anywhere on disk -- Downloads, Desktop, wherever a
    // preset someone sent them landed -- rather than only picking from
    // what's already in the standard presets folder) into that standard
    // folder, then loads it the same way loadUserPreset() does. Named
    // after sourceFile's own filename (deduped with " 2", " 3", ... if
    // that name is already taken -- never silently overwrites an
    // existing preset). Returns false, leaving the current state
    // untouched, if sourceFile doesn't exist, isn't a valid CloudShade
    // preset, or the copy fails.
    bool importUserPreset (const juce::File& sourceFile);

    // Empty when the currently active sound is a factory preset (or
    // hasn't been explicitly named at all) -- non-empty exactly when the
    // last thing loaded or saved was a user preset, and holds its name.
    // Travels inside the APVTS state itself (a plain property, not a real
    // automatable parameter), so it survives a DAW session save/reload
    // via getStateInformation()/setStateInformation() with nothing extra
    // to keep in sync. See getPresetDisplayText().
    juce::String getCurrentUserPresetName() const { return apvts.state.getProperty ("userPresetName", "").toString(); }

    // What the editor's preset LCD should show right now -- "USER - x"
    // for a loaded/saved user preset, "PRESET NN - x" for a factory one,
    // "NO PRESET" if neither applies.
    juce::String getPresetDisplayText() const;

private:
    //==============================================================================
    double currentSampleRate = 48000.0;
    int currentPresetIndex = 0;

    // What prepareToPlay() last actually configured the engine for -- so
    // a call that hands back the EXACT same sample rate and block size
    // (some hosts, including Cubase, do this as a side effect of their
    // own internal reconfiguration, unrelated to anything actually
    // changing here) can skip re-priming the engine from scratch. -1
    // guarantees the very first real prepareToPlay() call never matches.
    // See prepareToPlay()'s own comment in the .cpp.
    double lastPreparedSampleRate = -1.0;
    int lastPreparedSamplesPerBlock = -1;

    std::unique_ptr<Cloudseed::ReverbController> reverb;

    // Cached raw pointers to every parameter, fetched once in the
    // constructor -- reading these every block with apvts.getRawParameterValue()
    // each time would work too, but this is the same pattern the rest of
    // the plugin family uses, and it keeps processBlock() free of string
    // lookups.
    struct ParamPointers
    {
        std::atomic<float>* inputMix = nullptr;
        std::atomic<float>* lowCut = nullptr;
        std::atomic<float>* highCut = nullptr;

        std::atomic<float>* tapCount = nullptr;
        std::atomic<float>* tapDecay = nullptr;
        std::atomic<float>* tapPredelay = nullptr;
        std::atomic<float>* tapLength = nullptr;

        std::atomic<float>* morphX = nullptr;
        std::atomic<float>* morphY = nullptr;

        std::atomic<float>* earlyCount = nullptr;
        std::atomic<float>* earlyFeedback = nullptr;
        std::atomic<float>* earlyMod = nullptr;
        std::atomic<float>* lateCount = nullptr;
        std::atomic<float>* lateFeedback = nullptr;
        std::atomic<float>* lateMod = nullptr;

        std::atomic<float>* lineCount = nullptr;
        std::atomic<float>* lineSize = nullptr;
        std::atomic<float>* lineDecay = nullptr;
        std::atomic<float>* modAmount = nullptr;
        std::atomic<float>* modRate = nullptr;
        std::atomic<float>* prePost = nullptr;

        std::atomic<float>* lowShelf = nullptr;
        std::atomic<float>* highShelf = nullptr;
        std::atomic<float>* lowpass = nullptr;
        std::atomic<float>* crossSeed = nullptr;

        std::atomic<float>* mix = nullptr;
        std::atomic<float>* earlyOut = nullptr;
        std::atomic<float>* lateOut = nullptr;

        std::atomic<float>* freeze = nullptr;
        std::atomic<float>* bypass = nullptr;

        std::atomic<float>* seedTap = nullptr;
        std::atomic<float>* seedDiffusion = nullptr;
        std::atomic<float>* seedDelay = nullptr;
        std::atomic<float>* seedPostDiffusion = nullptr;
    } params;

    // Sets the flags that are permanently on, and the sub-parameters the
    // blueprint holds fixed at preset-derived values instead of exposing
    // as knobs (see the big comment at the top of the .cpp). None of
    // these are ever derived from a live knob, so unlike the parameters
    // below they only need to be sent once -- called from prepareToPlay().
    void pushFixedParametersToEngine();

    // Pushes the ~30 parameters that CAN change from block to block --
    // but only the ones that actually did since the last block, via
    // setEngineParameter() below. CloudSeedCore's SetParameter() is NOT
    // uniformly cheap: eight of its parameter IDs (mostly the late tank's
    // shape and decay -- see ReverbChannel::SetParameter() in
    // cloudseed-core/DSP/ReverbChannel.h) rebuild all 12 delay lines on
    // every single call, which includes a heap allocation inside
    // RandomBuffer::Generate(). The previous version of this function
    // called reverb->SetParameter() for all 45 parameters, unconditionally,
    // on every processBlock() -- and since ReverbController forwards every
    // call to both the left and right channels, that meant up to 16 of
    // those expensive, allocating rebuilds every single block, forever,
    // whether or not a knob had actually moved. That's needless CPU load,
    // and allocating on the audio thread is a real-time-safety risk in its
    // own right -- it can stall waiting on a lock another thread is
    // holding (for example the message thread doing its own allocating
    // work while a host opens/recreates the plugin editor, which is a
    // common trigger when a track is selected/deselected). Comparing
    // against the last value actually sent and skipping the call when
    // nothing changed fixes both.
    void pushLiveParametersToEngine (bool frozen);

    // Calls reverb->SetParameter (paramId, value), but only if value is
    // different from the last value sent for that same paramId. Used by
    // pushLiveParametersToEngine() -- see the comment there.
    void setEngineParameter (int paramId, double value);

    // Last value actually sent to reverb->SetParameter() for each
    // CloudSeedCore parameter ID (indexed by Parameter::<Name>, see
    // cloudseed-core/Parameters.h), so setEngineParameter() can tell
    // whether a value has changed since the last block. Every entry
    // starts as NaN, and NaN never compares equal to anything (including
    // itself) -- so the very first block after start-up or after
    // prepareToPlay() always pushes every parameter at least once, same
    // as the old unconditional behaviour, and every block after that only
    // pushes what actually moved.
    std::array<float, (size_t) Cloudseed::Parameter::COUNT> lastSentValue;

    // Smooths the morph pad's raw X/Y values so a fast drag reaches the
    // engine as a short ramp of small per-block steps instead of one big
    // instant jump -- see pushLiveParametersToEngine() in the .cpp for why
    // that matters. Advanced once per block, not once per sample (
    // CloudSeedCore's own delay-line changes aren't sample-accurate
    // either), so prepareToPlay() resets it using the block rate
    // (sampleRate / samplesPerBlock) in place of the sample rate.
    juce::SmoothedValue<float> smoothedMorphX, smoothedMorphY;

    // How far the morph pad's X and Y axes are allowed to push the knobs
    // they ride on top of, in each direction -- e.g. 0.35 means a knob
    // sitting at 0.6 can be pushed as low as 0.25 or as high as 0.95 by
    // fully dragging the pad to one edge on that axis.
    static constexpr float morphOffsetRange = 0.35f;

    // Fed to the engine in place of real input while Freeze is on -- see
    // the FREEZE section of the big comment at the top of this file.
    juce::AudioBuffer<float> silenceBuffer;

    // Captured from whatever's actually fed into the engine each block
    // (real input, or silence during Freeze -- see processBlock()) just
    // before reverb->Process() overwrites the buffer it's stored in, so
    // the Mix knob's dry/wet crossfade has an unspoiled copy of the dry
    // side to blend back in afterwards.
    juce::AudioBuffer<float> dryScratchBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CloudShadeAudioProcessor)
};
