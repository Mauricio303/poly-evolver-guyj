#include "PluginEditor.h"

namespace evolver {

PolyEvolverAudioProcessorEditor::PolyEvolverAudioProcessorEditor(PolyEvolverAudioProcessor& p)
    : AudioProcessorEditor(&p),
      processor_(p),
      keyboard_(p.keyboardState)
{
    setLookAndFeel(&lookAndFeel_);

    auto onTouch = [this](const juce::String& name, const juce::String& val) {
        lastParamLine_ = name + ": " + val;
    };

    auto makeBoundKnob = [&](const char* pidStr, const char* label, ParamTouchCallback cb = nullptr) {
        auto k = std::make_unique<HardwareKnob>(label, cb ? cb : onTouch);
        k->bindToParam(processor_.apvts, pidStr);
        addAndMakeVisible(*k);
        return k;
    };

    auto setupCombo = [&](juce::ComboBox& cb, const char* pidStr,
                          std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>& att) {
        if (auto* ch = dynamic_cast<juce::AudioParameterChoice*>(processor_.apvts.getParameter(pidStr)))
            cb.addItemList(ch->choices, 1);
        addAndMakeVisible(cb);
        att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, pidStr, cb);
    };

    // ==================== TOP ROW: T1 (MOD MATRIX & SLOP) ====================
    kMod1Amt_ = makeBoundKnob(pid::mod1Amt, "MOD 1");
    kMod2Amt_ = makeBoundKnob(pid::mod2Amt, "MOD 2");
    kMod3Amt_ = makeBoundKnob(pid::mod3Amt, "MOD 3");
    kMod4Amt_ = makeBoundKnob(pid::mod4Amt, "MOD 4");
    kSlop_    = makeBoundKnob(pid::oscSlop, "SLOP");
    kGlide_   = makeBoundKnob(pid::glide, "GLIDE");
    kUnison_  = makeBoundKnob(pid::unisonDetune, "UNISON");
    kSpread_  = makeBoundKnob(pid::voiceSpread, "SPREAD");

    // ==================== TOP ROW: T2 (LFOs 1-4) =============================
    for (int i = 0; i < 4; ++i) {
        lfoLedBtns_[static_cast<size_t>(i)] = std::make_unique<HardwareLedButton>(
            "L" + juce::String(i + 1), (i == 0 ? theme::ledRedOn : theme::ledBlueOn));
        lfoLedBtns_[static_cast<size_t>(i)]->onClick = [this, i]() { selectLfo(i); };
        addAndMakeVisible(*lfoLedBtns_[static_cast<size_t>(i)]);
    }
    kLfoFreq_ = std::make_unique<HardwareKnob>("FREQ", onTouch);
    kLfoAmt_  = std::make_unique<HardwareKnob>("AMOUNT", onTouch);
    addAndMakeVisible(*kLfoFreq_);
    addAndMakeVisible(*kLfoAmt_);
    cbLfoShape_.addItemList(getLfoShapeNames(), 1);
    cbLfoDest_.addItemList(getModDestNames(), 1);
    cbLfoSync_.addItemList(getClockDivNames(), 1);
    addAndMakeVisible(cbLfoShape_);
    addAndMakeVisible(cbLfoDest_);
    addAndMakeVisible(cbLfoSync_);
    selectLfo(0);

    // ==================== TOP ROW: T3 (ENVELOPE 3) ===========================
    kE3Amt_ = makeBoundKnob(pid::env3Amount, "AMOUNT");
    kE3Del_ = makeBoundKnob(pid::env3Delay, "DELAY");
    kE3Atk_ = makeBoundKnob(pid::env3Attack, "ATTACK");
    kE3Dec_ = makeBoundKnob(pid::env3Decay, "DECAY");
    kE3Sus_ = makeBoundKnob(pid::env3Sustain, "SUSTAIN");
    kE3Rel_ = makeBoundKnob(pid::env3Release, "RELEASE");
    setupCombo(cbE3Dest_, pid::env3Dest, attE3Dest_);

    // ==================== TOP ROW: CENTER MASTER DISPLAY =====================
    addAndMakeVisible(sevenSeg_);
    addAndMakeVisible(blueLcd_);

    const auto& presets = processor_.getPresets();
    for (size_t i = 0; i < presets.size(); ++i)
        cbPreset_.addItem(presets[i].name, static_cast<int>(i) + 1);
    cbPreset_.onChange = [this]() {
        int idx = cbPreset_.getSelectedId() - 1;
        if (idx >= 0 && idx < processor_.getNumPrograms()) {
            processor_.loadPreset(idx);
            syncPresetUi();
        }
    };
    addAndMakeVisible(cbPreset_);

    btnPrevProg_.onClick = [this]() {
        int n = processor_.getNumPrograms();
        if (n <= 0) return;
        processor_.loadPreset((processor_.getCurrentProgram() - 1 + n) % n);
        syncPresetUi();
    };
    btnNextProg_.onClick = [this]() {
        int n = processor_.getNumPrograms();
        if (n <= 0) return;
        processor_.loadPreset((processor_.getCurrentProgram() + 1) % n);
        syncPresetUi();
    };
    btnSave_.onClick = [this]() { showSavePresetDialog(); };
    btnLoad_.onClick = [this]() { showLoadPresetDialog(); };
    btnGuyJGen_.onClick = [this]() {
        juce::Random rng;
        constexpr int minorScale[7] = { 64, 64, 70, 74, 78, 82, 88 };
        for (int s = 0; s < 16; ++s) {
            processor_.setSeqStep(0, s, rng.nextInt({ 36, 122 }));
            processor_.setSeqStep(1, s, minorScale[rng.nextInt(7)]);
            processor_.setSeqStep(2, s, (s == 12) ? -2 : rng.nextInt({ 42, 108 }));
            processor_.setSeqStep(3, s, (s % 2 == 0) ? rng.nextInt({ 28, 56 }) : rng.nextInt({ 72, 104 }));
        }
        syncSequencerKnobsFromProcessor();
        lastParamLine_ = "GUY J POLYRHYTHM!";
    };

    for (auto* b : { &btnPrevProg_, &btnNextProg_, &btnSave_, &btnLoad_, &btnGuyJGen_ })
        addAndMakeVisible(*b);

    const std::array<juce::String, 4> polyLabels = { "4 PEK", "8 POLY", "UNISON", "MONO" };
    const std::array<int, 4> polyMap = { 0, 1, 4, 5 };
    for (int i = 0; i < 4; ++i) {
        polyLedBtns_[static_cast<size_t>(i)] = std::make_unique<HardwareLedButton>(polyLabels[static_cast<size_t>(i)], theme::ledRedOn);
        polyLedBtns_[static_cast<size_t>(i)]->onClick = [this, m = polyMap[static_cast<size_t>(i)]]() {
            selectPolyModeLed(m);
        };
        addAndMakeVisible(*polyLedBtns_[static_cast<size_t>(i)]);
    }

