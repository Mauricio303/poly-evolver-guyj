#pragma once

#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"
#include "LFO.h"
#include "CurtisFilter.h"

namespace evolver {

//==============================================================================
// Authentic Poly Evolver Stereo Effects Section:
//  1. Tuned Feedback / Grunge Line (short resonant comb feedback loop)
//  2. Analog / Digital Distortion
//  3. Output Hack (Bit Reduction + Sample-Rate Decimation)
//  4. 3-Tap Synced Stereo Delay with Feedback 1 (Normal) & Feedback 2 (HPF Dub Cross)
//  5. Optional Master Space (Lush Stereo Allpass/FDN Diffusion for Guy J atmospheres)
//==============================================================================
class StereoDelayFX {
public:
    void prepare(double sampleRate) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        // Up to 2.5 seconds delay buffer
        maxDelaySamples_ = static_cast<int>(sampleRate_ * 2.5) + 16;
        delayBufL_.assign(static_cast<size_t>(maxDelaySamples_), 0.0f);
        delayBufR_.assign(static_cast<size_t>(maxDelaySamples_), 0.0f);
        writePos_ = 0;

        // Tuned feedback comb buffer (down to 20 Hz -> ~50ms)
        fbMaxSamples_ = static_cast<int>(sampleRate_ * 0.08) + 16;
        fbBufL_.assign(static_cast<size_t>(fbMaxSamples_), 0.0f);
        fbBufR_.assign(static_cast<size_t>(fbMaxSamples_), 0.0f);
        fbWritePos_ = 0;

        // Subtle lush progressive space diffusion (4-channel Schroeder/FDN tank)
        constexpr std::array<float, 4> kTankMs = { 31.7f, 43.3f, 59.1f, 73.9f };
        for (int i = 0; i < 4; ++i) {
            int len = std::max(64, static_cast<int>(sampleRate_ * kTankMs[static_cast<size_t>(i)] * 0.001));
            spaceBuf_[static_cast<size_t>(i)].assign(static_cast<size_t>(len), 0.0f);
            spacePos_[static_cast<size_t>(i)] = 0;
            spaceLp_[static_cast<size_t>(i)] = 0.0f;
        }

        postHpf_.prepare(sampleRate);
        reset();
    }

    void reset() noexcept {
        std::fill(delayBufL_.begin(), delayBufL_.end(), 0.0f);
        std::fill(delayBufR_.begin(), delayBufR_.end(), 0.0f);
        std::fill(fbBufL_.begin(), fbBufL_.end(), 0.0f);
        std::fill(fbBufR_.begin(), fbBufR_.end(), 0.0f);
        for (int i = 0; i < 4; ++i) {
            std::fill(spaceBuf_[static_cast<size_t>(i)].begin(), spaceBuf_[static_cast<size_t>(i)].end(), 0.0f);
            spaceLp_[static_cast<size_t>(i)] = 0.0f;
        }
        fbLpL_ = fbLpR_ = 0.0f;
        hpfFbStateL_ = hpfFbStateR_ = 0.0f;
        dlyLpL_ = dlyLpR_ = 0.0f;
        hackHoldL_ = hackHoldR_ = 0.0f;
        hackCounter_ = 0.0f;
        smoothTapSamples_.fill(static_cast<float>(sampleRate_ * 0.25));
        postHpf_.reset();
    }

