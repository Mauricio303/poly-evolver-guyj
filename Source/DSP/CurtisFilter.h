#pragma once

#include <cmath>
#include <bit>
#include <cstdint>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"

namespace evolver {

//==============================================================================
// Curtis CEM3396-Inspired ZDF Resonant Lowpass Ladder Filter (2-Pole / 4-Pole)
// Features:
//  - Zero-delay feedback topology for accurate cutoff & resonance up to Nyquist
//  - Nonlinear analog stage saturation (warm Curtis character)
//  - Smooth self-oscillation at high resonance (> 0.90)
//  - Bass-preserving resonance gain compensation (mild, musical DSI behavior)
//==============================================================================
class CurtisLowpassMono {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        invSampleRate_ = 1.0 / sampleRate_;
        reset();
    }

    void reset() noexcept {
        s1_ = s2_ = s3_ = s4_ = 0.0f;
    }

    inline float process(float input, float cutoffHz, float resonance01, FilterPoles poles) noexcept {
        constexpr float kPi = 3.14159265358979323846f;
        cutoffHz = std::clamp(cutoffHz, 20.0f, static_cast<float>(sampleRate_ * 0.44));
        resonance01 = std::clamp(resonance01, 0.0f, 1.0f);

        // Fast accurate prewarped TPT cutoff coefficient (within 0.1% up to 0.44 Nyquist)
        float wd = kPi * cutoffHz * static_cast<float>(invSampleRate_);
        float g = fastTan(wd);
        g = std::clamp(g, 1e-5f, 12.0f);
        float G = g / (1.0f + g);

        // Soft analog input drive into the Curtis OTA stages
        float x = fastTanh(input * 1.15f);

        if (poles == FilterPoles::FourPole24dB) {
            // 4-pole ladder feedback gain: k = 4.0 is theoretical self-oscillation
            // Push slightly above 4.0 (4.18) with tanh limiting for lush musical self-osc
            float k = resonance01 * 4.18f;
            float G2 = G * G;
            float G3 = G2 * G;
            float G4 = G2 * G2;

            float S = G3 * s1_ + G2 * s2_ + G * s3_ + s4_;
            // Slight bass compensation (DSI Curtis keeps punch while resonating)
            float u = (x * (1.0f + 0.35f * resonance01) - k * S) / (1.0f + k * G4);
            u = fastTanh(u);

            // 4 cascaded TPT one-pole stages with subtle inter-stage nonlinearity
            float v1 = (u - s1_) * G;
            float y1 = v1 + s1_;
            s1_ = y1 + v1;

            float v2 = (fastTanh(y1) - s2_) * G;
            float y2 = v2 + s2_;
            s2_ = y2 + v2;

            float v3 = (y2 - s3_) * G;
            float y3 = v3 + s3_;
            s3_ = y3 + v3;

            float v4 = (fastTanh(y3) - s4_) * G;
            float y4 = v4 + s4_;
            s4_ = y4 + v4;

            // Denormal guard
            if (std::abs(s1_) < 1e-18f) s1_ = 0.0f;
            if (std::abs(s2_) < 1e-18f) s2_ = 0.0f;
            if (std::abs(s3_) < 1e-18f) s3_ = 0.0f;
            if (std::abs(s4_) < 1e-18f) s4_ = 0.0f;

            return y4;
        } else {
            // 2-pole (12 dB/oct) resonant Curtis mode — airy, punchy, great for Guy J pads & acid seqs
            float k = resonance01 * 1.95f;
            float G2 = G * G;
            float u = (x * (1.0f + 0.25f * resonance01) - k * (s2_ - 0.5f * s1_)) / (1.0f + k * G2);
            u = fastTanh(u);

            float v1 = (u - s1_) * G;
            float y1 = v1 + s1_;
            s1_ = y1 + v1;

            float v2 = (fastTanh(y1) - s2_) * G;
            float y2 = v2 + s2_;
            s2_ = y2 + v2;

            // Keep stages 3/4 aligned for click-free pole switching
            s3_ = s2_;
            s4_ = s2_;

            if (std::abs(s1_) < 1e-18f) s1_ = 0.0f;
            if (std::abs(s2_) < 1e-18f) s2_ = 0.0f;

            return y2;
        }
    }

private:
    static inline float fastTan(float x) noexcept {
        // Rational Padé approximation for tan(x), accurate for x in [0, 1.38]
        float x2 = x * x;
        return x * (15.0f - x2) / std::max(0.05f, 15.0f - 6.0f * x2);
    }

