#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace evolver {

PolyEvolverAudioProcessor::PolyEvolverAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "POLY_EVOLVER_STATE", createParameterLayout()),
      presets_(createGuyJPresetBank())
{
    for (auto& track : seqSteps_)
        for (auto& step : track)
            step.store(64, std::memory_order_relaxed);

    // Boot directly into Guy J's flagship preset (GJ 01 - Lost & Found Rolling Seq)
    loadPreset(0);
}

void PolyEvolverAudioProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/) {
    synth_.prepare(sampleRate);
}

void PolyEvolverAudioProcessor::releaseResources() {
    synth_.reset();
}

bool PolyEvolverAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

int PolyEvolverAudioProcessor::getSeqStep(int track, int step) const noexcept {
    if (track < 0 || track >= 4 || step < 0 || step >= 16) return 64;
    return seqSteps_[static_cast<size_t>(track)][static_cast<size_t>(step)].load(std::memory_order_relaxed);
}

void PolyEvolverAudioProcessor::setSeqStep(int track, int step, int value) noexcept {
    if (track < 0 || track >= 4 || step < 0 || step >= 16) return;
    seqSteps_[static_cast<size_t>(track)][static_cast<size_t>(step)].store(std::clamp(value, -2, 127), std::memory_order_relaxed);
}

