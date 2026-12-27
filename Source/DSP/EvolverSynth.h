#pragma once

#include <array>
#include <atomic>
#include <cmath>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"
#include "EvolverVoice.h"
#include "StepSequencer.h"
#include "StereoDelayFX.h"

namespace evolver {

//==============================================================================
// Dave Smith Instruments Poly Evolver Complete Polyphonic Synthesizer Engine
//==============================================================================
class EvolverSynth {
public:
    static constexpr int kMaxVoices = 16;
    static constexpr int kScopeSize = 256;

    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        for (int i = 0; i < kMaxVoices; ++i)
            voices_[static_cast<size_t>(i)].prepare(sampleRate_, i);
        sequencer_.prepare(sampleRate_);
        fx_.prepare(sampleRate_);
        dcStateL_ = dcStateR_ = 0.0f;
        dcPrevInL_ = dcPrevInR_ = 0.0f;
        sustainPedal_ = false;
        lastNotePlayed_ = -1.0f;
        activeVoiceCount_.store(0, std::memory_order_relaxed);
    }

    void reset() noexcept {
        for (auto& v : voices_) v.reset();
        sequencer_.reset();
        fx_.reset();
        sustainPedal_ = false;
        activeVoiceCount_.store(0, std::memory_order_relaxed);
    }

    void noteOn(int midiNote, float velocity, const EvolverParams& p) noexcept {
        if (velocity <= 0.0f) {
            noteOff(midiNote);
            return;
        }

        // Trigger sequencer key reset if in KeyReset mode and no keys were held
        bool anyHeldBefore = isAnyKeyHeld();
        if (p.seq.triggerMode == SeqTriggerMode::KeyReset && !anyHeldBefore)
            sequencer_.triggerKeyReset();

        int maxAllowed = getVoiceLimit(p.polyMode);

        if (p.polyMode == PolyMode::Unison4) {
            // Stack 4 detuned stereo-spread voices on voices 0..3
            constexpr std::array<float, 4> kDetunePattern = { -1.0f, -0.35f, 0.35f, 1.0f };
            constexpr std::array<float, 4> kPanPattern    = { -0.85f, -0.30f, 0.30f, 0.85f };
            bool legato = anyHeldBefore && (p.glide > 0.01f);
            for (int i = 0; i < 4; ++i) {
                float detune = kDetunePattern[static_cast<size_t>(i)] * p.unisonDetune * 0.45f;
                float pan = kPanPattern[static_cast<size_t>(i)] * p.voiceSpread;
                voices_[static_cast<size_t>(i)].noteOn(midiNote, velocity, detune, pan, p, legato, lastNotePlayed_);
            }
            for (int i = 4; i < kMaxVoices; ++i)
                voices_[static_cast<size_t>(i)].reset();
            lastNotePlayed_ = static_cast<float>(midiNote);
            return;
        }

        if (p.polyMode == PolyMode::MonoLegato) {
            bool legato = voices_[0].isHeld();
            voices_[0].noteOn(midiNote, velocity, 0.0f, 0.0f, p, legato, lastNotePlayed_);
            for (int i = 1; i < kMaxVoices; ++i)
                voices_[static_cast<size_t>(i)].reset();
            lastNotePlayed_ = static_cast<float>(midiNote);
            return;
        }

        // Polyphonic allocation (4 / 8 / 12 / 16 voices)
        // 1. Reuse voice already playing the same note
        int chosen = -1;
        for (int i = 0; i < maxAllowed; ++i) {
            if (voices_[static_cast<size_t>(i)].isActive() && voices_[static_cast<size_t>(i)].getMidiNote() == midiNote) {
                chosen = i;
                break;
            }
        }
        // 2. Find free voice
        if (chosen < 0) {
            for (int i = 0; i < maxAllowed; ++i) {
                if (!voices_[static_cast<size_t>(i)].isActive()) {
                    chosen = i;
                    break;
                }
            }
        }
        // 3. Steal oldest non-held voice, else oldest voice
        if (chosen < 0) {
            uint64_t bestAge = 0;
            for (int i = 0; i < maxAllowed; ++i) {
                if (!voices_[static_cast<size_t>(i)].isHeld() && voices_[static_cast<size_t>(i)].getAge() >= bestAge) {
                    bestAge = voices_[static_cast<size_t>(i)].getAge();
                    chosen = i;
                }
            }
            if (chosen < 0) {
                bestAge = 0;
                for (int i = 0; i < maxAllowed; ++i) {
                    if (voices_[static_cast<size_t>(i)].getAge() >= bestAge) {
                        bestAge = voices_[static_cast<size_t>(i)].getAge();
                        chosen = i;
                    }
                }
            }
        }
        if (chosen < 0) chosen = 0;

        // Subtle alternating stereo voice spread (classic Poly Evolver voice panning!)
        float panSign = ((chosen % 2) == 0) ? -1.0f : 1.0f;
        float spreadPan = panSign * p.voiceSpread * (0.35f + 0.15f * static_cast<float>((chosen / 2) % 3));
        voices_[static_cast<size_t>(chosen)].noteOn(midiNote, velocity, 0.0f, spreadPan, p, false, lastNotePlayed_);
        lastNotePlayed_ = static_cast<float>(midiNote);
    }