    // 3x4 Quick-Program Bank Keypad (cycles Banks A:1-12, B:13-24, C:25-36, D:37-48)
    for (int i = 0; i < 12; ++i) {
        auto& kb = keypadBtns_[static_cast<size_t>(i)];
        kb.setButtonText(juce::String(i + 1));
        kb.onClick = [this, i]() {
            int n = processor_.getNumPrograms();
            if (n <= 0) return;
            int cur = processor_.getCurrentProgram();
            int curBank = cur / 12;
            int numBanks = std::max(1, (n + 11) / 12);
            int targetBank = ((cur % 12) == i) ? ((curBank + 1) % numBanks) : curBank;
            int target = std::clamp(targetBank * 12 + i, 0, n - 1);
            processor_.loadPreset(target);
            syncPresetUi();
        };
        addAndMakeVisible(kb);
    }

    // ==================== TOP ROW: T4 (SEQ CLOCK) ============================
    kSeqBpm_   = makeBoundKnob(pid::seqBpm, "TEMPO");
    kSeqSwing_ = makeBoundKnob(pid::seqSwing, "SWING");
    setupCombo(cbSeqMode_, pid::seqTrigger, attSeqMode_);
    setupCombo(cbSeqDiv_, pid::seqClockDiv, attSeqDiv_);
    togSeqHost_ = std::make_unique<HardwareParamLedToggle>(processor_.apvts, pid::seqHostSync, "HOST", theme::ledRedOn);
    addAndMakeVisible(*togSeqHost_);

    // ==================== TOP ROW: T5 (16-KNOB STEP SEQUENCER) ===============
    for (int t = 0; t < 4; ++t) {
        seqTrackBtns_[static_cast<size_t>(t)] = std::make_unique<HardwareLedButton>("S" + juce::String(t + 1), theme::ledRedOn);
        seqTrackBtns_[static_cast<size_t>(t)]->onClick = [this, t]() { selectSeqTrack(t); };
        addAndMakeVisible(*seqTrackBtns_[static_cast<size_t>(t)]);
    }
    kSeqTrackAmt_ = std::make_unique<HardwareKnob>("SEQ AMT", onTouch);
    addAndMakeVisible(*kSeqTrackAmt_);
    cbSeqTrackDest_.addItemList(getModDestNames(), 1);
    addAndMakeVisible(cbSeqTrackDest_);

    for (int s = 0; s < 16; ++s) {
        auto sk = std::make_unique<HardwareKnob>(juce::String(s + 1), [this, s](const juce::String&, const juce::String&) {
            if (updatingSeqKnobs_) return;
            int val = static_cast<int>(std::round(seqStepKnobs_[static_cast<size_t>(s)]->getSlider().getValue()));
            processor_.setSeqStep(selectedSeqTrack_, s, val);
            lastParamLine_ = "S" + juce::String(selectedSeqTrack_ + 1) + " STEP " + juce::String(s + 1) + ": " + juce::String(val);
            repaint();
        });
        sk->getSlider().setRange(0.0, 127.0, 1.0);
        sk->getSlider().setDoubleClickReturnValue(true, 64.0);
        addAndMakeVisible(*sk);
        seqStepKnobs_[static_cast<size_t>(s)] = std::move(sk);
    }
    selectSeqTrack(0);

    // ==================== BOTTOM ROW: TRANSPOSE & ANALOG OSCS ================
    btnOctDown_.onClick = [this]() {
        keyboardOctaveShift_ = std::clamp(keyboardOctaveShift_ - 1, -2, 2);
        keyboard_.setLowestVisibleKey(36 + keyboardOctaveShift_ * 12);
        lastParamLine_ = "OCTAVE: " + juce::String(keyboardOctaveShift_ >= 0 ? "+" : "") + juce::String(keyboardOctaveShift_);
    };
    btnOctUp_.onClick = [this]() {
        keyboardOctaveShift_ = std::clamp(keyboardOctaveShift_ + 1, -2, 2);
        keyboard_.setLowestVisibleKey(36 + keyboardOctaveShift_ * 12);
        lastParamLine_ = "OCTAVE: " + juce::String(keyboardOctaveShift_ >= 0 ? "+" : "") + juce::String(keyboardOctaveShift_);
    };
    addAndMakeVisible(btnOctDown_);
    addAndMakeVisible(btnOctUp_);

    kO1Freq_ = makeBoundKnob(pid::osc1Freq, "FREQ 1");
    kO1Fine_ = makeBoundKnob(pid::osc1Fine, "FINE 1");
    kO1PW_   = makeBoundKnob(pid::osc1PW,   "PW 1");
    kO1Lvl_  = makeBoundKnob(pid::osc1Level,"LVL 1");
    kO2Freq_ = makeBoundKnob(pid::osc2Freq, "FREQ 2");
    kO2Fine_ = makeBoundKnob(pid::osc2Fine, "FINE 2");
    kO2PW_   = makeBoundKnob(pid::osc2PW,   "PW 2");
    kO2Lvl_  = makeBoundKnob(pid::osc2Level,"LVL 2");
    setupCombo(cbO1Shape_, pid::osc1Shape, attO1Shape_);
    setupCombo(cbO2Shape_, pid::osc2Shape, attO2Shape_);
    togO2Sync_ = std::make_unique<HardwareParamLedToggle>(processor_.apvts, pid::osc2Sync, "SYNC", theme::ledRedOn);
    addAndMakeVisible(*togO2Sync_);

    // ==================== BOTTOM ROW: B2 (MIX / NOISE / FM) ==================
    kNoise_ = makeBoundKnob(pid::noiseLevel, "NOISE");
    kFm43_  = makeBoundKnob(pid::fm4to3,     "FM 4>3");

    // ==================== BOTTOM ROW: B3 (PROPHET VS DIGITAL OSCS 3 & 4) =====
    auto waveTouch = [this](const juce::String& lbl, const juce::String& val) {
        int idx = std::clamp(static_cast<int>(std::round(val.getFloatValue())), 0, 31);
        auto names = getWavetableNames();
        lastParamLine_ = lbl + ": " + names[idx];
    };
    kO3Freq_ = makeBoundKnob(pid::osc3Freq,    "FREQ 3");
    kO3Fine_ = makeBoundKnob(pid::osc3Fine,    "FINE 3");
    kO3Wave_ = makeBoundKnob(pid::osc3Wave,    "VS 3", waveTouch);
    kO3Lvl_  = makeBoundKnob(pid::osc3Level,   "LVL 3");
    kO3Grit_ = makeBoundKnob(pid::osc3BitGrit, "12B GRIT");

    kO4Freq_ = makeBoundKnob(pid::osc4Freq,    "FREQ 4");
    kO4Fine_ = makeBoundKnob(pid::osc4Fine,    "FINE 4");
    kO4Wave_ = makeBoundKnob(pid::osc4Wave,    "VS 4", waveTouch);
    kO4Lvl_  = makeBoundKnob(pid::osc4Level,   "LVL 4");
    kRingMod_= makeBoundKnob(pid::ringMod34,   "RING");
    togStepVS_ = std::make_unique<HardwareParamLedToggle>(processor_.apvts, pid::shapeModMode, "STEP", theme::ledRedOn);
    addAndMakeVisible(*togStepVS_);

