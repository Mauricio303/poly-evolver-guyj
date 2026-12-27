#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <memory>

#include "PluginProcessor.h"
#include "UI/EvolverLookAndFeel.h"
#include "UI/HardwareControls.h"

namespace evolver {

//==============================================================================
// 1:1 Hardware-Authentic Dave Smith Instruments Poly Evolver Keyboard Editor
// Single unified wide faceplate — zero tabs, every hardware module live at once
//==============================================================================
class PolyEvolverAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        private juce::Timer {
public:
    explicit PolyEvolverAudioProcessorEditor(PolyEvolverAudioProcessor&);
    ~PolyEvolverAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    // Hardware multi-page LED selectors (just like real PEK red LED buttons!)
    void selectLfo(int idx);
    void selectSeqTrack(int idx);
    void selectDelayTap(int idx);
    void selectPolyModeLed(int modeIdx);

    void syncSequencerKnobsFromProcessor();
    void syncPresetUi();
    void showSavePresetDialog();
    void showLoadPresetDialog();

    PolyEvolverAudioProcessor& processor_;
    EvolverLookAndFeel lookAndFeel_;

    // --- TOP ROW: Module T1 (Mod Matrix & Voice Slop/Glide) ---
    std::unique_ptr<HardwareKnob> kMod1Amt_, kMod2Amt_, kMod3Amt_, kMod4Amt_;
    std::unique_ptr<HardwareKnob> kSlop_, kGlide_, kUnison_, kSpread_;

    // --- TOP ROW: Module T2 (LFOs 1-4 with 4 vertical LED selectors) ---
    std::array<std::unique_ptr<HardwareLedButton>, 4> lfoLedBtns_;
    int selectedLfo_ = 0;
    std::unique_ptr<HardwareKnob> kLfoFreq_, kLfoAmt_;
    juce::ComboBox cbLfoShape_, cbLfoDest_, cbLfoSync_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attLfoShape_, attLfoDest_, attLfoSync_;

    // --- TOP ROW: Module T3 (Envelope 3 DADSR) ---
    std::unique_ptr<HardwareKnob> kE3Amt_, kE3Del_, kE3Atk_, kE3Dec_, kE3Sus_, kE3Rel_;
    juce::ComboBox cbE3Dest_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attE3Dest_;

    // --- TOP ROW: Center Master / Program Display ---
    SevenSegmentDisplay sevenSeg_;
    HardwareBlueLCD blueLcd_;
    juce::ComboBox cbPreset_;
    juce::TextButton btnPrevProg_ { "<" };
    juce::TextButton btnNextProg_ { ">" };
    juce::TextButton btnSave_     { "WRITE" };
    juce::TextButton btnLoad_     { "LOAD" };
    juce::TextButton btnGuyJGen_  { "GJ GEN" };
    std::array<std::unique_ptr<HardwareLedButton>, 4> polyLedBtns_;
    // Classic 3x4 Program Quick-Bank keypad buttons (like the PEK center matrix)
    std::array<juce::TextButton, 12> keypadBtns_;

    // --- TOP ROW: Module T4 (Sequencer Clock / Mode) ---
    std::unique_ptr<HardwareKnob> kSeqBpm_, kSeqSwing_;
    juce::ComboBox cbSeqMode_, cbSeqDiv_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attSeqMode_, attSeqDiv_;
    std::unique_ptr<HardwareParamLedToggle> togSeqHost_;

    // --- TOP ROW: Module T5 (Iconic 16-Knob 4-Track Step Sequencer) ---
    std::array<std::unique_ptr<HardwareLedButton>, 4> seqTrackBtns_;
    int selectedSeqTrack_ = 0;
    std::unique_ptr<HardwareKnob> kSeqTrackAmt_;
    juce::ComboBox cbSeqTrackDest_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attSeqTrackDest_;
    std::array<std::unique_ptr<HardwareKnob>, 16> seqStepKnobs_;
    bool updatingSeqKnobs_ = false;
    int activePlayheadStep_ = 0;

    // --- BOTTOM ROW: Left Transpose/Octave under POLY Evolver Logo ---
    juce::TextButton btnOctDown_ { "-" };
    juce::TextButton btnOctUp_   { "+" };
    int keyboardOctaveShift_ = 0;