void PolyEvolverAudioProcessor::pullParametersToSnapshot(EvolverParams& d) const noexcept {
    auto getF = [&](const char* id) noexcept -> float {
        if (auto* v = apvts.getRawParameterValue(id)) return v->load(std::memory_order_relaxed);
        return 0.0f;
    };
    auto getI = [&](const char* id) noexcept -> int {
        return static_cast<int>(std::lround(getF(id)));
    };
    auto getB = [&](const char* id) noexcept -> bool {
        return getF(id) >= 0.5f;
    };

    d.masterVolume   = getF(pid::masterVolume);
    d.polyMode       = static_cast<PolyMode>(getI(pid::polyMode));
    d.unisonDetune   = getF(pid::unisonDetune);
    d.voiceSpread    = getF(pid::voiceSpread);
    d.oscSlop        = getF(pid::oscSlop);
    d.glide          = getF(pid::glide);
    d.pitchBendRange = std::clamp(getI(pid::pitchBendRange), 1, 24);
    d.noiseLevel     = getF(pid::noiseLevel);

    d.osc1Freq  = getF(pid::osc1Freq);
    d.osc1Fine  = getF(pid::osc1Fine);
    d.osc1Shape = static_cast<AnalogShape>(getI(pid::osc1Shape));
    d.osc1PW    = getF(pid::osc1PW);
    d.osc1Level = getF(pid::osc1Level);

    d.osc2Freq  = getF(pid::osc2Freq);
    d.osc2Fine  = getF(pid::osc2Fine);
    d.osc2Shape = static_cast<AnalogShape>(getI(pid::osc2Shape));
    d.osc2PW    = getF(pid::osc2PW);
    d.osc2Level = getF(pid::osc2Level);
    d.osc2Sync  = getB(pid::osc2Sync);

    d.osc3Freq    = getF(pid::osc3Freq);
    d.osc3Fine    = getF(pid::osc3Fine);
    d.osc3Wave    = getF(pid::osc3Wave);
    d.osc3Level   = getF(pid::osc3Level);
    d.osc3BitGrit = getF(pid::osc3BitGrit);

    d.osc4Freq    = getF(pid::osc4Freq);
    d.osc4Fine    = getF(pid::osc4Fine);
    d.osc4Wave    = getF(pid::osc4Wave);
    d.osc4Level   = getF(pid::osc4Level);
    d.osc4BitGrit = getF(pid::osc4BitGrit);

    d.fm4to3       = getF(pid::fm4to3);
    d.fm3to4       = getF(pid::fm3to4);
    d.ringMod34    = getF(pid::ringMod34);
    d.shapeStepped = getB(pid::shapeModMode);

    d.filterCutoff   = getF(pid::filterCutoff);
    d.filterRes      = getF(pid::filterRes);
    d.filterPoles    = static_cast<FilterPoles>(getI(pid::filterPoles));
    d.filterEnvAmt   = getF(pid::filterEnvAmt);
    d.filterKeyTrack = getF(pid::filterKeyTrack);
    d.filterAudioMod = getF(pid::filterAudioMod);
    d.filterSplit    = getF(pid::filterSplit);
    d.filterVelAmt   = getF(pid::filterVelAmt);

    d.hpfCutoff = getF(pid::hpfCutoff);
    d.hpfMode   = static_cast<HpfMode>(getI(pid::hpfMode));

    d.fEnvAttack  = getF(pid::fEnvAttack);
    d.fEnvDecay   = getF(pid::fEnvDecay);
    d.fEnvSustain = getF(pid::fEnvSustain);
    d.fEnvRelease = getF(pid::fEnvRelease);

    d.aEnvAttack   = getF(pid::aEnvAttack);
    d.aEnvDecay    = getF(pid::aEnvDecay);
    d.aEnvSustain  = getF(pid::aEnvSustain);
    d.aEnvRelease  = getF(pid::aEnvRelease);
    d.aEnvVelAmt   = getF(pid::aEnvVelAmt);
    d.vcaInitLevel = getF(pid::vcaInitLevel);
    d.voicePan     = getF(pid::voicePan);

    d.env3Delay   = getF(pid::env3Delay);
    d.env3Attack  = getF(pid::env3Attack);
    d.env3Decay   = getF(pid::env3Decay);
    d.env3Sustain = getF(pid::env3Sustain);
    d.env3Release = getF(pid::env3Release);
    d.env3Amount  = getF(pid::env3Amount);
    d.env3Dest    = static_cast<ModDest>(getI(pid::env3Dest));

    auto pullLfo = [&](int idx, const char* sh, const char* fr, const char* sy,
                       const char* am, const char* ds, const char* ks) {
        auto& l = d.lfos[static_cast<size_t>(idx)];
        l.shape   = static_cast<LfoShape>(getI(sh));
        l.freqHz  = getF(fr);
        l.syncDiv = static_cast<ClockDiv>(getI(sy));
        l.amount  = getF(am);
        l.dest    = static_cast<ModDest>(getI(ds));
        l.keySync = getB(ks);
    };
    pullLfo(0, pid::lfo1Shape, pid::lfo1Freq, pid::lfo1Sync, pid::lfo1Amount, pid::lfo1Dest, pid::lfo1KeySync);
    pullLfo(1, pid::lfo2Shape, pid::lfo2Freq, pid::lfo2Sync, pid::lfo2Amount, pid::lfo2Dest, pid::lfo2KeySync);
    pullLfo(2, pid::lfo3Shape, pid::lfo3Freq, pid::lfo3Sync, pid::lfo3Amount, pid::lfo3Dest, pid::lfo3KeySync);
    pullLfo(3, pid::lfo4Shape, pid::lfo4Freq, pid::lfo4Sync, pid::lfo4Amount, pid::lfo4Dest, pid::lfo4KeySync);

    d.modSlots[0] = { static_cast<ModSource>(getI(pid::mod1Src)), getF(pid::mod1Amt), static_cast<ModDest>(getI(pid::mod1Dst)) };
    d.modSlots[1] = { static_cast<ModSource>(getI(pid::mod2Src)), getF(pid::mod2Amt), static_cast<ModDest>(getI(pid::mod2Dst)) };
    d.modSlots[2] = { static_cast<ModSource>(getI(pid::mod3Src)), getF(pid::mod3Amt), static_cast<ModDest>(getI(pid::mod3Dst)) };
    d.modSlots[3] = { static_cast<ModSource>(getI(pid::mod4Src)), getF(pid::mod4Amt), static_cast<ModDest>(getI(pid::mod4Dst)) };

    d.delays[0] = { getF(pid::delay1Time), static_cast<ClockDiv>(getI(pid::delay1Sync)), getF(pid::delay1Level), getF(pid::delay1Pan) };
    d.delays[1] = { getF(pid::delay2Time), static_cast<ClockDiv>(getI(pid::delay2Sync)), getF(pid::delay2Level), getF(pid::delay2Pan) };
    d.delays[2] = { getF(pid::delay3Time), static_cast<ClockDiv>(getI(pid::delay3Sync)), getF(pid::delay3Level), getF(pid::delay3Pan) };
    d.delayFeedback1 = getF(pid::delayFeedback1);
    d.delayFeedback2 = getF(pid::delayFeedback2);

    d.fbFreq      = getF(pid::fbFreq);
    d.fbLevel     = getF(pid::fbLevel);
    d.fbGrunge    = getB(pid::fbGrunge);
    d.distortion  = getF(pid::distortion);
    d.outputHack  = getF(pid::outputHack);
    d.masterSpace = getF(pid::masterSpace);

    d.seq.triggerMode = static_cast<SeqTriggerMode>(getI(pid::seqTrigger));
    d.seq.internalBpm = getF(pid::seqBpm);
    d.seq.hostSync    = getB(pid::seqHostSync);
    d.seq.clockDiv    = static_cast<ClockDiv>(getI(pid::seqClockDiv));
    d.seq.swing       = getF(pid::seqSwing);
    d.seq.trackDest[0]   = static_cast<ModDest>(getI(pid::seq1Dest));
    d.seq.trackAmount[0] = getF(pid::seq1Amt);
    d.seq.trackDest[1]   = static_cast<ModDest>(getI(pid::seq2Dest));
    d.seq.trackAmount[1] = getF(pid::seq2Amt);
    d.seq.trackDest[2]   = static_cast<ModDest>(getI(pid::seq3Dest));
    d.seq.trackAmount[2] = getF(pid::seq3Amt);
    d.seq.trackDest[3]   = static_cast<ModDest>(getI(pid::seq4Dest));
    d.seq.trackAmount[3] = getF(pid::seq4Amt);

    for (int t = 0; t < 4; ++t)
        for (int s = 0; s < 16; ++s)
            d.seq.steps[static_cast<size_t>(t)][static_cast<size_t>(s)] =
                seqSteps_[static_cast<size_t>(t)][static_cast<size_t>(s)].load(std::memory_order_relaxed);
}