    void noteOff(int midiNote) noexcept {
        for (auto& v : voices_) {
            if (v.isActive() && v.getMidiNote() == midiNote && v.isHeld())
                v.noteOff(sustainPedal_);
        }
    }

    void allNotesOff() noexcept {
        sustainPedal_ = false;
        for (auto& v : voices_)
            v.noteOff(false);
    }

    void setModWheel(float val01) noexcept { modState_.modWheel = std::clamp(val01, 0.0f, 1.0f); }
    void setAftertouch(float val01) noexcept { modState_.aftertouch = std::clamp(val01, 0.0f, 1.0f); }
    void setPitchBend(float valBipolar) noexcept { modState_.pitchBend = std::clamp(valBipolar, -1.0f, 1.0f); }

    void setSustainPedal(bool down) noexcept {
        sustainPedal_ = down;
        if (!down) {
            for (auto& v : voices_)
                v.releaseSustain();
        }
    }

    void setHostTransport(float bpm, bool isPlaying) noexcept {
        if (bpm > 20.0f && bpm < 350.0f)
            modState_.hostBpm = bpm;
        hostPlaying_ = isPlaying;
    }

    // Process a single stereo sample
    inline void processSample(const EvolverParams& p, float& outL, float& outR) noexcept {
        bool anyHeld = isAnyKeyHeld();

        // Advance 4x16 Poly Evolver Step Sequencer
        bool stepTick = sequencer_.processSample(p.seq, modState_.hostBpm, hostPlaying_, anyHeld);
        for (int t = 0; t < 4; ++t)
            modState_.seqVal[static_cast<size_t>(t)] = sequencer_.getTrackValue(t);

        // If sequencer is running and Track 1 or Track 2 hits a non-rest step on rhythmic presets,
        // subtly re-pluck filter envelope if Track 2 targets pitch or Track 1 has high amount!
        if (stepTick && p.seq.triggerMode != SeqTriggerMode::Off && anyHeld) {
            bool hasPitchSeq = (p.seq.trackDest[1] == ModDest::OscAllPitch && std::abs(p.seq.trackAmount[1]) > 0.05f)
                            || (p.seq.trackDest[0] == ModDest::OscAllPitch && std::abs(p.seq.trackAmount[0]) > 0.05f);
            if (hasPitchSeq && !sequencer_.isTrackRest(1) && !sequencer_.isTrackRest(0)) {
                for (auto& v : voices_) {
                    if (v.isActive() && v.isHeld())
                        v.seqRePluck(p);
                }
            }
        }

        // Sum active voices
        float sumL = 0.0f;
        float sumR = 0.0f;
        int activeCount = 0;
        int limit = getVoiceLimit(p.polyMode);

        for (int i = 0; i < limit; ++i) {
            auto& v = voices_[static_cast<size_t>(i)];
            if (v.isActive()) {
                float vl = 0.0f, vr = 0.0f;
                v.processSample(p, modState_, vl, vr);
                sumL += vl;
                sumR += vr;
                ++activeCount;
            }
        }

        // Polyphony headroom gain scaling
        float polyScale = (p.polyMode == PolyMode::Unison4) ? 0.42f : 0.58f;
        sumL *= polyScale;
        sumR *= polyScale;

        // Collect global FX modulation from sequencer tracks & mod wheel/aftertouch
        float modDly1 = 0.0f, modDly2 = 0.0f, modDly3 = 0.0f;
        float modDlyLvl = 0.0f, modDlyFb = 0.0f;
        float modFbFreq = 0.0f, modFbLvl = 0.0f;
        float modDist = 0.0f, modHack = 0.0f, modHpf = 0.0f;

        auto accumFxMod = [&](ModDest d, float val) noexcept {
            switch (d) {
                case ModDest::Delay1Time:    modDly1 += val; break;
                case ModDest::Delay2Time:    modDly2 += val; break;
                case ModDest::Delay3Time:    modDly3 += val; break;
                case ModDest::DelayLevel:    modDlyLvl += val; break;
                case ModDest::DelayFeedback: modDlyFb += val; break;
                case ModDest::FeedbackFreq:  modFbFreq += val; break;
                case ModDest::FeedbackLevel: modFbLvl += val; break;
                case ModDest::Distortion:    modDist += val; break;
                case ModDest::OutputHack:    modHack += val; break;
                case ModDest::HPFCutoff:     modHpf += val; break;
                default: break;
            }
        };

        for (int t = 0; t < 4; ++t)
            accumFxMod(p.seq.trackDest[static_cast<size_t>(t)], modState_.seqVal[static_cast<size_t>(t)] * p.seq.trackAmount[static_cast<size_t>(t)]);

        for (int s = 0; s < 4; ++s) {
            const auto& slot = p.modSlots[static_cast<size_t>(s)];
            if (slot.src == ModSource::ModWheel)
                accumFxMod(slot.dst, modState_.modWheel * slot.amount);
            else if (slot.src == ModSource::Aftertouch)
                accumFxMod(slot.dst, modState_.aftertouch * slot.amount);
        }

        // Stereo Effects Section (Tuned FB -> Distortion -> Hack -> 3-Tap Stereo Delay -> Master Space)
        fx_.processSample(sumL, sumR, p, modState_.hostBpm,
                          modDly1, modDly2, modDly3, modDlyLvl, modDlyFb,
                          modFbFreq, modFbLvl, modDist, modHack, modHpf);

        // Gentle DC blocker (~8 Hz) to keep bass headroom spotless
        float dcOutL = sumL - dcPrevInL_ + 0.9985f * dcStateL_;
        dcPrevInL_ = sumL;
        dcStateL_ = dcOutL;

        float dcOutR = sumR - dcPrevInR_ + 0.9985f * dcStateR_;
        dcPrevInR_ = sumR;
        dcStateR_ = dcOutR;

        // Master Volume + Transparent Analog Safety Soft-Clipper
        float vol = p.masterVolume * 1.15f;
        outL = softLimit(dcOutL * vol);
        outR = softLimit(dcOutR * vol);

        // Sanitize NaN/Inf just in case
        if (!std::isfinite(outL)) outL = 0.0f;
        if (!std::isfinite(outR)) outR = 0.0f;

        // Update UI telemetry
        activeVoiceCount_.store(activeCount, std::memory_order_relaxed);
        int wp = scopeWritePos_.load(std::memory_order_relaxed);
        scopeL_[static_cast<size_t>(wp)] = outL;
        scopeR_[static_cast<size_t>(wp)] = outR;
        scopeWritePos_.store((wp + 1) & (kScopeSize - 1), std::memory_order_relaxed);

        // Peak meter decay
        float pk = std::max(std::abs(outL), std::abs(outR));
        float prevPk = peakMeter_.load(std::memory_order_relaxed);
        peakMeter_.store(pk > prevPk ? pk : prevPk * 0.9996f, std::memory_order_relaxed);
    }