    // ==================== BOTTOM ROW: B4 (CURTIS LOWPASS FILTER) =============
    kCutoff_ = makeBoundKnob(pid::filterCutoff,   "CUTOFF");
    kRes_    = makeBoundKnob(pid::filterRes,      "RESON");
    kFEnvAmt_= makeBoundKnob(pid::filterEnvAmt,   "ENV AMT");
    kFSplit_ = makeBoundKnob(pid::filterSplit,    "SPLIT");
    kFAudMod_= makeBoundKnob(pid::filterAudioMod, "AUD MOD");
    kFAtk_   = makeBoundKnob(pid::fEnvAttack,     "F.ATK");
    kFDec_   = makeBoundKnob(pid::fEnvDecay,      "F.DEC");
    kFSus_   = makeBoundKnob(pid::fEnvSustain,    "F.SUS");
    kFRel_   = makeBoundKnob(pid::fEnvRelease,    "F.REL");
    kFKeyTrk_= makeBoundKnob(pid::filterKeyTrack, "KEYTRK");

    btnFilterPoles_ = std::make_unique<HardwareLedButton>("4-POLE", theme::ledRedOn);
    btnFilterPoles_->onClick = [this]() {
        if (auto* param = processor_.apvts.getParameter(pid::filterPoles)) {
            bool currently4 = param->getValue() >= 0.5f;
            param->setValueNotifyingHost(currently4 ? 0.0f : 1.0f);
            btnFilterPoles_->setActive(!currently4);
            lastParamLine_ = currently4 ? "CURTIS: 2-POLE 12dB" : "CURTIS: 4-POLE 24dB";
        }
    };
    addAndMakeVisible(*btnFilterPoles_);

    // ==================== BOTTOM ROW: B5 (VCA / AMP ENV) =====================
    kAAtk_    = makeBoundKnob(pid::aEnvAttack,  "ATK");
    kADec_    = makeBoundKnob(pid::aEnvDecay,   "DEC");
    kASus_    = makeBoundKnob(pid::aEnvSustain, "SUS");
    kARel_    = makeBoundKnob(pid::aEnvRelease, "REL");
    kAVel_    = makeBoundKnob(pid::aEnvVelAmt,  "VEL");
    kVcaInit_ = makeBoundKnob(pid::vcaInitLevel,"INIT");

    // ==================== BOTTOM ROW: B6-B8 (HPF, FEEDBACK, DIST/HACK) =======
    kHpf_    = makeBoundKnob(pid::hpfCutoff,  "HPF");
    kPan_    = makeBoundKnob(pid::voicePan,   "PAN");
    kFbFreq_ = makeBoundKnob(pid::fbFreq,     "FB HZ");
    kFbLvl_  = makeBoundKnob(pid::fbLevel,    "FB LVL");
    togFbGrunge_ = std::make_unique<HardwareParamLedToggle>(processor_.apvts, pid::fbGrunge, "GRNG", theme::ledRedOn);
    addAndMakeVisible(*togFbGrunge_);
    kDist_   = makeBoundKnob(pid::distortion, "DIST");
    kHack_   = makeBoundKnob(pid::outputHack, "HACK");

    // ==================== BOTTOM ROW: B9 (3-TAP STEREO DELAY) ================
    for (int d = 0; d < 3; ++d) {
        delayTapBtns_[static_cast<size_t>(d)] = std::make_unique<HardwareLedButton>("D" + juce::String(d + 1), theme::ledRedOn);
        delayTapBtns_[static_cast<size_t>(d)]->onClick = [this, d]() { selectDelayTap(d); };
        addAndMakeVisible(*delayTapBtns_[static_cast<size_t>(d)]);
    }
    kDlyTime_ = std::make_unique<HardwareKnob>("TIME", onTouch);
    kDlyLvl_  = std::make_unique<HardwareKnob>("LVL", onTouch);
    kDlyPan_  = std::make_unique<HardwareKnob>("PAN", onTouch);
    addAndMakeVisible(*kDlyTime_);
    addAndMakeVisible(*kDlyLvl_);
    addAndMakeVisible(*kDlyPan_);
    cbDlySync_.addItemList(getClockDivNames(), 1);
    addAndMakeVisible(cbDlySync_);

    kDlyFb1_      = makeBoundKnob(pid::delayFeedback1, "FB 1");
    kDlyFb2_      = makeBoundKnob(pid::delayFeedback2, "FB 2");
    kMasterSpace_ = makeBoundKnob(pid::masterSpace,    "SPACE");
    selectDelayTap(0);

    // ==================== BOTTOM ROW: B10 (MAIN VOLUME) ======================
    kMasterVol_ = makeBoundKnob(pid::masterVolume, "VOLUME");

    // ==================== BOTTOM DECK: GLOWING BLUE WHEELS & 49-KEY BED ======
    pitchWheel_.onValueChanged = [this](float v) {
        processor_.setUiPitchBend(v);
    };
    modWheel_.onValueChanged = [this](float v) {
        processor_.setUiModWheel(v);
        lastParamLine_ = "MOD WHEEL: " + juce::String(static_cast<int>(v * 100.0f)) + "%";
    };
    addAndMakeVisible(pitchWheel_);
    addAndMakeVisible(modWheel_);
    addAndMakeVisible(keyboard_);

    syncPresetUi();

    setResizable(true, true);
    setResizeLimits(1260, 480, 1920, 760);
    setSize(1460, 560);
    startTimerHz(30);
}

PolyEvolverAudioProcessorEditor::~PolyEvolverAudioProcessorEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void PolyEvolverAudioProcessorEditor::selectLfo(int idx) {
    selectedLfo_ = std::clamp(idx, 0, 3);
    for (int i = 0; i < 4; ++i)
        lfoLedBtns_[static_cast<size_t>(i)]->setActive(i == selectedLfo_);

    const char* fIds[4]  = { pid::lfo1Freq,   pid::lfo2Freq,   pid::lfo3Freq,   pid::lfo4Freq };
    const char* aIds[4]  = { pid::lfo1Amount, pid::lfo2Amount, pid::lfo3Amount, pid::lfo4Amount };
    const char* sIds[4]  = { pid::lfo1Shape,  pid::lfo2Shape,  pid::lfo3Shape,  pid::lfo4Shape };
    const char* dIds[4]  = { pid::lfo1Dest,   pid::lfo2Dest,   pid::lfo3Dest,   pid::lfo4Dest };
    const char* syIds[4] = { pid::lfo1Sync,   pid::lfo2Sync,   pid::lfo3Sync,   pid::lfo4Sync };

    kLfoFreq_->bindToParam(processor_.apvts, fIds[selectedLfo_]);
    kLfoAmt_->bindToParam(processor_.apvts,  aIds[selectedLfo_]);
    attLfoShape_.reset(); attLfoDest_.reset(); attLfoSync_.reset();
    attLfoShape_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, sIds[selectedLfo_], cbLfoShape_);
    attLfoDest_  = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, dIds[selectedLfo_], cbLfoDest_);
    attLfoSync_  = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, syIds[selectedLfo_], cbLfoSync_);
    lastParamLine_ = "EDITING LFO " + juce::String(selectedLfo_ + 1);
}

