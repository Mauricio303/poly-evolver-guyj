#pragma once

#include <cmath>
#include <algorithm>
#include "Wavetables.h"

namespace evolver {

//==============================================================================
// Prophet VS / Evolver Digital Wavetable Oscillator (Osc 3 & Osc 4)
// Supports continuous/stepped wavetable morphing, Linear FM input, and
// optional authentic 12-bit Prophet VS DAC grit.
//==============================================================================
class DigitalOscillator {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        invSampleRate_ = 1.0 / sampleRate_;
        reset();
    }

    void reset(float initPhase = 0.0f) noexcept {
        phase_ = initPhase - std::floor(initPhase);
        lastSample_ = 0.0f;
    }

    inline float process(float freqHz, float wavePos, float fmInput, float fmAmount,
                         float bitGrit, bool steppedMode) noexcept {
        freqHz = std::clamp(freqHz, 8.0f, static_cast<float>(sampleRate_ * 0.45));
        // Authentic Evolver Linear FM (through-zero capable)
        float modFreq = freqHz + fmInput * (fmAmount * fmAmount) * freqHz * 6.0f;
        float dt = static_cast<float>(modFreq * invSampleRate_);

        phase_ += dt;
        phase_ -= std::floor(phase_);

        float s = ProphetVSWavetables::instance().sample(wavePos, phase_, steppedMode);

        // Optional authentic 12-bit Prophet VS DAC quantization character
        if (bitGrit > 0.001f) {
            float inv = 1.0f - std::clamp(bitGrit, 0.0f, 1.0f);
            float steps = 16.0f + 2032.0f * (inv * inv * inv * inv);
            float q = std::round(s * steps) / steps;
            s = s + bitGrit * (q - s);
        }

        lastSample_ = s;
        return s;
    }

    inline float getLastSample() const noexcept { return lastSample_; }

private:
    double sampleRate_ = 48000.0;
    double invSampleRate_ = 1.0 / 48000.0;
    float phase_ = 0.0f;
    float lastSample_ = 0.0f;
};

} // namespace evolver