    int getActiveVoiceCount() const noexcept { return activeVoiceCount_.load(std::memory_order_relaxed); }
    int getCurrentSeqStep() const noexcept { return sequencer_.getVisualStep(); }
    float getPeakMeter() const noexcept { return peakMeter_.load(std::memory_order_relaxed); }

    void copyScopeData(std::array<float, kScopeSize>& dstL, std::array<float, kScopeSize>& dstR) const noexcept {
        int rp = scopeWritePos_.load(std::memory_order_relaxed);
        for (int i = 0; i < kScopeSize; ++i) {
            int idx = (rp + i) & (kScopeSize - 1);
            dstL[static_cast<size_t>(i)] = scopeL_[static_cast<size_t>(idx)];
            dstR[static_cast<size_t>(i)] = scopeR_[static_cast<size_t>(idx)];
        }
    }

private:
    static inline int getVoiceLimit(PolyMode mode) noexcept {
        switch (mode) {
            case PolyMode::Poly4PEK:   return 4;
            case PolyMode::Poly8:      return 8;
            case PolyMode::Poly12:     return 12;
            case PolyMode::Poly16:     return 16;
            case PolyMode::Unison4:    return 4;
            case PolyMode::MonoLegato: return 1;
        }
        return 8;
    }

    static inline float softLimit(float x) noexcept {
        // Transparent up to +/- 0.85, smoothly saturates approaching +/- 0.98
        if (std::abs(x) <= 0.80f) return x;
        float s = (x > 0.0f) ? 1.0f : -1.0f;
        float excess = std::abs(x) - 0.80f;
        return s * (0.80f + 0.19f * std::tanh(excess / 0.19f));
    }

    inline bool isAnyKeyHeld() const noexcept {
        for (const auto& v : voices_)
            if (v.isActive() && v.isHeld())
                return true;
        return false;
    }

    double sampleRate_ = 48000.0;
    std::array<EvolverVoice, kMaxVoices> voices_ {};
    StepSequencer sequencer_;
    StereoDelayFX fx_;
    GlobalModState modState_ {};
    bool hostPlaying_ = false;
    bool sustainPedal_ = false;
    float lastNotePlayed_ = -1.0f;

    float dcStateL_ = 0.0f, dcStateR_ = 0.0f;
    float dcPrevInL_ = 0.0f, dcPrevInR_ = 0.0f;

    std::atomic<int> activeVoiceCount_ { 0 };
    std::atomic<float> peakMeter_ { 0.0f };
    std::atomic<int> scopeWritePos_ { 0 };
    std::array<float, kScopeSize> scopeL_ {};
    std::array<float, kScopeSize> scopeR_ {};
};

} // namespace evolver