void PolyEvolverAudioProcessor::pushParamsToAPVTS(const EvolverParams& src) {
    auto setVal = [&](const char* id, float plainVal) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1(plainVal));
    };

    setVal(pid::masterVolume, src.masterVolume);
    setVal(pid::polyMode, static_cast<float>(src.polyMode));
    setVal(pid::unisonDetune, src.unisonDetune);
    setVal(pid::voiceSpread, src.voiceSpread);
    setVal(pid::oscSlop, src.oscSlop);
    setVal(pid::glide, src.glide);
    setVal(pid::pitchBendRange, static_cast<float>(src.pitchBendRange));
    setVal(pid::noiseLevel, src.noiseLevel);

    setVal(pid::osc1Freq, src.osc1Freq);
    setVal(pid::osc1Fine, src.osc1Fine);
    setVal(pid::osc1Shape, static_cast<float>(src.osc1Shape));
    setVal(pid::osc1PW, src.osc1PW);
    setVal(pid::osc1Level, src.osc1Level);

    setVal(pid::osc2Freq, src.osc2Freq);
    setVal(pid::osc2Fine, src.osc2Fine);
    setVal(pid::osc2Shape, static_cast<float>(src.osc2Shape));
    setVal(pid::osc2PW, src.osc2PW);
    setVal(pid::osc2Level, src.osc2Level);
    setVal(pid::osc2Sync, src.osc2Sync ? 1.0f : 0.0f);

    setVal(pid::osc3Freq, src.osc3Freq);
    setVal(pid::osc3Fine, src.osc3Fine);
    setVal(pid::osc3Wave, src.osc3Wave);
    setVal(pid::osc3Level, src.osc3Level);
    setVal(pid::osc3BitGrit, src.osc3BitGrit);

    setVal(pid::osc4Freq, src.osc4Freq);
    setVal(pid::osc4Fine, src.osc4Fine);
    setVal(pid::osc4Wave, src.osc4Wave);
    setVal(pid::osc4Level, src.osc4Level);
    setVal(pid::osc4BitGrit, src.osc4BitGrit);

    setVal(pid::fm4to3, src.fm4to3);
    setVal(pid::fm3to4, src.fm3to4);
    setVal(pid::ringMod34, src.ringMod34);
    setVal(pid::shapeModMode, src.shapeStepped ? 1.0f : 0.0f);

    setVal(pid::filterCutoff, src.filterCutoff);
    setVal(pid::filterRes, src.filterRes);
    setVal(pid::filterPoles, static_cast<float>(src.filterPoles));
    setVal(pid::filterEnvAmt, src.filterEnvAmt);
    setVal(pid::filterKeyTrack, src.filterKeyTrack);
    setVal(pid::filterAudioMod, src.filterAudioMod);
    setVal(pid::filterSplit, src.filterSplit);
    setVal(pid::filterVelAmt, src.filterVelAmt);

    setVal(pid::hpfCutoff, src.hpfCutoff);
    setVal(pid::hpfMode, static_cast<float>(src.hpfMode));

    setVal(pid::fEnvAttack, src.fEnvAttack);
    setVal(pid::fEnvDecay, src.fEnvDecay);
    setVal(pid::fEnvSustain, src.fEnvSustain);
    setVal(pid::fEnvRelease, src.fEnvRelease);

    setVal(pid::aEnvAttack, src.aEnvAttack);
    setVal(pid::aEnvDecay, src.aEnvDecay);
    setVal(pid::aEnvSustain, src.aEnvSustain);
    setVal(pid::aEnvRelease, src.aEnvRelease);
    setVal(pid::aEnvVelAmt, src.aEnvVelAmt);
    setVal(pid::vcaInitLevel, src.vcaInitLevel);
    setVal(pid::voicePan, src.voicePan);

    setVal(pid::env3Delay, src.env3Delay);
    setVal(pid::env3Attack, src.env3Attack);
    setVal(pid::env3Decay, src.env3Decay);
    setVal(pid::env3Sustain, src.env3Sustain);
    setVal(pid::env3Release, src.env3Release);
    setVal(pid::env3Amount, src.env3Amount);
    setVal(pid::env3Dest, static_cast<float>(src.env3Dest));

    auto pushLfo = [&](int idx, const char* sh, const char* fr, const char* sy,
                       const char* am, const char* ds, const char* ks) {
        const auto& l = src.lfos[static_cast<size_t>(idx)];
        setVal(sh, static_cast<float>(l.shape));
        setVal(fr, l.freqHz);
        setVal(sy, static_cast<float>(l.syncDiv));
        setVal(am, l.amount);
        setVal(ds, static_cast<float>(l.dest));
        setVal(ks, l.keySync ? 1.0f : 0.0f);
    };
    pushLfo(0, pid::lfo1Shape, pid::lfo1Freq, pid::lfo1Sync, pid::lfo1Amount, pid::lfo1Dest, pid::lfo1KeySync);
    pushLfo(1, pid::lfo2Shape, pid::lfo2Freq, pid::lfo2Sync, pid::lfo2Amount, pid::lfo2Dest, pid::lfo2KeySync);
    pushLfo(2, pid::lfo3Shape, pid::lfo3Freq, pid::lfo3Sync, pid::lfo3Amount, pid::lfo3Dest, pid::lfo3KeySync);
    pushLfo(3, pid::lfo4Shape, pid::lfo4Freq, pid::lfo4Sync, pid::lfo4Amount, pid::lfo4Dest, pid::lfo4KeySync);

    setVal(pid::mod1Src, static_cast<float>(src.modSlots[0].src));
    setVal(pid::mod1Amt, src.modSlots[0].amount);
    setVal(pid::mod1Dst, static_cast<float>(src.modSlots[0].dst));
    setVal(pid::mod2Src, static_cast<float>(src.modSlots[1].src));
    setVal(pid::mod2Amt, src.modSlots[1].amount);
    setVal(pid::mod2Dst, static_cast<float>(src.modSlots[1].dst));
    setVal(pid::mod3Src, static_cast<float>(src.modSlots[2].src));
    setVal(pid::mod3Amt, src.modSlots[2].amount);
    setVal(pid::mod3Dst, static_cast<float>(src.modSlots[2].dst));
    setVal(pid::mod4Src, static_cast<float>(src.modSlots[3].src));
    setVal(pid::mod4Amt, src.modSlots[3].amount);
    setVal(pid::mod4Dst, static_cast<float>(src.modSlots[3].dst));

    setVal(pid::delay1Time, src.delays[0].timeMs);
    setVal(pid::delay1Sync, static_cast<float>(src.delays[0].syncDiv));
    setVal(pid::delay1Level, src.delays[0].level);
    setVal(pid::delay1Pan, src.delays[0].pan);

    setVal(pid::delay2Time, src.delays[1].timeMs);
    setVal(pid::delay2Sync, static_cast<float>(src.delays[1].syncDiv));
    setVal(pid::delay2Level, src.delays[1].level);
    setVal(pid::delay2Pan, src.delays[1].pan);

    setVal(pid::delay3Time, src.delays[2].timeMs);
    setVal(pid::delay3Sync, static_cast<float>(src.delays[2].syncDiv));
    setVal(pid::delay3Level, src.delays[2].level);
    setVal(pid::delay3Pan, src.delays[2].pan);

    setVal(pid::delayFeedback1, src.delayFeedback1);
    setVal(pid::delayFeedback2, src.delayFeedback2);

    setVal(pid::fbFreq, src.fbFreq);
    setVal(pid::fbLevel, src.fbLevel);
    setVal(pid::fbGrunge, src.fbGrunge ? 1.0f : 0.0f);
    setVal(pid::distortion, src.distortion);
    setVal(pid::outputHack, src.outputHack);
    setVal(pid::masterSpace, src.masterSpace);

    setVal(pid::seqTrigger, static_cast<float>(src.seq.triggerMode));
    setVal(pid::seqBpm, src.seq.internalBpm);
    setVal(pid::seqHostSync, src.seq.hostSync ? 1.0f : 0.0f);
    setVal(pid::seqClockDiv, static_cast<float>(src.seq.clockDiv));
    setVal(pid::seqSwing, src.seq.swing);

    setVal(pid::seq1Dest, static_cast<float>(src.seq.trackDest[0]));
    setVal(pid::seq1Amt, src.seq.trackAmount[0]);
    setVal(pid::seq2Dest, static_cast<float>(src.seq.trackDest[1]));
    setVal(pid::seq2Amt, src.seq.trackAmount[1]);
    setVal(pid::seq3Dest, static_cast<float>(src.seq.trackDest[2]));
    setVal(pid::seq3Amt, src.seq.trackAmount[2]);
    setVal(pid::seq4Dest, static_cast<float>(src.seq.trackDest[3]));
    setVal(pid::seq4Amt, src.seq.trackAmount[3]);

    for (int t = 0; t < 4; ++t)
        for (int s = 0; s < 16; ++s)
            seqSteps_[static_cast<size_t>(t)][static_cast<size_t>(s)].store(
                src.seq.steps[static_cast<size_t>(t)][static_cast<size_t>(s)], std::memory_order_relaxed);
}

