#pragma once

#include <cmath>
#include <cstdint>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"

namespace evolver {

inline float clockDivToBeats(ClockDiv div) noexcept {
    switch (div) {
        case ClockDiv::Whole:            return 4.0f;
        case ClockDiv::Half:             return 2.0f;
        case ClockDiv::Quarter:          return 1.0f;
        case ClockDiv::Dotted8th:        return 0.75f;
        case ClockDiv::Eighth:           return 0.5f;
        case ClockDiv::EighthTriplet:    return 1.0f / 3.0f;
        case ClockDiv::Sixteenth:        return 0.25f;
        case ClockDiv::SixteenthTriplet: return 1.0f / 6.0f;
        case ClockDiv::ThirtySecond:     return 0.125f;
        case ClockDiv::Free:
        default:                         return 0.0f;
    }
}

//==============================================================================
// Authentic Poly Evolver LFO (4 per voice)
// Shapes: Triangle, Reverse Saw, Saw, Square, Random (Sample & Hold)
//==============================================================================
class LFO {
public:
    void prepare(double sampleRate, uint32_t seed = 0x12345678u) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        invSampleRate_ = 1.0 / sampleRate_;
        rngState_ = seed ? seed : 0xA5A5A5A5u;
        phase_ = 0.0f;
        shValue_ = nextRandom();
    }

    void reset(float startPhase = 0.0f) noexcept {
        phase_ = startPhase - std::floor(startPhase);
        shValue_ = nextRandom();
    }

    inline float process(LfoShape shape, float freqHz, ClockDiv syncDiv, float bpm,
                         float freqModSemitones = 0.0f) noexcept {
        float hz = freqHz;
        if (syncDiv != ClockDiv::Free) {
            float beats = clockDivToBeats(syncDiv);
            float safeBpm = std::clamp(bpm, 30.0f, 300.0f);
            float periodSec = (60.0f / safeBpm) * beats;
            hz = 1.0f / std::max(0.01f, periodSec);
        }

        if (std::abs(freqModSemitones) > 0.001f)
            hz *= std::exp2(freqModSemitones / 12.0f);

        hz = std::clamp(hz, 0.01f, 60.0f);
        phase_ += static_cast<float>(hz * invSampleRate_);
        if (phase_ >= 1.0f) {
            phase_ -= std::floor(phase_);
            shValue_ = nextRandom();
        }

        switch (shape) {
            case LfoShape::Triangle:
                return 1.0f - 4.0f * std::abs(phase_ - 0.5f);
            case LfoShape::ReverseSaw:
                return 1.0f - 2.0f * phase_;
            case LfoShape::Saw:
                return 2.0f * phase_ - 1.0f;
            case LfoShape::Square:
                return (phase_ < 0.5f) ? 1.0f : -1.0f;
            case LfoShape::Random:
                return shValue_;
        }
        return 0.0f;
    }

private:
    inline float nextRandom() noexcept {
        rngState_ ^= rngState_ << 13;
        rngState_ ^= rngState_ >> 17;
        rngState_ ^= rngState_ << 5;
        return static_cast<float>(static_cast<int32_t>(rngState_)) * (1.0f / 2147483648.0f);
    }

    double sampleRate_ = 48000.0;
    double invSampleRate_ = 1.0 / 48000.0;
    float phase_ = 0.0f;
    float shValue_ = 0.0f;
    uint32_t rngState_ = 0x12345678u;
};

} // namespace evolver