    inline void processSample(float& l, float& r, const EvolverParams& p, float bpm,
                              float modDelay1 = 0.0f, float modDelay2 = 0.0f, float modDelay3 = 0.0f,
                              float modDelayLevel = 0.0f, float modDelayFb = 0.0f,
                              float modFbFreq = 0.0f, float modFbLevel = 0.0f,
                              float modDist = 0.0f, float modHack = 0.0f,
                              float modHpf = 0.0f) noexcept {
        // 1. Tuned Feedback / Grunge Line (iconic Evolver comb resonator)
        float fbLvl = std::clamp(p.fbLevel + modFbLevel, 0.0f, 0.96f);
        if (fbLvl > 0.001f) {
            float freq = std::clamp(p.fbFreq * std::exp2(modFbFreq * 2.0f), 25.0f, 2400.0f);
            float delaySamps = std::clamp(static_cast<float>(sampleRate_) / freq, 2.0f, static_cast<float>(fbMaxSamples_ - 4));
            float tapL = readLinear(fbBufL_, fbWritePos_, delaySamps, fbMaxSamples_);
            float tapR = readLinear(fbBufR_, fbWritePos_, delaySamps * 1.006f, fbMaxSamples_); // micro stereo spread

            // Gentle damping in feedback loop
            fbLpL_ += 0.35f * (tapL - fbLpL_);
            fbLpR_ += 0.35f * (tapR - fbLpR_);

            float polarity = p.fbGrunge ? -1.0f : 1.0f;
            float fbGain = fbLvl * 0.88f * polarity;

            float inL = fastTanh(l + fbLpL_ * fbGain);
            float inR = fastTanh(r + fbLpR_ * fbGain);

            fbBufL_[static_cast<size_t>(fbWritePos_)] = inL;
            fbBufR_[static_cast<size_t>(fbWritePos_)] = inR;
            fbWritePos_ = (fbWritePos_ + 1) % fbMaxSamples_;

            l = inL;
            r = inR;
        } else {
            fbBufL_[static_cast<size_t>(fbWritePos_)] = 0.0f;
            fbBufR_[static_cast<size_t>(fbWritePos_)] = 0.0f;
            fbWritePos_ = (fbWritePos_ + 1) % fbMaxSamples_;
        }

        // 2. Evolver Distortion (Warm asymmetric analog saturation)
        float dist = std::clamp(p.distortion + modDist, 0.0f, 1.0f);
        if (dist > 0.002f) {
            float drive = 1.0f + dist * dist * 11.0f;
            float norm = 1.0f / (1.0f + dist * 0.65f);
            l = fastTanh(l * drive + 0.08f * dist) * norm;
            r = fastTanh(r * drive + 0.08f * dist) * norm;
        }

        // 3. Evolver Output Hack (Combined Bit Reduction + Sample-Rate Decimation)
        float hack = std::clamp(p.outputHack + modHack, 0.0f, 1.0f);
        if (hack > 0.002f) {
            // Sample-rate reduction factor: 1x up to 24x
            float decimate = 1.0f + hack * hack * 23.0f;
            hackCounter_ += 1.0f;
            if (hackCounter_ >= decimate) {
                hackCounter_ -= decimate;
                // Bitcrush from 16-bit down to ~3.5-bit
                float levels = std::max(6.0f, 2048.0f * std::pow(0.004f, hack));
                hackHoldL_ = std::round(l * levels) / levels;
                hackHoldR_ = std::round(r * levels) / levels;
            }
            float wet = std::min(1.0f, hack * 1.4f);
            l = l + wet * (hackHoldL_ - l);
            r = r + wet * (hackHoldR_ - r);
        }

        // 4. Evolver 3-Tap Stereo Delay
        float tapMod[3] = { modDelay1, modDelay2, modDelay3 };
        float wetL = 0.0f;
        float wetR = 0.0f;
        float fbTapL = 0.0f;
        float fbTapR = 0.0f;
        float lvlModScale = std::clamp(1.0f + modDelayLevel, 0.0f, 2.0f);

        for (int t = 0; t < 3; ++t) {
            const auto& tap = p.delays[static_cast<size_t>(t)];
            float ms = tap.timeMs;
            if (tap.syncDiv != ClockDiv::Free) {
                float safeBpm = std::clamp(bpm, 30.0f, 300.0f);
                ms = (60000.0f / safeBpm) * clockDivToBeats(tap.syncDiv);
            }
            if (std::abs(tapMod[t]) > 1e-4f)
                ms *= (1.0f + 0.3465736f * tapMod[t]);
            float targetSamples = std::clamp(ms * 0.001f * static_cast<float>(sampleRate_),
                                             16.0f, static_cast<float>(maxDelaySamples_ - 4));
            // Smooth delay time changes for lush tape-like pitch glide
            smoothTapSamples_[static_cast<size_t>(t)] += 0.0015f * (targetSamples - smoothTapSamples_[static_cast<size_t>(t)]);

            float tapLvl = std::clamp(tap.level * lvlModScale, 0.0f, 1.0f);
            if (tapLvl <= 0.0005f && t == 2) continue;

            float sL = readLinear(delayBufL_, writePos_, smoothTapSamples_[static_cast<size_t>(t)], maxDelaySamples_);
            float sR = readLinear(delayBufR_, writePos_, smoothTapSamples_[static_cast<size_t>(t)], maxDelaySamples_);

            float pan01 = 0.5f * (std::clamp(tap.pan, -1.0f, 1.0f) + 1.0f);
            float gL = std::sqrt(1.0f - pan01);
            float gR = std::sqrt(pan01);

            float monoMix = 0.5f * (sL + sR);
            wetL += (0.5f * sL + 0.5f * monoMix) * gL * tapLvl;
            wetR += (0.5f * sR + 0.5f * monoMix) * gR * tapLvl;

            if (t == 0) fbTapL += sL;
            if (t == 1) fbTapR += sR;
            if (t == 2) { fbTapL += 0.4f * sR; fbTapR += 0.4f * sL; }
        }

        // Warm analog dark tape rolloff in delay feedback
        dlyLpL_ += 0.32f * (fbTapL - dlyLpL_);
        dlyLpR_ += 0.32f * (fbTapR - dlyLpR_);

        // Highpass-filtered cross-feedback (Feedback 2 -> iconic dubby progressive echoes!)
        hpfFbStateL_ += 0.03f * (dlyLpL_ - hpfFbStateL_);
        hpfFbStateR_ += 0.03f * (dlyLpR_ - hpfFbStateR_);
        float hpfL = dlyLpL_ - hpfFbStateL_;
        float hpfR = dlyLpR_ - hpfFbStateR_;

        float fb1 = std::clamp(p.delayFeedback1 + modDelayFb * 0.5f, 0.0f, 0.88f);
        float fb2 = std::clamp(p.delayFeedback2 + modDelayFb * 0.5f, 0.0f, 0.85f);

        float writeL = fastTanh(l + dlyLpL_ * fb1 * 0.72f + hpfR * fb2 * 0.65f);
        float writeR = fastTanh(r + dlyLpR_ * fb1 * 0.72f + hpfL * fb2 * 0.65f);

        delayBufL_[static_cast<size_t>(writePos_)] = writeL;
        delayBufR_[static_cast<size_t>(writePos_)] = writeR;
        writePos_ = (writePos_ + 1) % maxDelaySamples_;

        l += wetL;
        r += wetR;

        // Post-delay HPF option (authentic Evolver routing switch)
        if (p.hpfMode == HpfMode::PostDelay) {
            float hpfFreq = std::clamp(p.hpfCutoff * std::exp2(modHpf * 4.0f), 20.0f, 8000.0f);
            postHpf_.process(l, r, hpfFreq);
        }

        // 5. Optional Master Space (Lush 4x4 Hadamard FDN progressive house ambience)
        if (p.masterSpace > 0.002f) {
            float d[4];
            for (int i = 0; i < 4; ++i) {
                auto& buf = spaceBuf_[static_cast<size_t>(i)];
                int pos = spacePos_[static_cast<size_t>(i)];
                float raw = buf[static_cast<size_t>(pos)];
                // Warm dark hall damping
                spaceLp_[static_cast<size_t>(i)] += 0.28f * (raw - spaceLp_[static_cast<size_t>(i)]);
                d[i] = spaceLp_[static_cast<size_t>(i)];
            }

            // Orthogonal Hadamard mixing matrix (unitary energy preservation)
            float m0 = 0.5f * (d[0] + d[1] + d[2] + d[3]);
            float m1 = 0.5f * (d[0] - d[1] + d[2] - d[3]);
            float m2 = 0.5f * (d[0] + d[1] - d[2] - d[3]);
            float m3 = 0.5f * (d[0] - d[1] - d[2] + d[3]);

            float decay = 0.55f + 0.34f * p.masterSpace;
            float inL = l * 0.35f;
            float inR = r * 0.35f;

            float w[4] = {
                inL + m0 * decay,
                inR + m1 * decay,
                inL + m2 * decay,
                inR + m3 * decay
            };

            for (int i = 0; i < 4; ++i) {
                auto& buf = spaceBuf_[static_cast<size_t>(i)];
                int pos = spacePos_[static_cast<size_t>(i)];
                buf[static_cast<size_t>(pos)] = fastTanh(w[i]);
                spacePos_[static_cast<size_t>(i)] = (pos + 1) % static_cast<int>(buf.size());
            }

            float spaceL = 0.5f * (d[0] + d[2]);
            float spaceR = 0.5f * (d[1] + d[3]);
            float mix = p.masterSpace * 0.55f;
            l += spaceL * mix;
            r += spaceR * mix;
        }
    }

private:
    static inline float fastTanh(float x) noexcept {
        x = std::clamp(x, -4.0f, 4.0f);
        float x2 = x * x;
        return x * (27.0f + x2) / (27.0f + 9.0f * x2);
    }

