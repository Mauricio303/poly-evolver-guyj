#pragma once

#include <cmath>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"

namespace evolver {

//==============================================================================
// CEM3396-Inspired Analog DCO (PolyBLEP Anti-Aliased + Hard Sync + Analog Slop)
//==============================================================================
class AnalogOscillator {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        invSampleRate_ = 1.0 / sampleRate_;
        reset();
    }

    void reset(float initPhase = 0.0f) noexcept {
        phase_ = initPhase - std::floor(initPhase);
        triIntegrator_ = 0.0f;
        lastWrapped_ = false;
        wrapFrac_ = 0.0f;
    }

    // Returns sample in [-1, 1].
    // If hardSyncReset is true, synchronizes to master oscillator's exact subsample wrap point.
    inline float process(float freqHz, AnalogShape shape, float pw,
                         bool hardSyncReset = false, float masterWrapFrac = 0.0f) noexcept {
        freqHz = std::clamp(freqHz, 8.0f, static_cast<float>(sampleRate_ * 0.45));
        float dt = static_cast<float>(freqHz * invSampleRate_);
        pw = std::clamp(pw, 0.05f, 0.95f);

        lastWrapped_ = false;

        if (hardSyncReset) {
            // Subsample-accurate hard sync reset to reduce aliasing
            phase_ = std::clamp(masterWrapFrac * dt, 0.0f, 0.9999f);
        } else {
            phase_ += dt;
            if (phase_ >= 1.0f) {
                phase_ -= 1.0f;
                lastWrapped_ = true;
                wrapFrac_ = (dt > 1e-7f) ? (phase_ / dt) : 0.0f;
            }
        }

        auto renderSaw = [&](float ph) noexcept -> float {
            float raw = 2.0f * ph - 1.0f;
            raw -= polyBlep(ph, dt);
            return raw;
        };

        auto renderPulse = [&](float ph, float width) noexcept -> float {
            float raw = (ph < width) ? 1.0f : -1.0f;
            raw += polyBlep(ph, dt);
            float shifted = ph - width;
            if (shifted < 0.0f) shifted += 1.0f;
            raw -= polyBlep(shifted, dt);
            // DC offset compensation for asymmetric pulse width
            raw -= (2.0f * width - 1.0f);
            return raw * 0.85f;
        };

        auto renderTri = [&](float ph) noexcept -> float {
            // Band-limited square integrated with leaky integrator for warm analog triangle
            float sq = (ph < 0.5f) ? 1.0f : -1.0f;
            sq += polyBlep(ph, dt);
            float shifted = ph - 0.5f;
            if (shifted < 0.0f) shifted += 1.0f;
            sq -= polyBlep(shifted, dt);

            triIntegrator_ = dt * 4.0f * sq + (1.0f - dt * 0.02f) * triIntegrator_;
            // Gentle fallback blend for ultra-low/high stability
            float pureTri = 1.0f - 4.0f * std::abs(ph - 0.5f);
            triIntegrator_ = std::clamp(triIntegrator_, -1.25f, 1.25f);
            return 0.5f * triIntegrator_ + 0.5f * pureTri;
        };

        float out = 0.0f;
        switch (shape) {
            case AnalogShape::Saw:
                out = renderSaw(phase_);
                break;
            case AnalogShape::Triangle:
                out = renderTri(phase_);
                break;
            case AnalogShape::SawTri:
                out = 0.58f * renderSaw(phase_) + 0.52f * renderTri(phase_);
                break;
            case AnalogShape::Pulse:
                out = renderPulse(phase_, pw);
                break;
        }

        // Subtle CEM3396 analog core warmth (2nd-order even harmonic bloom)
        out = out + 0.035f * (out * out - 0.33f);
        return out;
    }

    inline bool didWrap() const noexcept { return lastWrapped_; }
    inline float getWrapFraction() const noexcept { return wrapFrac_; }

private:
    static inline float polyBlep(float t, float dt) noexcept {
        if (dt <= 1e-7f) return 0.0f;
        if (t < dt) {
            t /= dt;
            return t + t - t * t - 1.0f;
        } else if (t > 1.0f - dt) {
            t = (t - 1.0f) / dt;
            return t * t + t + t + 1.0f;
        }
        return 0.0f;
    }

    double sampleRate_ = 48000.0;
    double invSampleRate_ = 1.0 / 48000.0;
    float phase_ = 0.0f;
    float triIntegrator_ = 0.0f;
    bool lastWrapped_ = false;
    float wrapFrac_ = 0.0f;
};

} // namespace evolver