void PolyEvolverAudioProcessorEditor::selectSeqTrack(int idx) {
    selectedSeqTrack_ = std::clamp(idx, 0, 3);
    for (int i = 0; i < 4; ++i)
        seqTrackBtns_[static_cast<size_t>(i)]->setActive(i == selectedSeqTrack_);

    const char* dstIds[4] = { pid::seq1Dest, pid::seq2Dest, pid::seq3Dest, pid::seq4Dest };
    const char* amtIds[4] = { pid::seq1Amt,  pid::seq2Amt,  pid::seq3Amt,  pid::seq4Amt };

    kSeqTrackAmt_->bindToParam(processor_.apvts, amtIds[selectedSeqTrack_]);
    attSeqTrackDest_.reset();
    attSeqTrackDest_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, dstIds[selectedSeqTrack_], cbSeqTrackDest_);
    syncSequencerKnobsFromProcessor();
    lastParamLine_ = "SEQ TRACK " + juce::String(selectedSeqTrack_ + 1);
}

void PolyEvolverAudioProcessorEditor::selectDelayTap(int idx) {
    selectedDelayTap_ = std::clamp(idx, 0, 2);
    for (int i = 0; i < 3; ++i)
        delayTapBtns_[static_cast<size_t>(i)]->setActive(i == selectedDelayTap_);

    const char* tIds[3]  = { pid::delay1Time,  pid::delay2Time,  pid::delay3Time };
    const char* lIds[3]  = { pid::delay1Level, pid::delay2Level, pid::delay3Level };
    const char* pIds[3]  = { pid::delay1Pan,   pid::delay2Pan,   pid::delay3Pan };
    const char* syIds[3] = { pid::delay1Sync,  pid::delay2Sync,  pid::delay3Sync };

    kDlyTime_->bindToParam(processor_.apvts, tIds[selectedDelayTap_]);
    kDlyLvl_->bindToParam(processor_.apvts,  lIds[selectedDelayTap_]);
    kDlyPan_->bindToParam(processor_.apvts,  pIds[selectedDelayTap_]);
    attDlySync_.reset();
    attDlySync_ = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor_.apvts, syIds[selectedDelayTap_], cbDlySync_);
    lastParamLine_ = "DELAY TAP " + juce::String(selectedDelayTap_ + 1);
}

void PolyEvolverAudioProcessorEditor::selectPolyModeLed(int modeIdx) {
    if (auto* param = processor_.apvts.getParameter(pid::polyMode))
        param->setValueNotifyingHost(param->convertTo0to1(static_cast<float>(modeIdx)));
}

void PolyEvolverAudioProcessorEditor::syncSequencerKnobsFromProcessor() {
    updatingSeqKnobs_ = true;
    for (int s = 0; s < 16; ++s) {
        int val = processor_.getSeqStep(selectedSeqTrack_, s);
        seqStepKnobs_[static_cast<size_t>(s)]->getSlider().setValue(val < 0 ? 0.0 : static_cast<double>(val), juce::dontSendNotification);
        if (val == -2) seqStepKnobs_[static_cast<size_t>(s)]->setLabel("RST");
        else if (val == -1) seqStepKnobs_[static_cast<size_t>(s)]->setLabel("---");
        else seqStepKnobs_[static_cast<size_t>(s)]->setLabel(juce::String(s + 1));
    }
    updatingSeqKnobs_ = false;
    repaint();
}

void PolyEvolverAudioProcessorEditor::syncPresetUi() {
    int idx = processor_.getCurrentProgram();
    cbPreset_.setSelectedId(idx + 1, juce::dontSendNotification);
    sevenSeg_.setValue(idx + 1);
    if (idx >= 0 && idx < static_cast<int>(processor_.getPresets().size())) {
        const auto& pr = processor_.getPresets()[static_cast<size_t>(idx)];
        lastParamLine_ = juce::String(pr.category).toUpperCase() + " // GUY J";
        blueLcd_.setLines(pr.name, lastParamLine_);
    }

    // Immediately sync hardware LEDs (4-POLE, Poly Mode, Keypad) so frame 0 is accurate
    if (auto* v = processor_.apvts.getRawParameterValue(pid::filterPoles))
        btnFilterPoles_->setActive(v->load() >= 0.5f);
    if (auto* v = processor_.apvts.getRawParameterValue(pid::polyMode)) {
        int m = static_cast<int>(std::lround(v->load()));
        polyLedBtns_[0]->setActive(m == 0);
        polyLedBtns_[1]->setActive(m == 1 || m == 2 || m == 3);
        polyLedBtns_[2]->setActive(m == 4);
        polyLedBtns_[3]->setActive(m == 5);
    }
    for (int i = 0; i < 12; ++i)
        keypadBtns_[static_cast<size_t>(i)].setToggleState((idx % 12) == i, juce::dontSendNotification);

    syncSequencerKnobsFromProcessor();
    repaint();
}

void PolyEvolverAudioProcessorEditor::showSavePresetDialog() {
    fileChooser_ = std::make_unique<juce::FileChooser>(
        "Save Poly Evolver Preset",
        juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
        "*.pepreset");
    auto chooserFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser_->launchAsync(chooserFlags, [this](const juce::FileChooser& fc) {
        auto f = fc.getResult();
        if (f != juce::File{}) {
            auto target = f.hasFileExtension("pepreset") ? f : f.withFileExtension("pepreset");
            if (processor_.savePresetToFile(target))
                lastParamLine_ = "SAVED: " + target.getFileNameWithoutExtension();
        }
    });
}

void PolyEvolverAudioProcessorEditor::showLoadPresetDialog() {
    fileChooser_ = std::make_unique<juce::FileChooser>(
        "Load Poly Evolver Preset",
        juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
        "*.pepreset");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;
    fileChooser_->launchAsync(chooserFlags, [this](const juce::FileChooser& fc) {
        auto f = fc.getResult();
        if (f.existsAsFile() && processor_.loadPresetFromFile(f)) {
            syncSequencerKnobsFromProcessor();
            lastParamLine_ = "LOADED: " + f.getFileNameWithoutExtension();
        }
    });
}