    static inline float readLinear(const std::vector<float>& buf, int writePos,
                                   float delaySamples, int maxLen) noexcept {
        float readPos = static_cast<float>(writePos) - delaySamples;
        while (readPos < 0.0f) readPos += static_cast<float>(maxLen);
        int i0 = static_cast<int>(readPos) % maxLen;
        int i1 = (i0 + 1) % maxLen;
        float frac = readPos - std::floor(readPos);
        return buf[static_cast<size_t>(i0)] + frac * (buf[static_cast<size_t>(i1)] - buf[static_cast<size_t>(i0)]);
    }

    double sampleRate_ = 48000.0;
    int maxDelaySamples_ = 120000;
    std::vector<float> delayBufL_;
    std::vector<float> delayBufR_;
    int writePos_ = 0;
    std::array<float, 3> smoothTapSamples_ { 12000.0f, 16000.0f, 24000.0f };

    int fbMaxSamples_ = 4096;
    std::vector<float> fbBufL_;
    std::vector<float> fbBufR_;
    int fbWritePos_ = 0;
    float fbLpL_ = 0.0f, fbLpR_ = 0.0f;

    float dlyLpL_ = 0.0f, dlyLpR_ = 0.0f;
    float hpfFbStateL_ = 0.0f, hpfFbStateR_ = 0.0f;

    float hackHoldL_ = 0.0f, hackHoldR_ = 0.0f;
    float hackCounter_ = 0.0f;

    std::array<std::vector<float>, 4> spaceBuf_;
    std::array<int, 4> spacePos_ { 0, 0, 0, 0 };
    std::array<float, 4> spaceLp_ { 0.0f, 0.0f, 0.0f, 0.0f };

    StereoHighpassFilter postHpf_;
};

} // namespace evolver