void PolyEvolverAudioProcessor::loadPreset(int index) {
    if (presets_.empty()) return;
    index = std::clamp(index, 0, static_cast<int>(presets_.size()) - 1);
    currentPresetIndex_.store(index, std::memory_order_relaxed);
    pushParamsToAPVTS(presets_[static_cast<size_t>(index)].params);
}

void PolyEvolverAudioProcessor::setCurrentProgram(int index) {
    loadPreset(index);
}

const juce::String PolyEvolverAudioProcessor::getProgramName(int index) {
    if (index >= 0 && index < static_cast<int>(presets_.size()))
        return presets_[static_cast<size_t>(index)].name;
    return {};
}

void PolyEvolverAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    if (numSamples <= 0) return;

    // Pull host transport BPM & playing state
    if (auto* ph = getPlayHead()) {
        if (auto pos = ph->getPosition()) {
            float bpm = static_cast<float>(pos->getBpm().orFallback(122.0));
            bool playing = pos->getIsPlaying();
            synth_.setHostTransport(bpm, playing);
        }
    }

    // Merge virtual keyboard events into MIDI stream
    keyboardState.processNextMidiBuffer(midiMessages, 0, numSamples, true);

    // Sync UI wheel overrides if changed
    float uiMw = uiModWheel_.load(std::memory_order_relaxed);
    if (std::abs(uiMw - lastUiModWheel_) > 1e-4f) {
        synth_.setModWheel(uiMw);
        lastUiModWheel_ = uiMw;
    }
    float uiPb = uiPitchBend_.load(std::memory_order_relaxed);
    if (std::abs(uiPb - lastUiPitchBend_) > 1e-4f) {
        synth_.setPitchBend(uiPb);
        lastUiPitchBend_ = uiPb;
    }

    // Snapshot lock-free parameters once per block
    pullParametersToSnapshot(activeParams_);

    auto* outL = buffer.getWritePointer(0);
    auto* outR = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : outL;

    auto midiIt = midiMessages.begin();
    const auto midiEnd = midiMessages.end();

    for (int i = 0; i < numSamples; ++i) {
        // Sample-accurate MIDI dispatch
        while (midiIt != midiEnd && (*midiIt).samplePosition <= i) {
            const auto msg = (*midiIt).getMessage();
            if (msg.isNoteOn()) {
                midiActivity_.store(true, std::memory_order_relaxed);
                synth_.noteOn(msg.getNoteNumber(), msg.getFloatVelocity(), activeParams_);
            } else if (msg.isNoteOff()) {
                synth_.noteOff(msg.getNoteNumber());
            } else if (msg.isPitchWheel()) {
                float pb = (static_cast<float>(msg.getPitchWheelValue()) - 8192.0f) / 8192.0f;
                synth_.setPitchBend(pb);
            } else if (msg.isController()) {
                int cc = msg.getControllerNumber();
                int val = msg.getControllerValue();
                if (cc == 1) {
                    synth_.setModWheel(static_cast<float>(val) / 127.0f);
                } else if (cc == 64) {
                    synth_.setSustainPedal(val >= 64);
                } else if (cc == 120 || cc == 123) {
                    synth_.allNotesOff();
                }
            } else if (msg.isChannelPressure()) {
                synth_.setAftertouch(static_cast<float>(msg.getChannelPressureValue()) / 127.0f);
            } else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
                synth_.allNotesOff();
            }
            ++midiIt;
        }

        float sL = 0.0f, sR = 0.0f;
        synth_.processSample(activeParams_, sL, sR);
        outL[i] = sL;
        if (outR != outL) outR[i] = sR;
    }
}

void PolyEvolverAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    if (!xml) return;

    xml->setAttribute("currentPresetIndex", currentPresetIndex_.load(std::memory_order_relaxed));

    auto* seqXml = xml->createNewChildElement("SEQUENCER_STEPS");
    for (int t = 0; t < 4; ++t) {
        juce::String row;
        for (int s = 0; s < 16; ++s) {
            if (s > 0) row += ",";
            row += juce::String(getSeqStep(t, s));
        }
        seqXml->setAttribute("track" + juce::String(t), row);
    }

    copyXmlToBinary(*xml, destData);
}

void PolyEvolverAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (!xml || !xml->hasTagName(apvts.state.getType())) return;

    currentPresetIndex_.store(xml->getIntAttribute("currentPresetIndex", 0), std::memory_order_relaxed);

    if (auto* seqXml = xml->getChildByName("SEQUENCER_STEPS")) {
        for (int t = 0; t < 4; ++t) {
            auto tokens = juce::StringArray::fromTokens(seqXml->getStringAttribute("track" + juce::String(t)), ",", "");
            for (int s = 0; s < std::min(16, tokens.size()); ++s)
                setSeqStep(t, s, tokens[s].getIntValue());
        }
    }

    apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

bool PolyEvolverAudioProcessor::savePresetToFile(const juce::File& file) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    if (!xml) return false;
    auto* seqXml = xml->createNewChildElement("SEQUENCER_STEPS");
    for (int t = 0; t < 4; ++t) {
        juce::String row;
        for (int s = 0; s < 16; ++s) {
            if (s > 0) row += ",";
            row += juce::String(getSeqStep(t, s));
        }
        seqXml->setAttribute("track" + juce::String(t), row);
    }
    return xml->writeTo(file);
}

bool PolyEvolverAudioProcessor::loadPresetFromFile(const juce::File& file) {
    auto xml = juce::XmlDocument::parse(file);
    if (!xml || !xml->hasTagName(apvts.state.getType())) return false;
    if (auto* seqXml = xml->getChildByName("SEQUENCER_STEPS")) {
        for (int t = 0; t < 4; ++t) {
            auto tokens = juce::StringArray::fromTokens(seqXml->getStringAttribute("track" + juce::String(t)), ",", "");
            for (int s = 0; s < std::min(16, tokens.size()); ++s)
                setSeqStep(t, s, tokens[s].getIntValue());
        }
    }
    apvts.replaceState(juce::ValueTree::fromXml(*xml));
    return true;
}

juce::AudioProcessorEditor* PolyEvolverAudioProcessor::createEditor() {
    return new PolyEvolverAudioProcessorEditor(*this);
}

} // namespace evolver

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new evolver::PolyEvolverAudioProcessor();
}