void PolyEvolverAudioProcessorEditor::timerCallback() {
    int idx = processor_.getCurrentProgram();
    sevenSeg_.setValue(idx + 1);

    juce::String pName = "Poly Evolver";
    if (idx >= 0 && idx < static_cast<int>(processor_.getPresets().size()))
        pName = processor_.getPresets()[static_cast<size_t>(idx)].name;
    blueLcd_.setLines(pName, lastParamLine_);

    // Sync filter poles & poly mode LEDs from APVTS
    if (auto* v = processor_.apvts.getRawParameterValue(pid::filterPoles))
        btnFilterPoles_->setActive(v->load() >= 0.5f);

    if (auto* v = processor_.apvts.getRawParameterValue(pid::polyMode)) {
        int m = static_cast<int>(std::lround(v->load()));
        polyLedBtns_[0]->setActive(m == 0);
        polyLedBtns_[1]->setActive(m == 1 || m == 2 || m == 3);
        polyLedBtns_[2]->setActive(m == 4);
        polyLedBtns_[3]->setActive(m == 5);
    }

    // Highlight active keypad bank LED
    for (int i = 0; i < 12; ++i)
        keypadBtns_[static_cast<size_t>(i)].setToggleState((idx % 12) == i, juce::dontSendNotification);

    activeVoices_ = processor_.getActiveVoiceCount();
    activePlayheadStep_ = processor_.getCurrentSeqStep();

    if (processor_.consumeMidiActivity())
        midiLedDecay_ = 1.0f;
    else
        midiLedDecay_ *= 0.82f;

    repaint();
}

void PolyEvolverAudioProcessorEditor::paint(juce::Graphics& g) {
    const auto bounds = getLocalBounds();
    const int woodW = 24;

    // 1. Matte black anodized hardware frame chassis
    g.fillAll(theme::bezelBlack);

    // Subtle dark metal top/bottom bevel sheen
    juce::ColourGradient frameGrad(juce::Colour(0xff232730), 0.0f, 0.0f,
                                   juce::Colour(0xff0b0d11), 0.0f, static_cast<float>(bounds.getHeight()), false);
    g.setGradientFill(frameGrad);
    g.fillRect(bounds.reduced(woodW, 0));

    // 2. Reddish-Brown American Walnut End-Cheeks (exact PEK angled wood silhouette!)
    auto drawWalnutCheek = [&](bool isLeft) {
        juce::Path p;
        float h = static_cast<float>(bounds.getHeight());
        float w = static_cast<float>(woodW);
        if (isLeft) {
            p.startNewSubPath(4.0f, 0.0f);
            p.lineTo(w, 0.0f);
            p.lineTo(w, h);
            p.lineTo(0.0f, h);
            p.closeSubPath();
        } else {
            float rx = static_cast<float>(bounds.getRight());
            p.startNewSubPath(rx - w, 0.0f);
            p.lineTo(rx - 4.0f, 0.0f);
            p.lineTo(rx, h);
            p.lineTo(rx - w, h);
            p.closeSubPath();
        }
        juce::ColourGradient woodGrad(
            theme::walnutHighlight, isLeft ? 0.0f : static_cast<float>(bounds.getRight() - woodW), 0.0f,
            theme::walnutDark, isLeft ? w : static_cast<float>(bounds.getRight()), 0.0f, false);
        woodGrad.addColour(0.45, theme::walnutMid);
        g.setGradientFill(woodGrad);
        g.fillPath(p);

        // Subtle walnut grain lines
        g.setColour(juce::Colour(0xff26110a).withAlpha(0.32f));
        float startX = isLeft ? 5.0f : static_cast<float>(bounds.getRight() - woodW + 3);
        for (int i = 0; i < 4; ++i)
            g.drawLine(startX + i * 4.5f, 2.0f, startX + i * 4.5f - (isLeft ? 2.0f : -2.0f), h - 2.0f, 0.8f);

        g.setColour(juce::Colours::black.withAlpha(0.65f));
        g.strokePath(p, juce::PathStrokeType(1.0f));
    };
    drawWalnutCheek(true);
    drawWalnutCheek(false);

    // 3. Iconic DSI Cobalt-Navy Steel Faceplate
    auto sf = steelFace_.toFloat();
    juce::ColourGradient steelGrad(theme::panelSteelTop, sf.getX(), sf.getY(),
                                   theme::panelSteelBot, sf.getX(), sf.getBottom(), false);
    g.setGradientFill(steelGrad);
    g.fillRoundedRectangle(sf, 2.5f);
    g.setColour(juce::Colour(0xff38569c).withAlpha(0.7f));
    g.drawRoundedRectangle(sf, 2.5f, 1.0f);

    // Corner mounting screws on faceplate (exact hardware detail!)
    drawPanelScrew(g, sf.getX() + 7.0f, sf.getY() + 14.0f);
    drawPanelScrew(g, sf.getX() + 7.0f, sf.getBottom() - 18.0f);
    drawPanelScrew(g, sf.getRight() - 7.0f, sf.getY() + 14.0f);
    drawPanelScrew(g, sf.getRight() - 7.0f, sf.getBottom() - 18.0f);

    // 4. TOP ROW: Deep Electric-Cobalt Hardware Boxes
    drawTopModuleBox(g, boxT1_, "MODULATORS & VOICE SLOP");
    drawTopModuleBox(g, boxT2_, "LFOs 1-4");
    drawTopModuleBox(g, boxT3_, "ENVELOPE 3 (DADSR)");
    drawTopModuleBox(g, boxT4_, "SEQ CLOCK");
    drawTopModuleBox(g, boxT5_, "16 x 4 ANALOG/DIGITAL STEP SEQUENCER");

    // Draw the iconic 16 glowing LEDs inside the Step Sequencer (cleanly centered in strip!)
    {
        bool seqRunning = false;
        if (auto* v = processor_.apvts.getRawParameterValue(pid::seqTrigger))
            seqRunning = static_cast<int>(std::lround(v->load())) != 0;

        for (int s = 0; s < 16; ++s) {
            auto kb = seqStepKnobs_[static_cast<size_t>(s)]->getBounds();
            float ledX = static_cast<float>(kb.getCentreX());
            float ledY = (s < 8) ? (static_cast<float>(kb.getBottom()) + 4.5f)
                                 : (static_cast<float>(kb.getY()) - 4.5f);
            int stepVal = processor_.getSeqStep(selectedSeqTrack_, s);
            bool isChase = seqRunning && (s == activePlayheadStep_);
            bool isRest  = (stepVal == -1);
            bool isReset = (stepVal == -2);

            if (isChase) {
                drawHardwareLed(g, ledX, ledY, 2.9f, true, theme::ledRedOn, theme::ledRedCore);
            } else if (isReset) {
                drawHardwareLed(g, ledX, ledY, 2.5f, true, theme::ledAmberOn, juce::Colours::white);
            } else if (isRest) {
                drawHardwareLed(g, ledX, ledY, 2.3f, false, theme::ledBlueOn);
            } else {
                drawHardwareLed(g, ledX, ledY, 2.4f, true, theme::ledBlueOn, theme::ledBlueCore);
            }
        }
    }

    // Center Program / Global silkscreen labels
    g.setColour(theme::silkSub);
    g.setFont(juce::FontOptions(7.5f, juce::Font::bold));
    g.drawText("PROG", sevenSeg_.getX(), sevenSeg_.getY() - 10, sevenSeg_.getWidth(), 10, juce::Justification::centred);
    g.drawText("POLY EVOLVER // GUY J BANK", blueLcd_.getX(), blueLcd_.getY() - 10, blueLcd_.getWidth(), 10, juce::Justification::centredLeft);

    // 5. BOTTOM ROW: Iconic "POLY Evolver" Logo + Bright Periwinkle Signal-Flow Modules
    drawPolyEvolverLogo(g, boxLogo_.toFloat().removeFromTop(46.0f).reduced(1.0f, 0.0f));

    // MIDI & Transpose LEDs under the POLY Evolver logo (exact match to photo's red LED cluster!)
    float midiLedX = static_cast<float>(boxLogo_.getCentreX());
    float midiLedY = static_cast<float>(boxLogo_.getY() + 64);
    drawHardwareLed(g, midiLedX, midiLedY, 4.0f, true, theme::ledRedOn, theme::ledRedCore);
    g.setColour(theme::silkSub);
    g.setFont(juce::FontOptions(7.5f, juce::Font::bold));
    g.drawText("TRANSPOSE", boxLogo_.getX(), boxLogo_.getY() + 72, boxLogo_.getWidth(), 11, juce::Justification::centred);

    // Bright Periwinkle Signal-Flow Modules
    drawBottomModuleBox(g, boxB1_, "ANALOG OSC 1 & 2");
    drawBottomModuleBox(g, boxB2_, "MIX");
    drawBottomModuleBox(g, boxB3_, "PROPHET VS OSC 3 & 4");
    drawBottomModuleBox(g, boxB4_, "CURTIS LOWPASS FILTER & ENV");
    drawBottomModuleBox(g, boxB5_, "VCA / ENV");
    drawBottomModuleBox(g, boxB6_, "HPF");
    drawBottomModuleBox(g, boxB7_, "FDBK");
    drawBottomModuleBox(g, boxB8_, "DIST");
    drawBottomModuleBox(g, boxB9_, "3-TAP STEREO DELAY");
    drawBottomModuleBox(g, boxB10_, "MAIN");

    // Crisp White Silkscreen Signal-Flow Arrows connecting Bottom Modules Left -> Right!
    const float flowY = static_cast<float>(boxB1_.getCentreY());
    auto connect = [&](const juce::Rectangle<int>& a, const juce::Rectangle<int>& b) {
        drawSignalConnector(g, static_cast<float>(a.getRight()), static_cast<float>(b.getX()), flowY);
    };
    connect(boxB1_, boxB2_);
    connect(boxB2_, boxB3_);
    connect(boxB3_, boxB4_);
    connect(boxB4_, boxB5_);
    connect(boxB5_, boxB6_);
    connect(boxB6_, boxB7_);
    connect(boxB7_, boxB8_);
    connect(boxB8_, boxB9_);
    connect(boxB9_, boxB10_);

    // Far-right Power Blue LED + 4 Voice Activity LEDs + Dave Smith white silkscreen signature!
    {
        auto r = boxRightEnd_;
        // Signature bright sapphire-blue Power LED (just like photo far-right!)
        drawHardwareLed(g, static_cast<float>(r.getX() + 10), static_cast<float>(r.getY() + 26), 4.0f, true, theme::ledBlueOn, theme::ledBlueCore);
        // 4 hardware voice LEDs
        for (int v = 0; v < 4; ++v) {
            drawHardwareLed(g, static_cast<float>(r.getX() + 25 + v * 10), static_cast<float>(r.getY() + 26),
                            2.3f, activeVoices_ > v, theme::ledRedOn, theme::ledRedCore);
        }
        g.setColour(theme::silkSub);
        g.setFont(juce::FontOptions(7.3f, juce::Font::bold));
        g.drawText("VOICES 1-4", r.getX() + 16, r.getY() + 34, r.getWidth() - 16, 10, juce::Justification::centredLeft);

        // "Dave Smith" white calligraphy signature at bottom-right (authentic PEK touch!)
        g.setColour(theme::silkWhite.withAlpha(0.95f));
        g.setFont(juce::FontOptions(11.0f, juce::Font::italic | juce::Font::bold));
        g.drawText("Dave Smith", r.withTrimmedTop(r.getHeight() - 26).reduced(2, 0), juce::Justification::centredRight, false);
    }

    // 6. Recessed Matte Black Wheel Bay & Keybed Rim
    g.setColour(juce::Colour(0xff08090c));
    g.fillRect(wheelBay_);
    g.setColour(juce::Colour(0xff2a303b));
    g.drawRect(wheelBay_, 1);

    // Subtle crimson felt strip above piano keys (authentic synth keybed detail!)
    g.setColour(juce::Colour(0xff5a121a));
    g.fillRect(keybedRect_.getX(), keybedRect_.getY() - 3, keybedRect_.getWidth(), 3);
}