    // --- BOTTOM ROW: Module B1 (Analog Oscillators 1 & 2) ---
    std::unique_ptr<HardwareKnob> kO1Freq_, kO1Fine_, kO1PW_, kO1Lvl_;
    std::unique_ptr<HardwareKnob> kO2Freq_, kO2Fine_, kO2PW_, kO2Lvl_;
    juce::ComboBox cbO1Shape_, cbO2Shape_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attO1Shape_, attO2Shape_;
    std::unique_ptr<HardwareParamLedToggle> togO2Sync_;

    // --- BOTTOM ROW: Module B2 (Narrow Noise / FM Strip) ---
    std::unique_ptr<HardwareKnob> kNoise_, kFm43_;

    // --- BOTTOM ROW: Module B3 (Digital Oscillators 3 & 4 — Prophet VS) ---
    std::unique_ptr<HardwareKnob> kO3Freq_, kO3Fine_, kO3Wave_, kO3Lvl_, kO3Grit_;
    std::unique_ptr<HardwareKnob> kO4Freq_, kO4Fine_, kO4Wave_, kO4Lvl_, kRingMod_;
    std::unique_ptr<HardwareParamLedToggle> togStepVS_;

    // --- BOTTOM ROW: Module B4 (Curtis Stereo Lowpass Filter + Filter Env) ---
    std::unique_ptr<HardwareKnob> kCutoff_, kRes_, kFEnvAmt_, kFSplit_, kFAudMod_;
    std::unique_ptr<HardwareKnob> kFAtk_, kFDec_, kFSus_, kFRel_, kFKeyTrk_;
    std::unique_ptr<HardwareLedButton> btnFilterPoles_;

    // --- BOTTOM ROW: Module B5 (VCA & Amp Envelope) ---
    std::unique_ptr<HardwareKnob> kAAtk_, kADec_, kASus_, kARel_, kAVel_, kVcaInit_;

    // --- BOTTOM ROW: Module B6 (Narrow Highpass & Pan Strip) ---
    std::unique_ptr<HardwareKnob> kHpf_, kPan_;

    // --- BOTTOM ROW: Module B7 (Narrow Tuned Feedback / Grunge Strip) ---
    std::unique_ptr<HardwareKnob> kFbFreq_, kFbLvl_;
    std::unique_ptr<HardwareParamLedToggle> togFbGrunge_;

    // --- BOTTOM ROW: Module B8 (Narrow Distortion / Output Hack Strip) ---
    std::unique_ptr<HardwareKnob> kDist_, kHack_;

    // --- BOTTOM ROW: Module B9 (3-Tap Synced Stereo Delay + Space) ---
    std::array<std::unique_ptr<HardwareLedButton>, 3> delayTapBtns_;
    int selectedDelayTap_ = 0;
    std::unique_ptr<HardwareKnob> kDlyTime_, kDlyLvl_, kDlyPan_;
    std::unique_ptr<HardwareKnob> kDlyFb1_, kDlyFb2_, kMasterSpace_;
    juce::ComboBox cbDlySync_;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attDlySync_;

    // --- BOTTOM ROW: Module B10 (Main Volume Strip) ---
    std::unique_ptr<HardwareKnob> kMasterVol_;

    // --- BOTTOM DECK: Glowing Blue Pitch/Mod Wheels & 49-Key Keyboard ---
    GlowingBlueWheel pitchWheel_ { "PITCH", true };
    GlowingBlueWheel modWheel_   { "MOD", false };
    HardwareKeyboard keyboard_;

    // Cached layout rectangles for paint()
    juce::Rectangle<int> steelFace_;
    juce::Rectangle<int> boxT1_, boxT2_, boxT3_, boxCenter_, boxT4_, boxT5_;
    juce::Rectangle<int> boxLogo_, boxB1_, boxB2_, boxB3_, boxB4_, boxB5_, boxB6_, boxB7_, boxB8_, boxB9_, boxB10_, boxRightEnd_;
    juce::Rectangle<int> wheelBay_, keybedRect_;

    // Live LED & LCD feedback state
    juce::String lastParamLine_ { "GUY J / LOST&FOUND" };
    float midiLedDecay_ = 0.0f;
    int activeVoices_ = 0;
    std::unique_ptr<juce::FileChooser> fileChooser_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PolyEvolverAudioProcessorEditor)
};

} // namespace evolver