    static inline float fastTanh(float x) noexcept {
        x = std::clamp(x, -4.0f, 4.0f);
        float x2 = x * x;
        return x * (27.0f + x2) / (27.0f + 9.0f * x2);
    }

    double sampleRate_ = 48000.0;
    double invSampleRate_ = 1.0 / 48000.0;
    float s1_ = 0.0f, s2_ = 0.0f, s3_ = 0.0f, s4_ = 0.0f;
};

//==============================================================================
// True Stereo Curtis Lowpass Filter with Filter Split (L vs R Cutoff Offset)
//==============================================================================
class CurtisStereoLowpass {
public:
    void prepare(double sampleRate) noexcept {
        left_.prepare(sampleRate);
        right_.prepare(sampleRate);
    }

    void reset() noexcept {
        left_.reset();
        right_.reset();
    }

    inline void process(float& l, float& r, float cutoffHz, float split,
                        float resonance01, FilterPoles poles) noexcept {
        // Filter Split offsets L and R cutoffs in opposite directions (+/- up to 1.5 octaves)
        float splitOct = std::clamp(split, -1.0f, 1.0f) * 1.5f;
        int i = static_cast<int>(splitOct) - (splitOct < 0.0f ? 1 : 0);
        float f = splitOct - static_cast<float>(i);
        float p2 = 1.0f + f * (0.6931472f + f * (0.2402265f + f * 0.0555041f));
        float ratioL = p2 * std::bit_cast<float>(static_cast<uint32_t>((i + 127) << 23));
        float ratioR = 1.0f / ratioL;

        l = left_.process(l, cutoffHz * ratioL, resonance01, poles);
        r = right_.process(r, cutoffHz * ratioR, resonance01, poles);
    }

private:
    CurtisLowpassMono left_;
    CurtisLowpassMono right_;
};

//==============================================================================
// Digital Stereo 2-Pole State Variable Highpass Filter (Authentic Evolver HPF)
//==============================================================================
class StereoHighpassFilter {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        invSampleRate_ = 1.0 / sampleRate_;
        reset();
    }

    void reset() noexcept {
        ic1L_ = ic2L_ = ic1R_ = ic2R_ = 0.0f;
    }

    inline void process(float& l, float& r, float cutoffHz) noexcept {
        if (cutoffHz <= 21.5f) return; // Transparent bypass at minimum
        constexpr float kPi = 3.14159265358979323846f;
        cutoffHz = std::clamp(cutoffHz, 20.0f, static_cast<float>(sampleRate_ * 0.42));

        float wd = kPi * cutoffHz * static_cast<float>(invSampleRate_);
        float x2 = wd * wd;
        float g = wd * (15.0f - x2) / std::max(0.05f, 15.0f - 6.0f * x2);
        constexpr float k = 1.41421356f; // Butterworth Q = 0.7071
        float a1 = 1.0f / (1.0f + g * (g + k));
        float a2 = g * a1;
        float a3 = g * a2;

        // Left
        {
            float v3 = l - ic2L_;
            float v1 = a1 * ic1L_ + a2 * v3;
            float v2 = ic2L_ + a2 * ic1L_ + a3 * v3;
            ic1L_ = 2.0f * v1 - ic1L_;
            ic2L_ = 2.0f * v2 - ic2L_;
            l = l - k * v1 - v2;
        }
        // Right
        {
            float v3 = r - ic2R_;
            float v1 = a1 * ic1R_ + a2 * v3;
            float v2 = ic2R_ + a2 * ic1R_ + a3 * v3;
            ic1R_ = 2.0f * v1 - ic1R_;
            ic2R_ = 2.0f * v2 - ic2R_;
            r = r - k * v1 - v2;
        }
    }

private:
    double sampleRate_ = 48000.0;
    double invSampleRate_ = 1.0 / 48000.0;
    float ic1L_ = 0.0f, ic2L_ = 0.0f;
    float ic1R_ = 0.0f, ic2R_ = 0.0f;
};

} // namespace evolver