void PolyEvolverAudioProcessorEditor::resized() {
    const int woodW = 24;
    auto inner = getLocalBounds().reduced(woodW + 4, 8);

    // Bottom Keyboard Deck (~37% of total height, authentic PEK proportion!)
    int deckH = std::clamp(static_cast<int>(inner.getHeight() * 0.37f), 140, 220);
    auto deck = inner.removeFromBottom(deckH);
    inner.removeFromBottom(10); // Dark metal divider overhang above keys

    // Left Wheel Bay (8.8% of width) + Full 49-Key Keyboard (91.2% of width)
    int wheelW = std::clamp(static_cast<int>(deck.getWidth() * 0.088f), 96, 138);
    wheelBay_ = deck.removeFromLeft(wheelW);
    keybedRect_ = deck;

    auto wInner = wheelBay_.reduced(12, 16);
    int singleW = (wInner.getWidth() - 10) / 2;
    pitchWheel_.setBounds(wInner.removeFromLeft(singleW));
    wInner.removeFromLeft(10);
    modWheel_.setBounds(wInner);
    keyboard_.setBounds(keybedRect_);

    // Blue Steel Faceplate fills upper ~61%
    steelFace_ = inner;
    auto face = steelFace_.reduced(12, 8);

    int topH = static_cast<int>(face.getHeight() * 0.46f);
    auto topRow = face.removeFromTop(topH);
    face.removeFromTop(8);
    auto botRow = face;

    auto layoutKnobGrid = [](juce::Rectangle<int> area, std::initializer_list<HardwareKnob*> row1,
                             std::initializer_list<HardwareKnob*> row2) {
        auto r1 = area.removeFromTop(area.getHeight() / 2);
        auto r2 = area;
        if (row1.size() > 0) {
            int w = r1.getWidth() / static_cast<int>(row1.size());
            for (auto* k : row1) k->setBounds(r1.removeFromLeft(w).reduced(1));
        }
        if (row2.size() > 0) {
            int w = r2.getWidth() / static_cast<int>(row2.size());
            for (auto* k : row2) k->setBounds(r2.removeFromLeft(w).reduced(1));
        }
    };

    // ===================== TOP ROW LAYOUT (Exact PEK proportions) =====================
    const int W = topRow.getWidth();
    boxT1_     = topRow.removeFromLeft(static_cast<int>(W * 0.130f)); topRow.removeFromLeft(6);
    boxT2_     = topRow.removeFromLeft(static_cast<int>(W * 0.135f)); topRow.removeFromLeft(6);
    boxT3_     = topRow.removeFromLeft(static_cast<int>(W * 0.140f)); topRow.removeFromLeft(8);
    boxCenter_ = topRow.removeFromLeft(static_cast<int>(W * 0.215f)); topRow.removeFromLeft(8);
    boxT4_     = topRow.removeFromLeft(static_cast<int>(W * 0.084f)); topRow.removeFromLeft(6);
    boxT5_     = topRow;

    // T1: 2x4 knobs
    layoutKnobGrid(boxT1_.reduced(4).withTrimmedTop(12),
                   { kMod1Amt_.get(), kMod2Amt_.get(), kMod3Amt_.get(), kMod4Amt_.get() },
                   { kSlop_.get(),    kGlide_.get(),   kUnison_.get(),  kSpread_.get() });

    // T2: LFO 1-4 vertical LED selector + Freq/Amt + Shape/Sync/Dest
    {
        auto b = boxT2_.reduced(4).withTrimmedTop(12);
        auto leds = b.removeFromLeft(30);
        int lh = leds.getHeight() / 4;
        for (int i = 0; i < 4; ++i)
            lfoLedBtns_[static_cast<size_t>(i)]->setBounds(leds.removeFromTop(lh).reduced(0, 1));

        auto topK = b.removeFromTop(static_cast<int>(b.getHeight() * 0.54f));
        kLfoFreq_->setBounds(topK.removeFromLeft(topK.getWidth() / 2).reduced(1));
        kLfoAmt_->setBounds(topK.reduced(1));

        auto cRow1 = b.removeFromTop(b.getHeight() / 2).reduced(1);
        cbLfoShape_.setBounds(cRow1.removeFromLeft(static_cast<int>(cRow1.getWidth() * 0.58f)).reduced(1, 0));
        cbLfoSync_.setBounds(cRow1.reduced(1, 0));
        cbLfoDest_.setBounds(b.reduced(1));
    }

    // T3: Env 3 (Dest combo on bottom + 2x3 knobs)
    {
        auto b = boxT3_.reduced(4).withTrimmedTop(12);
        auto botBar = b.removeFromBottom(17);
        cbE3Dest_.setBounds(botBar.reduced(2, 0));
        layoutKnobGrid(b,
                       { kE3Amt_.get(), kE3Del_.get(), kE3Atk_.get() },
                       { kE3Dec_.get(), kE3Sus_.get(), kE3Rel_.get() });
    }

    // Center Master / Program / Keypad
    {
        auto b = boxCenter_.reduced(2).withTrimmedTop(10);
        auto rightPad = b.removeFromRight(static_cast<int>(b.getWidth() * 0.34f));
        b.removeFromRight(6);

        auto dispRow = b.removeFromTop(38);
        sevenSeg_.setBounds(dispRow.removeFromLeft(56).reduced(0, 2));
        dispRow.removeFromLeft(5);
        blueLcd_.setBounds(dispRow.reduced(0, 1));

        b.removeFromTop(4);
        auto presetRow = b.removeFromTop(20);
        btnPrevProg_.setBounds(presetRow.removeFromLeft(22));
        presetRow.removeFromLeft(2);
        btnNextProg_.setBounds(presetRow.removeFromRight(22));
        presetRow.removeFromRight(2);
        cbPreset_.setBounds(presetRow);

        b.removeFromTop(4);
        auto actionRow = b.removeFromTop(19);
        int bw = (actionRow.getWidth() - 6) / 3;
        btnSave_.setBounds(actionRow.removeFromLeft(bw));
        actionRow.removeFromLeft(3);
        btnLoad_.setBounds(actionRow.removeFromLeft(bw));
        actionRow.removeFromLeft(3);
        btnGuyJGen_.setBounds(actionRow);

        b.removeFromTop(3);
        int pw = b.getWidth() / 4;
        for (int i = 0; i < 4; ++i)
            polyLedBtns_[static_cast<size_t>(i)]->setBounds(b.removeFromLeft(pw));

        int cellW = rightPad.getWidth() / 3;
        int cellH = rightPad.getHeight() / 4;
        for (int row = 0; row < 4; ++row) {
            auto line = rightPad.removeFromTop(cellH);
            for (int col = 0; col < 3; ++col) {
                keypadBtns_[static_cast<size_t>(row * 3 + col)].setBounds(line.removeFromLeft(cellW).reduced(2));
            }
        }
    }

    // T4: Seq Clock
    {
        auto b = boxT4_.reduced(4).withTrimmedTop(12);
        auto topK = b.removeFromTop(static_cast<int>(b.getHeight() * 0.52f));
        kSeqBpm_->setBounds(topK.removeFromLeft(topK.getWidth() / 2).reduced(1));
        kSeqSwing_->setBounds(topK.reduced(1));
        cbSeqMode_.setBounds(b.removeFromTop(17).reduced(1));
        auto botLine = b.reduced(1);
        cbSeqDiv_.setBounds(botLine.removeFromLeft(static_cast<int>(botLine.getWidth() * 0.52f)));
        togSeqHost_->setBounds(botLine.reduced(1, 0));
    }

    // T5: 16-Knob Step Sequencer (clean LED strip & sleek Track Dest dropdown!)
    {
        auto b = boxT5_.reduced(4).withTrimmedTop(12);
        auto leftCtrl = b.removeFromLeft(98);
        auto trackLeds = leftCtrl.removeFromLeft(28);
        int tlh = trackLeds.getHeight() / 4;
        for (int t = 0; t < 4; ++t)
            seqTrackBtns_[static_cast<size_t>(t)]->setBounds(trackLeds.removeFromTop(tlh).reduced(0, 1));

        cbSeqTrackDest_.setBounds(leftCtrl.removeFromBottom(18).reduced(1, 0));
        leftCtrl.removeFromBottom(4);
        kSeqTrackAmt_->setBounds(leftCtrl.reduced(4, 2));

        b.removeFromLeft(4);
        int rowH = (b.getHeight() - 16) / 2;
        auto row1 = b.removeFromTop(rowH);
        b.removeFromTop(16); // Generous glowing LED strip between row 1-8 and row 9-16!
        auto row2 = b;

        int kw = row1.getWidth() / 8;
        for (int s = 0; s < 8; ++s) {
            seqStepKnobs_[static_cast<size_t>(s)]->setBounds(row1.removeFromLeft(kw).reduced(1, 0));
            seqStepKnobs_[static_cast<size_t>(s + 8)]->setBounds(row2.removeFromLeft(kw).reduced(1, 0));
        }
    }

    // ===================== BOTTOM ROW LAYOUT (Bright Periwinkle Signal Flow!) =====================
    const int BW = botRow.getWidth();
    const int gap = 6;
    boxLogo_     = botRow.removeFromLeft(static_cast<int>(BW * 0.072f)); botRow.removeFromLeft(5);
    boxB1_       = botRow.removeFromLeft(static_cast<int>(BW * 0.148f)); botRow.removeFromLeft(gap);
    boxB2_       = botRow.removeFromLeft(static_cast<int>(BW * 0.034f)); botRow.removeFromLeft(gap);
    boxB3_       = botRow.removeFromLeft(static_cast<int>(BW * 0.158f)); botRow.removeFromLeft(gap);
    boxB4_       = botRow.removeFromLeft(static_cast<int>(BW * 0.156f)); botRow.removeFromLeft(gap);
    boxB5_       = botRow.removeFromLeft(static_cast<int>(BW * 0.092f)); botRow.removeFromLeft(gap);
    boxB6_       = botRow.removeFromLeft(static_cast<int>(BW * 0.034f)); botRow.removeFromLeft(gap);
    boxB7_       = botRow.removeFromLeft(static_cast<int>(BW * 0.041f)); botRow.removeFromLeft(gap);
    boxB8_       = botRow.removeFromLeft(static_cast<int>(BW * 0.034f)); botRow.removeFromLeft(gap);
    boxB9_       = botRow.removeFromLeft(static_cast<int>(BW * 0.106f)); botRow.removeFromLeft(gap);
    boxB10_      = botRow.removeFromLeft(static_cast<int>(BW * 0.035f)); botRow.removeFromLeft(4);
    boxRightEnd_ = botRow; // Now ~72px wide for Power LED, 4 Voice LEDs & full "Dave Smith" signature!

    // Far-left octave buttons below logo
    {
        auto octRow = boxLogo_.withTrimmedTop(86).removeFromTop(21).reduced(6, 0);
        btnOctDown_.setBounds(octRow.removeFromLeft(octRow.getWidth() / 2 - 2));
        octRow.removeFromLeft(4);
        btnOctUp_.setBounds(octRow);
    }

    // B1: Analog Osc 1 & 2 (wider 58px shape selectors so Sawtooth/Pulse read cleanly!)
    {
        auto b = boxB1_.reduced(4).withTrimmedTop(12);
        auto leftCol = b.removeFromLeft(58);
        cbO1Shape_.setBounds(leftCol.removeFromTop(18).reduced(0, 1));
        leftCol.removeFromTop(14);
        cbO2Shape_.setBounds(leftCol.removeFromTop(18).reduced(0, 1));
        leftCol.removeFromTop(10);
        togO2Sync_->setBounds(leftCol.removeFromTop(16));
        layoutKnobGrid(b,
                       { kO1Freq_.get(), kO1Fine_.get(), kO1PW_.get(), kO1Lvl_.get() },
                       { kO2Freq_.get(), kO2Fine_.get(), kO2PW_.get(), kO2Lvl_.get() });
    }

    // B2: Narrow Noise / FM Strip
    {
        auto b = boxB2_.reduced(2).withTrimmedTop(13);
        kNoise_->setBounds(b.removeFromTop(b.getHeight() / 2).reduced(1));
        kFm43_->setBounds(b.reduced(1));
    }

    // B3: Digital Prophet VS Osc 3 & 4
    {
        auto b = boxB3_.reduced(4).withTrimmedTop(12);
        auto leftCol = b.removeFromLeft(34);
        togStepVS_->setBounds(leftCol.withSizeKeepingCentre(34, 16));
        layoutKnobGrid(b,
                       { kO3Freq_.get(), kO3Fine_.get(), kO3Wave_.get(), kO3Lvl_.get(), kO3Grit_.get() },
                       { kO4Freq_.get(), kO4Fine_.get(), kO4Wave_.get(), kO4Lvl_.get(), kRingMod_.get() });
    }

    // B4: Curtis Stereo Lowpass Filter + Env
    {
        auto b = boxB4_.reduced(4).withTrimmedTop(12);
        btnFilterPoles_->setBounds(boxB4_.getRight() - 56, boxB4_.getY() + 1, 52, 13);
        layoutKnobGrid(b,
                       { kCutoff_.get(), kRes_.get(),  kFEnvAmt_.get(), kFSplit_.get(), kFAudMod_.get() },
                       { kFAtk_.get(),   kFDec_.get(), kFSus_.get(),    kFRel_.get(),   kFKeyTrk_.get() });
    }

    // B5: VCA / Amp Env
    layoutKnobGrid(boxB5_.reduced(4).withTrimmedTop(12),
                   { kAAtk_.get(), kADec_.get(), kASus_.get() },
                   { kARel_.get(), kAVel_.get(), kVcaInit_.get() });

    // B6: HPF / Pan Strip
    {
        auto b = boxB6_.reduced(2).withTrimmedTop(13);
        kHpf_->setBounds(b.removeFromTop(b.getHeight() / 2).reduced(1));
        kPan_->setBounds(b.reduced(1));
    }

    // B7: Feedback / Grunge Strip
    {
        auto b = boxB7_.reduced(2).withTrimmedTop(13);
        togFbGrunge_->setBounds(b.removeFromBottom(15));
        kFbFreq_->setBounds(b.removeFromTop(b.getHeight() / 2).reduced(1));
        kFbLvl_->setBounds(b.reduced(1));
    }

    // B8: Dist / Hack Strip
    {
        auto b = boxB8_.reduced(2).withTrimmedTop(13);
        kDist_->setBounds(b.removeFromTop(b.getHeight() / 2).reduced(1));
        kHack_->setBounds(b.reduced(1));
    }

    // B9: 3-Tap Stereo Delay + Space (clean Delay Sync dropdown in top-right header!)
    {
        auto b = boxB9_.reduced(4).withTrimmedTop(12);
        cbDlySync_.setBounds(boxB9_.getRight() - 52, boxB9_.getY() + 1, 49, 14);
        auto leftCol = b.removeFromLeft(28);
        int dh = leftCol.getHeight() / 3;
        for (int d = 0; d < 3; ++d)
            delayTapBtns_[static_cast<size_t>(d)]->setBounds(leftCol.removeFromTop(dh));
        layoutKnobGrid(b,
                       { kDlyTime_.get(), kDlyLvl_.get(), kDlyPan_.get() },
                       { kDlyFb1_.get(),  kDlyFb2_.get(), kMasterSpace_.get() });
    }

    // B10: Main Volume Strip
    {
        auto b = boxB10_.reduced(2).withTrimmedTop(13);
        kMasterVol_->setBounds(b.withSizeKeepingCentre(b.getWidth(), std::min(58, b.getHeight())));
    }
}

} // namespace evolver
