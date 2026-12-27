#pragma once

#include <array>
#include <atomic>
#include <cmath>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"
#include "LFO.h"

namespace evolver {

//==============================================================================
// Authentic Dave Smith Instruments Poly Evolver 4-Track x 16-Step Sequencer
//
// Each track has 16 steps:
//   0..127 = parameter value (64 = center / 0 semitones)
//   -1     = Rest (holds previous non-pitch value, or mutes gate on pitch track)
//   -2     = Reset (loops track back to step 0 immediately -> enables polymeters!)
//
// Polymetric lengths per track (e.g. Track 1 = 16 steps, Track 2 = 12 steps,
// Track 3 = 7 steps) are a core secret behind Guy J's hypnotic evolving grooves!
//==============================================================================
class StepSequencer {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        reset();
    }

    void reset() noexcept {
        phaseSteps_ = 0.0;
        for (int t = 0; t < 4; ++t) {
            trackStep_[static_cast<size_t>(t)] = 0;
            smoothed_[static_cast<size_t>(t)] = 0.0f;
            rawVal_[static_cast<size_t>(t)] = 0.0f;
            isRest_[static_cast<size_t>(t)] = false;
        }
        currentStepVisual_.store(0, std::memory_order_relaxed);
        stepTriggered_ = false;
    }

    void triggerKeyReset() noexcept {
        phaseSteps_ = 0.0;
        for (int t = 0; t < 4; ++t)
            trackStep_[static_cast<size_t>(t)] = 0;
        currentStepVisual_.store(0, std::memory_order_relaxed);
        stepTriggered_ = true;
    }

    // Call once per audio sample; returns true on step boundary pulse
    inline bool processSample(const SequencerParams& p, float hostBpm,
                              bool hostPlaying, bool anyKeyHeld) noexcept {
        stepTriggered_ = false;

        bool shouldRun = false;
        switch (p.triggerMode) {
            case SeqTriggerMode::Off:
                for (int t = 0; t < 4; ++t) {
                    smoothed_[static_cast<size_t>(t)] *= 0.995f;
                    rawVal_[static_cast<size_t>(t)] = 0.0f;
                }
                return false;
            case SeqTriggerMode::NormalRun:
                shouldRun = hostPlaying || anyKeyHeld;
                break;
            case SeqTriggerMode::KeyGate:
            case SeqTriggerMode::KeyReset:
                shouldRun = anyKeyHeld;
                break;
            case SeqTriggerMode::FreeRun:
                shouldRun = true;
                break;
        }

        if (!shouldRun) {
            for (int t = 0; t < 4; ++t)
                smoothed_[static_cast<size_t>(t)] += (0.0f - smoothed_[static_cast<size_t>(t)]) * 0.002f;
            return false;
        }

        float bpm = (p.hostSync && hostBpm > 20.0f) ? hostBpm : p.internalBpm;
        bpm = std::clamp(bpm, 30.0f, 300.0f);

        float stepBeats = clockDivToBeats(p.clockDiv);
        if (stepBeats <= 0.0f) stepBeats = 0.25f; // default 1/16

        // Apply subtle swing to even vs odd steps
        int baseStep = trackStep_[0];
        float swingFactor = (baseStep % 2 == 0) ? (1.0f + p.swing) : (1.0f - p.swing);
        swingFactor = std::clamp(swingFactor, 0.55f, 1.45f);

        double stepDurationSec = (60.0 / static_cast<double>(bpm)) * static_cast<double>(stepBeats) * static_cast<double>(swingFactor);
        double stepInc = 1.0 / std::max(1.0, stepDurationSec * sampleRate_);

        phaseSteps_ += stepInc;
        if (phaseSteps_ >= 1.0) {
            phaseSteps_ -= 1.0;
            advanceTracks(p);
            stepTriggered_ = true;
        }

        // Update values per track
        for (int t = 0; t < 4; ++t) {
            int idx = trackStep_[static_cast<size_t>(t)];
            int val = p.steps[static_cast<size_t>(t)][static_cast<size_t>(idx)];
            if (val >= 0) {
                // Map 0..127 -> -1..+1 (64 = 0.0)
                float norm = (static_cast<float>(val) - 64.0f) / 64.0f;
                rawVal_[static_cast<size_t>(t)] = norm;
                isRest_[static_cast<size_t>(t)] = false;
            } else {
                isRest_[static_cast<size_t>(t)] = true;
            }

            // Pitch destinations snap quickly; timbral destinations glide smoothly to avoid zipper noise
            bool isPitch = isPitchDest(p.trackDest[static_cast<size_t>(t)]);
            float coeff = isPitch ? 0.15f : 0.008f;
            smoothed_[static_cast<size_t>(t)] += (rawVal_[static_cast<size_t>(t)] - smoothed_[static_cast<size_t>(t)]) * coeff;
        }

        return stepTriggered_;
    }

    inline float getTrackValue(int track) const noexcept {
        return smoothed_[static_cast<size_t>(std::clamp(track, 0, 3))];
    }

    inline float getTrackRawStepValue(int track) const noexcept {
        return rawVal_[static_cast<size_t>(std::clamp(track, 0, 3))];
    }

    inline bool isTrackRest(int track) const noexcept {
        return isRest_[static_cast<size_t>(std::clamp(track, 0, 3))];
    }

    inline int getVisualStep() const noexcept {
        return currentStepVisual_.load(std::memory_order_relaxed);
    }

private:
    static inline bool isPitchDest(ModDest d) noexcept {
        return d == ModDest::OscAllPitch || d == ModDest::Osc1Pitch ||
               d == ModDest::Osc2Pitch || d == ModDest::Osc3Pitch ||
               d == ModDest::Osc4Pitch;
    }

    void advanceTracks(const SequencerParams& p) noexcept {
        for (int t = 0; t < 4; ++t) {
            int next = (trackStep_[static_cast<size_t>(t)] + 1) & 15;
            // Check for Reset marker (-2): loop back to step 0 immediately
            if (p.steps[static_cast<size_t>(t)][static_cast<size_t>(next)] == -2)
                next = 0;
            trackStep_[static_cast<size_t>(t)] = next;
        }
        currentStepVisual_.store(trackStep_[0], std::memory_order_relaxed);
    }

    double sampleRate_ = 48000.0;
    double phaseSteps_ = 0.0;
    std::array<int, 4> trackStep_ { 0, 0, 0, 0 };
    std::array<float, 4> rawVal_ { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<float, 4> smoothed_ { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<bool, 4> isRest_ { false, false, false, false };
    std::atomic<int> currentStepVisual_ { 0 };
    bool stepTriggered_ = false;
};

} // namespace evolver
