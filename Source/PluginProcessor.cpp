/*
    PluginProcessor.cpp
    --------------------
    See the big comment at the top of PluginProcessor.h for how CloudShade's
    knob set maps onto Ghost Note Audio's CloudSeedCore engine, how the
    Morph Pad's relative-offset macro works, and how Freeze fakes an
    infinite hold on an engine that has no freeze feature of its own.
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"
#include <limits>
#include <cmath>

// Parameter is a namespace of plain int constants (Cloudseed::Parameter::
// InputMix, etc. -- see cloudseed-core/Parameters.h), not a class or enum.
// Every call site below writes the qualified form Parameter::Interpolation,
// Parameter::InputMix, and so on -- so what's needed is a second, shorter
// name for Cloudseed::Parameter itself, not an import of its individual
// members. A using-declaration can't name a namespace, and a using-directive
// (using namespace X;) only unqualifies X's members -- it doesn't make X
// itself usable as a prefix. A namespace alias does exactly what's needed:
// it makes "Parameter" mean "Cloudseed::Parameter" here, so Parameter::XXX
// keeps working unchanged everywhere below.
namespace Parameter = Cloudseed::Parameter;

//==============================================================================
namespace
{
    // How far (in the 0..1 normalised range every CloudSeed knob lives in)
    // the morph pad's X and Y axes push the pair of knobs riding on top of
    // them, relative to wherever those knobs are currently set. See the
    // big comment in PluginProcessor.h.
    float applyMorphOffset (float baseValue, float morphKnob, float range)
    {
        const float offset = (morphKnob - 0.5f) * 2.0f * range;
        return juce::jlimit (0.0f, 1.0f, baseValue + offset);
    }
}

//==============================================================================
CloudShadeAudioProcessor::CloudShadeAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    // CloudSeedCore's ReverbController wants a samplerate at construction
    // time; 48000 is just a safe starting guess -- prepareToPlay() below
    // calls SetSamplerate() with the host's real rate before any audio
    // actually flows.
    reverb = std::make_unique<Cloudseed::ReverbController> (48000);

    params.inputMix = apvts.getRawParameterValue (ParamIDs::inputMix);
    params.lowCut    = apvts.getRawParameterValue (ParamIDs::lowCut);
    params.highCut   = apvts.getRawParameterValue (ParamIDs::highCut);

    params.tapCount    = apvts.getRawParameterValue (ParamIDs::tapCount);
    params.tapDecay    = apvts.getRawParameterValue (ParamIDs::tapDecay);
    params.tapPredelay = apvts.getRawParameterValue (ParamIDs::tapPredelay);
    params.tapLength   = apvts.getRawParameterValue (ParamIDs::tapLength);

    params.morphX = apvts.getRawParameterValue (ParamIDs::morphX);
    params.morphY = apvts.getRawParameterValue (ParamIDs::morphY);

    params.earlyCount    = apvts.getRawParameterValue (ParamIDs::earlyCount);
    params.earlyFeedback = apvts.getRawParameterValue (ParamIDs::earlyFeedback);
    params.earlyMod      = apvts.getRawParameterValue (ParamIDs::earlyMod);
    params.lateCount     = apvts.getRawParameterValue (ParamIDs::lateCount);
    params.lateFeedback  = apvts.getRawParameterValue (ParamIDs::lateFeedback);
    params.lateMod       = apvts.getRawParameterValue (ParamIDs::lateMod);

    params.lineCount  = apvts.getRawParameterValue (ParamIDs::lineCount);
    params.lineSize   = apvts.getRawParameterValue (ParamIDs::lineSize);
    params.lineDecay  = apvts.getRawParameterValue (ParamIDs::lineDecay);
    params.modAmount  = apvts.getRawParameterValue (ParamIDs::modAmount);
    params.modRate    = apvts.getRawParameterValue (ParamIDs::modRate);
    params.prePost    = apvts.getRawParameterValue (ParamIDs::prePost);

    params.lowShelf   = apvts.getRawParameterValue (ParamIDs::lowShelf);
    params.highShelf  = apvts.getRawParameterValue (ParamIDs::highShelf);
    params.lowpass    = apvts.getRawParameterValue (ParamIDs::lowpass);
    params.crossSeed  = apvts.getRawParameterValue (ParamIDs::crossSeed);

    params.mix = apvts.getRawParameterValue (ParamIDs::mix);
    params.earlyOut = apvts.getRawParameterValue (ParamIDs::earlyOut);
    params.lateOut  = apvts.getRawParameterValue (ParamIDs::lateOut);

    params.freeze = apvts.getRawParameterValue (ParamIDs::freeze);
    params.bypass = apvts.getRawParameterValue (ParamIDs::bypass);

    params.seedTap           = apvts.getRawParameterValue (ParamIDs::seedTap);
    params.seedDiffusion     = apvts.getRawParameterValue (ParamIDs::seedDiffusion);
    params.seedDelay         = apvts.getRawParameterValue (ParamIDs::seedDelay);
    params.seedPostDiffusion = apvts.getRawParameterValue (ParamIDs::seedPostDiffusion);
}

CloudShadeAudioProcessor::~CloudShadeAudioProcessor() = default;

//==============================================================================
void CloudShadeAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    // Silent stand-in input fed to the engine while Freeze is on -- see
    // pushLiveParametersToEngine() and processBlock() below. Cheap either
    // way (setSize() is already a no-op if the size hasn't changed), so
    // this always runs, even on the early-out below.
    silenceBuffer.setSize (1, samplesPerBlock);
    silenceBuffer.clear();

    // Sized (and, like silenceBuffer above, resized) unconditionally on
    // every prepareToPlay() call, even the redundant-same-config ones the
    // early-out below skips past -- cheap either way, and keeps it
    // correctly sized for whatever samplesPerBlock the host is using right
    // now. See processBlock() for how it's actually used.
    dryScratchBuffer.setSize (2, samplesPerBlock);

    // Some hosts call prepareToPlay() again with the EXACT same sample
    // rate and block size it already had -- Cubase does this as a side
    // effect of some of its own internal track reconfiguration (e.g.
    // moving a track in or out of ASIO-Guard when it's armed/disarmed),
    // completely unrelated to the audio format actually changing. When
    // that happens, skip re-priming the engine from scratch: none of it
    // is needed, and all of it is either wasteful or actively harmful
    // right at a moment the host may already be busy reconfiguring --
    // reverb->ClearBuffers() would cut off whatever reverb tail is
    // currently ringing out for no reason, and resetting lastSentValue
    // to NaN forces a full parameter re-push on the very next block,
    // which for the handful of CloudSeedCore parameter IDs that trigger
    // UpdateLines() (see setEngineParameter()'s own comment) means
    // re-triggering that heap-allocating delay-line rebuild for nothing.
    // A genuine sample-rate or block-size change still always goes
    // through the full re-prime below, exactly as before.
    if (sampleRate == lastPreparedSampleRate && samplesPerBlock == lastPreparedSamplesPerBlock)
        return;

    lastPreparedSampleRate = sampleRate;
    lastPreparedSamplesPerBlock = samplesPerBlock;

    reverb->SetSamplerate ((int) sampleRate);
    reverb->ClearBuffers();

    // The flags/fixed-value parameters only need to be sent once, not
    // every block -- see pushFixedParametersToEngine()'s declaration in
    // the header.
    pushFixedParametersToEngine();

    // Forget whatever was previously sent for the live parameters, so the
    // very next processBlock() does one full push to bring the freshly
    // (re)configured engine fully up to date -- see setEngineParameter().
    lastSentValue.fill (std::numeric_limits<float>::quiet_NaN());

    // Advance the morph pad's smoothing once per block rather than once
    // per sample (see the member comment in the header) -- so it needs to
    // ramp over a number of *blocks*, not a number of *samples*. Feeding
    // reset() the block rate instead of the sample rate makes its time
    // argument (in seconds) work out correctly either way.
    const double blockRate = samplesPerBlock > 0
        ? sampleRate / (double) samplesPerBlock
        : sampleRate;
    smoothedMorphX.reset (blockRate, 0.03); // 30ms ramp
    smoothedMorphY.reset (blockRate, 0.03);
    smoothedMorphX.setCurrentAndTargetValue (params.morphX->load());
    smoothedMorphY.setCurrentAndTargetValue (params.morphY->load());
}

void CloudShadeAudioProcessor::releaseResources()
{
    // Deliberately does NOT call reverb->ClearBuffers() here. That used
    // to run unconditionally on every call -- but releaseResources() is
    // "the host is pausing/stopping playback", not "the audio format is
    // changing", and some hosts (Cubase, as a side effect of moving a
    // track in or out of ASIO-Guard on arm/disarm) call this and then
    // resume moments later with the exact same sample rate and block
    // size. Hard-zeroing every delay line's circulating state right then
    // is an abrupt cut of whatever reverb tail is currently ringing out
    // -- audible as a click the instant processing resumes, regardless
    // of the Dry/Wet balance, since it's the WET signal itself getting
    // chopped. A genuine sample-rate or block-size change still clears
    // everything correctly -- that path is prepareToPlay()'s
    // reverb->ClearBuffers() call (see its own comment), which still
    // always runs when the format actually changes. There's nothing
    // here that needs freeing on every stop -- the engine's buffers are
    // fixed-size and already allocated for the plugin's whole lifetime.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool CloudShadeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // Stereo in, stereo out -- CloudShade doesn't support mono or
    // surround configurations.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() != juce::AudioChannelSet::mono())
        return false;

    return true;
}
#endif

//==============================================================================
void CloudShadeAudioProcessor::pushFixedParametersToEngine()
{
    // ---- Always-on flags the blueprint doesn't expose as switches --
    // every one of CloudSeedCore's 45 parameters has to be set to
    // something, and these are the ones with no knob of their own. ----
    reverb->SetParameter (Parameter::Interpolation, 1.0);       // best-quality interpolation, always
    reverb->SetParameter (Parameter::LowCutEnabled, 1.0);
    reverb->SetParameter (Parameter::HighCutEnabled, 1.0);
    reverb->SetParameter (Parameter::TapEnabled, 1.0);
    reverb->SetParameter (Parameter::EarlyDiffuseEnabled, 1.0);
    reverb->SetParameter (Parameter::LateDiffuseEnabled, 1.0);
    reverb->SetParameter (Parameter::EqLowShelfEnabled, 1.0);
    reverb->SetParameter (Parameter::EqHighShelfEnabled, 1.0);
    reverb->SetParameter (Parameter::EqLowpassEnabled, 1.0);

    // ---- Permanently zero the engine's OWN internal dry/wet blend --
    // CloudShade's Mix knob is now a true dry/wet crossfade done at the
    // plugin level (see the equal-power blend at the end of
    // processBlock()), not a per-block resend of the engine's own
    // internal DryOut level the way the old "Dry Out" knob worked.
    // Leaving the engine's own DryOut at anything but 0 would double up
    // the dry signal -- once from here, once again from processBlock()'s
    // own crossfade -- so it's fixed permanently off: the engine now
    // always hands back a fully wet (early + late only) signal, and
    // CloudShade's Mix knob owns 100% of the dry/wet balance itself.
    reverb->SetParameter (Parameter::DryOut, 0.0);

    // ---- Fixed sub-parameters the blueprint condenses into a single
    // "Mod" knob per row (see the Diffusion Network zone in the
    // blueprint's legend) -- the Mod Rate and Delay half of each pair
    // stay at these preset-derived values rather than getting their own
    // controls. ----
    reverb->SetParameter (Parameter::EarlyDiffuseDelay, 0.31);
    reverb->SetParameter (Parameter::EarlyDiffuseModRate, 0.25);
    reverb->SetParameter (Parameter::LateDiffuseDelay, 0.24);
    reverb->SetParameter (Parameter::LateDiffuseModRate, 0.17);

    // ---- Fixed EQ frequencies -- the blueprint's "Low Shelf"/"High
    // Shelf" knobs each control that band's gain; the frequency each
    // shelf sits at stays fixed here. ----
    reverb->SetParameter (Parameter::EqLowFreq, 0.39);
    reverb->SetParameter (Parameter::EqHighFreq, 0.51);
}

void CloudShadeAudioProcessor::setEngineParameter (int paramId, double value)
{
    auto& cached = lastSentValue[(size_t) paramId];

    // NaN never compares equal to anything, including another NaN -- so
    // this is also how the very first call for a given paramId always
    // gets through, since lastSentValue starts out entirely NaN (see
    // prepareToPlay()). No precision is lost going float -> double here:
    // every value this is called with already started life as a float
    // (either straight from a juce::AudioParameterFloat, or computed from
    // one), and float -> double widening is always exact.
    if (value != (double) cached)
    {
        reverb->SetParameter (paramId, value);
        cached = (float) value;
    }
}

void CloudShadeAudioProcessor::pushLiveParametersToEngine (bool frozen)
{
    // ---- Input ----
    setEngineParameter (Parameter::InputMix, params.inputMix->load());
    setEngineParameter (Parameter::LowCut,   params.lowCut->load());
    setEngineParameter (Parameter::HighCut,  params.highCut->load());

    // ---- Early Reflections ----
    setEngineParameter (Parameter::TapCount,    params.tapCount->load());
    setEngineParameter (Parameter::TapDecay,    params.tapDecay->load());
    setEngineParameter (Parameter::TapPredelay, params.tapPredelay->load());
    setEngineParameter (Parameter::TapLength,   params.tapLength->load());

    // ---- Diffusion Network ----
    setEngineParameter (Parameter::EarlyDiffuseCount,     params.earlyCount->load());
    setEngineParameter (Parameter::EarlyDiffuseModAmount, params.earlyMod->load());
    // Freeze pushes both diffuser feedbacks to lossless (1.0) as well as
    // the tank's decay below, so whatever's already diffusing keeps
    // circulating instead of dying away.
    setEngineParameter (Parameter::EarlyDiffuseFeedback,
                         frozen ? 1.0 : params.earlyFeedback->load());
    setEngineParameter (Parameter::LateDiffuseModAmount, params.lateMod->load());
    setEngineParameter (Parameter::LateDiffuseFeedback,
                         frozen ? 1.0 : params.lateFeedback->load());

    // ---- Reverb Tank + Morph Pad ----
    // The morph pad is a relative offset layered on top of these four
    // base knob values, not a separate parameter of its own -- see
    // applyMorphOffset() above and the big comment in PluginProcessor.h.
    // The pad's raw X/Y are smoothed first (one step per block -- see the
    // member comment in the header) so a fast drag reaches the engine as
    // a short ramp of small steps instead of one big instant jump, which
    // is what was causing the audible clicks: CloudSeedCore's delay lines
    // don't crossfade an abrupt length change, they just jump straight to
    // it (see DelayLine::SetDelay() in cloudseed-core/DSP/DelayLine.h),
    // so smaller steps mean smaller (though not perfectly zero) clicks.
    smoothedMorphX.setTargetValue (params.morphX->load());
    smoothedMorphY.setTargetValue (params.morphY->load());
    const float morphX = smoothedMorphX.getNextValue();
    const float morphY = smoothedMorphY.getNextValue();

    setEngineParameter (Parameter::LateLineCount,
                         applyMorphOffset (params.lineCount->load(), morphX, morphOffsetRange));
    setEngineParameter (Parameter::LateLineSize,
                         applyMorphOffset (params.lineSize->load(), morphX, morphOffsetRange));
    setEngineParameter (Parameter::LateDiffuseCount,
                         applyMorphOffset (params.lateCount->load(), morphY, morphOffsetRange));
    setEngineParameter (Parameter::LateLineModAmount,
                         applyMorphOffset (params.modAmount->load(), morphY, morphOffsetRange));

    setEngineParameter (Parameter::LateLineDecay, frozen ? 1.0 : params.lineDecay->load());
    setEngineParameter (Parameter::LateLineModRate, params.modRate->load());
    setEngineParameter (Parameter::LateMode, params.prePost->load());

    // ---- Tone / EQ ----
    setEngineParameter (Parameter::EqCutoff,   params.lowpass->load());
    setEngineParameter (Parameter::EqLowGain,  params.lowShelf->load());
    setEngineParameter (Parameter::EqHighGain, params.highShelf->load());
    setEngineParameter (Parameter::EqCrossSeed, params.crossSeed->load());

    // ---- Output ----
    // DryOut itself is NOT pushed here any more -- it's permanently fixed
    // at 0 in pushFixedParametersToEngine() now that Mix is a true
    // dry/wet crossfade done in processBlock(). Early/Late Out stay as
    // before: internal balance between the early-reflections and late-tank
    // wet signal, independent of the overall Mix blend.
    setEngineParameter (Parameter::EarlyOut, params.earlyOut->load());
    setEngineParameter (Parameter::LateOut,  params.lateOut->load());

    // ---- Texture seeds (rolled by the Reseed button, see reseedTexture()) ----
    setEngineParameter (Parameter::SeedTap,           params.seedTap->load());
    setEngineParameter (Parameter::SeedDiffusion,     params.seedDiffusion->load());
    setEngineParameter (Parameter::SeedDelay,         params.seedDelay->load());
    setEngineParameter (Parameter::SeedPostDiffusion, params.seedPostDiffusion->load());
}

//==============================================================================
void CloudShadeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();

    // Clear any output channels beyond what we actually feed -- standard
    // JUCE housekeeping for hosts that hand over more channels than the
    // bus layout asked for.
    for (auto ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, numSamples);

    const bool bypassed = params.bypass->load() > 0.5f;
    if (bypassed)
        return; // buffer already holds the untouched input -- true passthrough

    const bool frozen = params.freeze->load() > 0.5f;
    pushLiveParametersToEngine (frozen);

    const int numInputChannels = getTotalNumInputChannels();

    // Mono-in hosts get their one channel duplicated into both sides
    // going into the engine, same as feeding a mono source into any
    // stereo effect.
    float* inL = numInputChannels >= 1 ? buffer.getWritePointer (0) : silenceBuffer.getWritePointer (0);
    float* inR = numInputChannels >= 2 ? buffer.getWritePointer (1) : inL;

    float* outL = buffer.getWritePointer (0);
    float* outR = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : outL;

    if (frozen)
    {
        // Feed silence instead of the real input -- the engine's own
        // internal feedback state (already maxed-out above) keeps
        // whatever's already circulating going, without new material
        // being mixed in on top of it. ReverbController::Process() reads
        // all of its input before writing any output within each
        // internal chunk, so it's safe for inL/inR and outL/outR to be
        // different buffers here even though they normally alias the
        // same one.
        inL = silenceBuffer.getWritePointer (0);
        inR = silenceBuffer.getWritePointer (0);
    }

    // ---- Mix (dry/wet) ----
    // Capture whatever's actually about to go INTO the engine (the real
    // input, or silence during Freeze -- inL/inR already reflect that)
    // into a scratch buffer before calling Process(). outL/outR alias the
    // very same underlying buffer as inL/inR in the normal (non-Freeze)
    // case, so Process() would otherwise overwrite the dry content in
    // place before there's any chance to blend it back in afterwards.
    // Capturing from inL/inR rather than the raw input also means Freeze
    // silences the dry side of the Mix blend too, consistently with the
    // wet side.
    dryScratchBuffer.copyFrom (0, 0, inL, numSamples);
    dryScratchBuffer.copyFrom (1, 0, inR, numSamples);

    reverb->Process (inL, inR, outL, outR, numSamples);

    // Equal-power crossfade: dryGain and wetGain trace a quarter-circle
    // against each other rather than a straight line, so the blend's
    // perceived loudness stays roughly constant across the whole sweep
    // instead of dipping in the middle the way dryGain = 1 - mix would.
    // mix = 0 is fully dry, mix = 1 is fully wet -- 100% wet is
    // CloudShade's default (see createParameterLayout()).
    const float mix = params.mix->load();
    const float dryGain = std::cos (mix * juce::MathConstants<float>::halfPi);
    const float wetGain = std::sin (mix * juce::MathConstants<float>::halfPi);

    const float* dryL = dryScratchBuffer.getReadPointer (0);
    const float* dryR = dryScratchBuffer.getReadPointer (1);
    for (int i = 0; i < numSamples; ++i)
    {
        outL[i] = dryGain * dryL[i] + wetGain * outL[i];
        outR[i] = dryGain * dryR[i] + wetGain * outR[i];
    }
}

//==============================================================================
juce::AudioProcessorEditor* CloudShadeAudioProcessor::createEditor()
{
    return new CloudShadeAudioProcessorEditor (*this);
}

bool CloudShadeAudioProcessor::hasEditor() const { return true; }

//==============================================================================
const juce::String CloudShadeAudioProcessor::getName() const { return JucePlugin_Name; }

bool CloudShadeAudioProcessor::acceptsMidi() const { return false; }
bool CloudShadeAudioProcessor::producesMidi() const { return false; }
bool CloudShadeAudioProcessor::isMidiEffect() const { return false; }

double CloudShadeAudioProcessor::getTailLengthSeconds() const
{
    // CloudSeedCore's decay parameter tops out at 60 seconds (see the big
    // comment in PluginProcessor.h) -- report that as the worst case so
    // hosts don't cut the tail off early.
    return 60.0;
}

//==============================================================================
int CloudShadeAudioProcessor::getNumPrograms() { return (int) getFactoryPresets().size(); }
int CloudShadeAudioProcessor::getCurrentProgram() { return currentPresetIndex; }
void CloudShadeAudioProcessor::setCurrentProgram (int index) { loadFactoryPreset (index); }

const juce::String CloudShadeAudioProcessor::getProgramName (int index)
{
    const auto& presets = getFactoryPresets();
    if (juce::isPositiveAndBelow (index, presets.size()))
        return presets[(size_t) index].name;
    return {};
}

void CloudShadeAudioProcessor::changeProgramName (int, const juce::String&) {}

//==============================================================================
void CloudShadeAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("currentPresetIndex", currentPresetIndex, nullptr);
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void CloudShadeAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return;

    auto newState = juce::ValueTree::fromXml (*xml);
    currentPresetIndex = newState.getProperty ("currentPresetIndex", 0);
    apvts.replaceState (newState);

    // Belt-and-suspenders: explicitly re-push every parameter's value from
    // the restored tree via setValueNotifyingHost(). apvts.replaceState()
    // is supposed to sync every parameter on its own via its internal
    // ValueTree listener, and it does for most parameters -- but
    // pluginval's "Plugin state restoration" test caught a few (Diffusion
    // Post, Freeze, Bypass) NOT reliably sticking after a restore, each
    // staying at whatever it had just been fuzzed to instead of returning
    // to what the restored state actually says. Walking the tree directly
    // and forcing each parameter's value through the public API sidesteps
    // whatever listener/timing quirk was dropping those.
    for (int i = 0; i < newState.getNumChildren(); ++i)
    {
        auto child = newState.getChild (i);
        if (! child.hasType ("PARAM"))
            continue;

        auto paramId = child.getProperty ("id").toString();
        if (auto* param = apvts.getParameter (paramId))
            param->setValueNotifyingHost ((float) (double) child.getProperty ("value", param->getValue()));
    }
}

//==============================================================================
void CloudShadeAudioProcessor::reseedTexture()
{
    juce::Random rng (juce::Time::currentTimeMillis());

    auto roll = [&] (const juce::String& paramID)
    {
        if (auto* p = apvts.getParameter (paramID))
            p->setValueNotifyingHost (rng.nextFloat());
    };

    roll (ParamIDs::seedTap);
    roll (ParamIDs::seedDiffusion);
    roll (ParamIDs::seedDelay);
    roll (ParamIDs::seedPostDiffusion);
}

void CloudShadeAudioProcessor::loadFactoryPreset (int index)
{
    const auto& presets = getFactoryPresets();
    if (! juce::isPositiveAndBelow (index, presets.size()))
        return;

    for (auto& kv : presets[(size_t) index].values)
        if (auto* p = apvts.getParameter (kv.first))
            p->setValueNotifyingHost (kv.second);

    currentPresetIndex = index;

    // Selecting a factory preset always exits "user preset" display mode
    // -- see getPresetDisplayText() and getCurrentUserPresetName().
    apvts.state.setProperty ("userPresetName", "", nullptr);
}

//==============================================================================
// ---- User presets -- see the declarations in PluginProcessor.h for what
// each of these does and why. Ported from the same proven pattern SH
// Sixty's own user-preset system uses, just under CloudShade's own file
// extension/folder name, and layered on top of loadFactoryPreset() above
// (rather than replacing it) since CloudShade, unlike SH Sixty, still
// ships a small built-in factory library. ----
juce::File CloudShadeAudioProcessor::getUserPresetsFolder()
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
               .getChildFile ("Shani Arshad")
               .getChildFile ("CloudShade")
               .getChildFile ("Presets");
}

juce::StringArray CloudShadeAudioProcessor::getUserPresetNames() const
{
    juce::StringArray names;
    const auto folder = getUserPresetsFolder();

    if (! folder.isDirectory())
        return names; // nothing saved yet -- not an error, just an empty list

    for (const auto& entry : juce::RangedDirectoryIterator (folder, false, "*.cloudshadepreset"))
        names.add (entry.getFile().getFileNameWithoutExtension());

    names.sort (true); // case-insensitive alphabetical
    return names;
}

bool CloudShadeAudioProcessor::saveCurrentStateAsUserPreset (const juce::String& rawName)
{
    auto name = rawName.trim();
    if (name.isEmpty())
        return false;

    // Swapped out for underscores rather than rejected outright, so
    // whatever the user typed still becomes SOME preset -- this also
    // means the file on disk, this name property, and what
    // getUserPresetNames() later lists back are always exactly the same
    // string, with nothing to fall out of sync.
    static const juce::String illegalFilenameChars = "\\/:*?\"<>|";
    juce::String sanitisedName;
    for (auto character : name)
        sanitisedName << (illegalFilenameChars.containsChar (character) ? juce::juce_wchar ('_') : character);
    name = sanitisedName;

    auto folder = getUserPresetsFolder();
    if (! folder.isDirectory() && ! folder.createDirectory())
        return false;

    // Stamp the name onto a COPY of the state and write that to disk
    // first -- the live apvts.state (and so getCurrentUserPresetName(),
    // and whatever the DAW's own session save embeds) is only updated
    // once the file is actually confirmed written below. Otherwise a
    // failed write (disk full, permissions, the folder vanishing between
    // the check above and here) would leave the plugin claiming a name
    // that was never actually saved to anything.
    auto stateCopy = apvts.copyState();
    stateCopy.setProperty ("userPresetName", name, nullptr);

    auto xml = stateCopy.createXml();
    if (xml == nullptr || ! xml->writeTo (folder.getChildFile (name + ".cloudshadepreset")))
        return false;

    apvts.state.setProperty ("userPresetName", name, nullptr);
    currentPresetIndex = -1; // no longer showing any factory preset -- see getPresetDisplayText()
    return true;
}

bool CloudShadeAudioProcessor::loadUserPreset (const juce::String& name)
{
    auto file = getUserPresetsFolder().getChildFile (name + ".cloudshadepreset");
    auto xml = juce::XmlDocument::parse (file);

    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return false; // missing file, or not a valid CloudShade preset -- ignore rather than half-apply it

    apvts.replaceState (juce::ValueTree::fromXml (*xml));
    apvts.state.setProperty ("userPresetName", name, nullptr);
    currentPresetIndex = -1;
    return true;
}

bool CloudShadeAudioProcessor::importUserPreset (const juce::File& sourceFile)
{
    if (! sourceFile.existsAsFile())
        return false;

    // Validated BEFORE anything is copied into the real presets folder --
    // an unrelated or corrupt file picked by mistake should just fail
    // cleanly, rather than leaving a bad file sitting alongside real
    // presets.
    auto xml = juce::XmlDocument::parse (sourceFile);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return false;

    auto name = sourceFile.getFileNameWithoutExtension().trim();
    if (name.isEmpty())
        return false;

    // Same sanitising saveCurrentStateAsUserPreset uses, so an imported
    // file's name is always just as safe on disk as a typed one.
    static const juce::String illegalFilenameChars = "\\/:*?\"<>|";
    juce::String sanitisedName;
    for (auto character : name)
        sanitisedName << (illegalFilenameChars.containsChar (character) ? juce::juce_wchar ('_') : character);
    name = sanitisedName;

    auto folder = getUserPresetsFolder();
    if (! folder.isDirectory() && ! folder.createDirectory())
        return false;

    // Never silently overwrites an existing preset that happens to share
    // the imported file's name -- appends " 2", " 3", ... until a free
    // name is found, the same instinct most apps' own file-copy dialogs
    // have.
    auto destFile = folder.getChildFile (name + ".cloudshadepreset");
    int suffix = 2;
    while (destFile.existsAsFile())
    {
        destFile = folder.getChildFile (name + " " + juce::String (suffix) + ".cloudshadepreset");
        ++suffix;
    }

    if (! sourceFile.copyFileTo (destFile))
        return false;

    if (! loadUserPreset (destFile.getFileNameWithoutExtension()))
        return false;

    // Stamped onto the now-active state so the LCD always shows exactly
    // the name the file was actually saved under here -- not whatever
    // "userPresetName" the source file happened to carry internally
    // (which could be stale or different, e.g. if it had been renamed
    // since it was first saved elsewhere).
    apvts.state.setProperty ("userPresetName", destFile.getFileNameWithoutExtension(), nullptr);
    currentPresetIndex = -1;
    return true;
}

juce::String CloudShadeAudioProcessor::getPresetDisplayText() const
{
    const auto userName = getCurrentUserPresetName();
    if (userName.isNotEmpty())
        return "USER - " + userName.toUpperCase();

    const auto& presets = getFactoryPresets();
    if (juce::isPositiveAndBelow (currentPresetIndex, presets.size()))
        return "PRESET " + juce::String (currentPresetIndex + 1).paddedLeft ('0', 2) + " - "
               + presets[(size_t) currentPresetIndex].name.toUpperCase();

    return "NO PRESET";
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout CloudShadeAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    const juce::NormalisableRange<float> unitRange (0.0f, 1.0f);

    auto addFloat = [&] (const juce::String& id, const juce::String& name, float defaultValue)
    {
        params.push_back (std::make_unique<juce::AudioParameterFloat> (id, name, unitRange, defaultValue));
    };

    auto addBool = [&] (const juce::String& id, const juce::String& name, bool defaultValue)
    {
        params.push_back (std::make_unique<juce::AudioParameterBool> (id, name, defaultValue));
    };

    // Same as addFloat, but displays its value as a whole-number
    // percentage (0% .. 100%) wherever a host or this plugin's own UI
    // shows it, instead of a raw 0..1 knob position -- used only for Mix,
    // which is explicitly a dry/wet blend rather than an arbitrary knob.
    // Typing "60" (or "60%") back into a host's automation-lane text
    // entry works too, via the reverse function below.
    auto addPercentFloat = [&] (const juce::String& id, const juce::String& name, float defaultValue)
    {
        auto attributes = juce::AudioParameterFloatAttributes()
            .withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; })
            .withValueFromStringFunction ([] (const juce::String& text) { return text.getFloatValue() / 100.0f; });
        params.push_back (std::make_unique<juce::AudioParameterFloat> (id, name, unitRange, defaultValue, attributes));
    };

    // Defaults throughout come from Ghost Note Audio's own "Dark Plate"
    // factory program in CloudSeedCore, carried over through CloudShade's
    // curated knob set, so a freshly-loaded plugin already sounds like
    // something, not silence -- see Presets.h for the factory preset
    // library layered on top of these.

    // ---- Input ----
    addFloat (ParamIDs::inputMix, "Input Mix", 0.235f);
    addFloat (ParamIDs::lowCut,   "Low Cut",   0.64f);
    addFloat (ParamIDs::highCut,  "High Cut",  0.29f);

    // ---- Early Reflections ----
    addFloat (ParamIDs::tapCount,    "Tap Count",    0.196f);
    addFloat (ParamIDs::tapDecay,    "Tap Decay",    1.0f);
    addFloat (ParamIDs::tapPredelay, "Tap Predelay", 0.0f);
    addFloat (ParamIDs::tapLength,   "Tap Length",   0.987f);

    // ---- Morph Pad -- 0.5/0.5 is dead centre: no offset applied ----
    addFloat (ParamIDs::morphX, "Morph X (Space / Size)",     0.5f);
    addFloat (ParamIDs::morphY, "Morph Y (Texture / Diffuse)", 0.5f);

    // ---- Diffusion Network ----
    addFloat (ParamIDs::earlyCount,    "Early Diffuse Count",    0.296f);
    addFloat (ParamIDs::earlyFeedback, "Early Diffuse Feedback", 0.771f);
    addFloat (ParamIDs::earlyMod,      "Early Diffuse Mod",      0.144f);
    addFloat (ParamIDs::lateCount,     "Late Diffuse Count",     0.488f);
    addFloat (ParamIDs::lateFeedback,  "Late Diffuse Feedback",  0.851f);
    addFloat (ParamIDs::lateMod,       "Late Diffuse Mod",       0.147f);

    // ---- Reverb Tank ----
    addFloat (ParamIDs::lineCount,  "Line Count",      1.0f);
    addFloat (ParamIDs::lineSize,   "Line Size",       0.469f);
    addFloat (ParamIDs::lineDecay,  "Line Decay",      0.635f);
    addFloat (ParamIDs::modAmount,  "Tank Mod Amount", 0.272f);
    addFloat (ParamIDs::modRate,    "Tank Mod Rate",   0.229f);
    addBool  (ParamIDs::prePost,    "Diffusion Post",  true); // matches Dark Plate (LateMode = 1 = Post) -- see the comment above

    // ---- Tone / EQ ----
    addFloat (ParamIDs::lowShelf,  "Low Shelf",  0.556f);
    addFloat (ParamIDs::highShelf, "High Shelf", 0.768f);
    addFloat (ParamIDs::lowpass,   "Lowpass",    0.976f);
    addFloat (ParamIDs::crossSeed, "Cross Seed", 0.0f);

    // ---- Output ----
    // Mix defaults to 100% wet, not Dark Plate's own dry/wet balance
    // (unlike every other knob's default above) -- a freshly loaded
    // plugin should be fully wet until the user (or a factory preset --
    // see Presets.h, all of which explicitly keep Mix at 100% too)
    // dials in some dry signal deliberately.
    addPercentFloat (ParamIDs::mix, "Mix", 1.0f);
    addFloat (ParamIDs::earlyOut, "Early Out", 0.45f);
    addFloat (ParamIDs::lateOut,  "Late Out",  0.661f);

    // ---- Performance ----
    addBool (ParamIDs::freeze, "Freeze", false);
    addBool (ParamIDs::bypass, "Bypass", false);

    // ---- Hidden texture seeds -- not shown as knobs; see reseedTexture() ----
    addFloat (ParamIDs::seedTap,           "Seed: Tap",            0.334f);
    addFloat (ParamIDs::seedDiffusion,     "Seed: Diffusion",      0.185f);
    addFloat (ParamIDs::seedDelay,         "Seed: Delay",          0.218f);
    addFloat (ParamIDs::seedPostDiffusion, "Seed: Post-Diffusion", 0.365f);

    return { params.begin(), params.end() };
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new CloudShadeAudioProcessor();
}
