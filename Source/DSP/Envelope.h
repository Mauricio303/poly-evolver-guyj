#pragma once

#include <cmath>
#include <algorithm>

namespace evolver {

//==============================================================================
// Snappy Analog-Curve DADSR Envelope (Used for Filter Env, Amp Env, and Env 3)
// Exponential attack/decay/release curves modeled after Curtis CEM envelopes
//==============================================================================
class Envelope {
public:
    enum class Stage {
        Idle,
        Delay,
        Attack,
        Decay,
        Sustain,
        Release
    };

    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        reset();
    }

    void reset() noexcept {
        stage_ = Stage::Idle;
        level_ = 0.0f;
        delaySamples_ = 0.0f;
    }

    void noteOn(float delaySec = 0.0f) noexcept {
        if (delaySec > 0.0005f) {
            stage_ = Stage::Delay;
            delaySamples_ = delaySec * static_cast<float>(sampleRate_);
        } else {
            stage_ = Stage::Attack;
        }
    }

    void noteOff() noexcept {
        if (stage_ != Stage::Idle)
            stage_ = Stage::Release;
    }

    inline float process(float attackSec, float decaySec, float sustainLevel, float releaseSec) noexcept {
        sustainLevel = std::clamp(sustainLevel, 0.0f, 1.0f);

        switch (stage_) {
            case Stage::Idle:
                level_ = 0.0f;
                return 0.0f;

            case Stage::Delay:
                delaySamples_ -= 1.0f;
                if (delaySamples_ <= 0.0f)
                    stage_ = Stage::Attack;
                return level_;

            case Stage::Attack: {
                // Fast analog RC-style attack targeting slight overshoot (1.15) so it reaches 1.0 crisply
                float coeff = calcCoeff(std::max(0.0008f, attackSec), 2.3f);
                level_ += (1.15f - level_) * coeff;
                if (level_ >= 1.0f) {
                    level_ = 1.0f;
                    stage_ = Stage::Decay;
                }
                return level_;
            }

            case Stage::Decay: {
                float coeff = calcCoeff(std::max(0.003f, decaySec), 4.6f);
                level_ += (sustainLevel - level_) * coeff;
                if (std::abs(level_ - sustainLevel) < 1e-4f) {
                    level_ = sustainLevel;
                    stage_ = Stage::Sustain;
                }
                return level_;
            }

            case Stage::Sustain: {
                // Smoothly track live sustain knob moves
                float coeff = calcCoeff(0.015f, 4.6f);
                level_ += (sustainLevel - level_) * coeff;
                return level_;
            }

            case Stage::Release: {
                float coeff = calcCoeff(std::max(0.003f, releaseSec), 5.0f);
                level_ += (0.0f - level_) * coeff;
                if (level_ < 1e-5f) {
                    level_ = 0.0f;
                    stage_ = Stage::Idle;
                }
                return level_;
            }
        }
        return level_;
    }

    inline bool isActive() const noexcept { return stage_ != Stage::Idle; }
    inline float getLevel() const noexcept { return level_; }

private:
    inline float calcCoeff(float timeSec, float tauFactor) const noexcept {
        float samples = std::max(1.0f, timeSec * static_cast<float>(sampleRate_));
        float x = tauFactor / samples;
        // Fast accurate approximation of 1 - exp(-x) for small x, exact clamp for large x
        if (x < 0.1f)
            return x * (1.0f - 0.5f * x * (1.0f - 0.3333333f * x));
        return 1.0f - std::exp(-x);
    }

    double sampleRate_ = 48000.0;
    Stage stage_ = Stage::Idle;
    float level_ = 0.0f;
    float delaySamples_ = 0.0f;
};

} // namespace evolver
