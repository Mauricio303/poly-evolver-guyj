#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <algorithm>

namespace evolver {

//==============================================================================
// 32 Prophet VS / Dave Smith Evolver Inspired Digital Wavetables
// Each table is 2048 samples with harmonic spectra carefully modeled after
// classic Prophet VS / Evolver ROM shapes (bells, vocals, choir, fifths,
// crystalline glass, metallic, formants, brass, FM, etc.)
//==============================================================================
class ProphetVSWavetables {
public:
    static constexpr int kNumTables = 32;
    static constexpr int kTableSize = 2048;
    static constexpr int kTableMask = kTableSize - 1;

    static const ProphetVSWavetables& instance() {
        static ProphetVSWavetables inst;
        return inst;
    }

    inline float sample(float tablePos, float phase01, bool stepped = false) const noexcept {
        tablePos = std::clamp(tablePos, 0.0f, static_cast<float>(kNumTables - 1));
        phase01 = phase01 - std::floor(phase01);
        float fIdx = phase01 * static_cast<float>(kTableSize);
        int i0 = static_cast<int>(fIdx) & kTableMask;
        int i1 = (i0 + 1) & kTableMask;
        float frac = fIdx - std::floor(fIdx);

        if (stepped) {
            int t = std::clamp(static_cast<int>(std::round(tablePos)), 0, kNumTables - 1);
            const auto& tbl = tables_[static_cast<size_t>(t)];
            return tbl[static_cast<size_t>(i0)] + frac * (tbl[static_cast<size_t>(i1)] - tbl[static_cast<size_t>(i0)]);
        }

        int t0 = static_cast<int>(tablePos);
        int t1 = std::min(t0 + 1, kNumTables - 1);
        float tFrac = tablePos - static_cast<float>(t0);

        const auto& tbl0 = tables_[static_cast<size_t>(t0)];
        const auto& tbl1 = tables_[static_cast<size_t>(t1)];

        float s0 = tbl0[static_cast<size_t>(i0)] + frac * (tbl0[static_cast<size_t>(i1)] - tbl0[static_cast<size_t>(i0)]);
        float s1 = tbl1[static_cast<size_t>(i0)] + frac * (tbl1[static_cast<size_t>(i1)] - tbl1[static_cast<size_t>(i0)]);
        return s0 + tFrac * (s1 - s0);
    }

    const std::array<float, kTableSize>& getTable(int idx) const noexcept {
        idx = std::clamp(idx, 0, kNumTables - 1);
        return tables_[static_cast<size_t>(idx)];
    }

private:
    std::array<std::array<float, kTableSize>, kNumTables> tables_ {};

    static constexpr double kTwoPi = 6.28318530717958647692;

    void normalize(int idx) {
        auto& tbl = tables_[static_cast<size_t>(idx)];
        double mean = 0.0;
        for (float v : tbl) mean += v;
        mean /= static_cast<double>(kTableSize);
        float maxAbs = 1e-6f;
        for (float& v : tbl) {
            v -= static_cast<float>(mean);
            maxAbs = std::max(maxAbs, std::abs(v));
        }
        float inv = 0.96f / maxAbs;
        for (float& v : tbl) v *= inv;
    }

    void addHarmonic(int idx, int h, float amp, float phaseOffset = 0.0f) {
        auto& tbl = tables_[static_cast<size_t>(idx)];
        for (int i = 0; i < kTableSize; ++i) {
            double ph = kTwoPi * static_cast<double>(i) * static_cast<double>(h) / static_cast<double>(kTableSize) + phaseOffset;
            tbl[static_cast<size_t>(i)] += amp * static_cast<float>(std::sin(ph));
        }
    }

    ProphetVSWavetables() {
        // 0: Sine Pure
        addHarmonic(0, 1, 1.0f);

        // 1: VS Bell (shimmering inharmonic-like high partials)
        addHarmonic(1, 1, 1.0f);
        addHarmonic(1, 2, 0.35f);
        addHarmonic(1, 3, 0.45f, 0.4f);
        addHarmonic(1, 5, 0.25f);
        addHarmonic(1, 7, 0.32f, 1.1f);
        addHarmonic(1, 11, 0.22f);
        addHarmonic(1, 14, 0.16f, 0.7f);

        // 2: VS Organ (drawbar tonewheel style)
        addHarmonic(2, 1, 1.0f);
        addHarmonic(2, 2, 0.85f);
        addHarmonic(2, 3, 0.65f);
        addHarmonic(2, 4, 0.50f);
        addHarmonic(2, 6, 0.35f);
        addHarmonic(2, 8, 0.28f);

        // 3: VS Vocal Ah (formants around h3-4 & h8-10)
        addHarmonic(3, 1, 0.85f);
        addHarmonic(3, 2, 0.50f);
        addHarmonic(3, 3, 0.90f);
        addHarmonic(3, 4, 0.75f);
        addHarmonic(3, 5, 0.25f);
        addHarmonic(3, 8, 0.45f);
        addHarmonic(3, 9, 0.50f);
        addHarmonic(3, 10, 0.30f);

        // 4: VS Vocal Oo (warm dark vowel)
        addHarmonic(4, 1, 1.0f);
        addHarmonic(4, 2, 0.78f);
        addHarmonic(4, 3, 0.32f);
        addHarmonic(4, 5, 0.14f);
        addHarmonic(4, 6, 0.18f);

        // 5: VS Choir (lush formant cluster)
        addHarmonic(5, 1, 0.90f);
        addHarmonic(5, 2, 0.62f, 0.3f);
        addHarmonic(5, 3, 0.55f, 0.9f);
        addHarmonic(5, 4, 0.48f, 1.5f);
        addHarmonic(5, 6, 0.38f, 0.2f);
        addHarmonic(5, 7, 0.42f, 2.0f);
        addHarmonic(5, 9, 0.22f);
        addHarmonic(5, 12, 0.18f, 0.8f);

        // 6: VS Brass (rich odd+even brassy spectrum)
        for (int h = 1; h <= 16; ++h)
            addHarmonic(6, h, 1.0f / std::pow(static_cast<float>(h), 0.72f), (h % 2 == 0) ? 0.3f : 0.0f);

        // 7: VS Strings (silky phase-dispersed saw)
        for (int h = 1; h <= 20; ++h)
            addHarmonic(7, h, (1.0f / static_cast<float>(h)) * (0.7f + 0.3f * std::sin(h * 1.1f)), static_cast<float>(h * h) * 0.17f);

        // 8: VS Flute (pure + gentle 2nd/3rd breath)
        addHarmonic(8, 1, 1.0f);
        addHarmonic(8, 2, 0.28f);
        addHarmonic(8, 3, 0.16f);
        addHarmonic(8, 5, 0.06f);

        // 9: VS Glass (crystalline odd upper partials)
        addHarmonic(9, 1, 0.75f);
        addHarmonic(9, 4, 0.55f);
        addHarmonic(9, 7, 0.48f, 0.5f);
        addHarmonic(9, 10, 0.36f);
        addHarmonic(9, 13, 0.28f, 1.2f);
        addHarmonic(9, 17, 0.20f);
        addHarmonic(9, 21, 0.14f);

        // 10: VS Metallic (dense prime harmonics)
        for (int h : {1, 3, 5, 7, 11, 13, 17, 19, 23, 29})
            addHarmonic(10, h, 0.9f / std::sqrt(static_cast<float>(h)), static_cast<float>(h) * 0.618f);

        // 11: VS Harmonic 1 (warm odd series)
        for (int h = 1; h <= 15; h += 2)
            addHarmonic(11, h, 1.0f / static_cast<float>(h));

        // 12: VS Harmonic 2 (bright even-heavy)
        addHarmonic(12, 1, 0.6f);
        for (int h = 2; h <= 16; h += 2)
            addHarmonic(12, h, 1.0f / std::pow(static_cast<float>(h), 0.75f));

        // 13: VS Narrow Pulse (nasal 15% pulse)
        for (int h = 1; h <= 24; ++h) {
            float a = std::sin(3.14159265f * h * 0.15f) / static_cast<float>(h);
            addHarmonic(13, h, a);
        }

        // 14: VS Octave Saw (fundamental + octave saw stack)
        for (int h = 1; h <= 16; ++h) {
            addHarmonic(14, h, 0.65f / static_cast<float>(h));
            if (h * 2 <= 28) addHarmonic(14, h * 2, 0.65f / static_cast<float>(h));
        }

        // 15: VS Fifth Stack (fundamental + fifth harmonic cluster - iconic for Guy J pads & chords!)
        for (int h = 1; h <= 10; ++h) {
            addHarmonic(15, h, 0.7f / static_cast<float>(h));
            if (h * 3 <= 30) addHarmonic(15, h * 3, 0.55f / static_cast<float>(h));
        }

        // 16: VS Sub + 5th (deep house organ/sub chord base)
        addHarmonic(16, 1, 1.0f);
        addHarmonic(16, 2, 0.65f);
        addHarmonic(16, 3, 0.75f);
        addHarmonic(16, 6, 0.35f);
        addHarmonic(16, 9, 0.18f);

        // 17: VS Digital Bass (punchy resonant low-mid)
        addHarmonic(17, 1, 1.0f);
        addHarmonic(17, 2, 0.85f);
        addHarmonic(17, 3, 0.65f);
        addHarmonic(17, 4, 0.55f);
        addHarmonic(17, 5, 0.45f);
        addHarmonic(17, 6, 0.30f);
        addHarmonic(17, 8, 0.22f);

        // 18: VS Clavinet (funky plucked harmonic dip)
        for (int h = 1; h <= 22; ++h) {
            float env = std::sin(h * 0.45f) * (1.0f / std::pow(static_cast<float>(h), 0.65f));
            addHarmonic(18, h, env);
        }

        // 19: VS Marimba (woody 1st + 4th + 10th)
        addHarmonic(19, 1, 1.0f);
        addHarmonic(19, 4, 0.48f);
        addHarmonic(19, 10, 0.18f);

        // 20: VS FM Bell (Bessel-like FM spectrum)
        for (int i = 0; i < kTableSize; ++i) {
            double ph = kTwoPi * static_cast<double>(i) / static_cast<double>(kTableSize);
            tables_[20][static_cast<size_t>(i)] = static_cast<float>(std::sin(ph + 2.4 * std::sin(3.0 * ph)));
        }

        // 21: VS FM Growl (aggressive FM wave)
        for (int i = 0; i < kTableSize; ++i) {
            double ph = kTwoPi * static_cast<double>(i) / static_cast<double>(kTableSize);
            tables_[21][static_cast<size_t>(i)] = static_cast<float>(std::sin(ph + 3.2 * std::sin(2.0 * ph + 0.8 * std::sin(5.0 * ph))));
        }

        // 22: VS Formant E
        addHarmonic(22, 1, 0.8f);
        addHarmonic(22, 2, 0.7f);
        addHarmonic(22, 7, 0.65f);
        addHarmonic(22, 8, 0.75f);
        addHarmonic(22, 9, 0.55f);
        addHarmonic(22, 13, 0.35f);

        // 23: VS Formant I
        addHarmonic(23, 1, 0.9f);
        addHarmonic(23, 9, 0.55f);
        addHarmonic(23, 10, 0.72f);
        addHarmonic(23, 11, 0.60f);
        addHarmonic(23, 15, 0.38f);

        // 24: VS Air Breath (high shimmering cluster + gentle fundamental)
        addHarmonic(24, 1, 0.65f);
        for (int h = 11; h <= 27; ++h)
            addHarmonic(24, h, 0.26f / std::sqrt(static_cast<float>(h - 9)), static_cast<float>(h * 1.9f));

        // 25: VS Sync Sweep (windowed synced harmonic tone)
        for (int i = 0; i < kTableSize; ++i) {
            double t = static_cast<double>(i) / static_cast<double>(kTableSize);
            double w = 0.5 * (1.0 - std::cos(kTwoPi * t));
            tables_[25][static_cast<size_t>(i)] = static_cast<float>(w * std::sin(kTwoPi * 3.5 * t));
        }

        // 26: VS Resonant (peaked spectral bump at h6-h8)
        for (int h = 1; h <= 18; ++h) {
            float d = static_cast<float>(h - 7);
            float peak = std::exp(-0.18f * d * d);
            addHarmonic(26, h, (0.35f / static_cast<float>(h)) + 0.75f * peak);
        }

        // 27: VS Crystalline (high angelic octave/fifth overtones)
        addHarmonic(27, 1, 0.7f);
        addHarmonic(27, 2, 0.5f);
        addHarmonic(27, 4, 0.45f);
        addHarmonic(27, 6, 0.42f);
        addHarmonic(27, 8, 0.38f);
        addHarmonic(27, 12, 0.32f);
        addHarmonic(27, 16, 0.25f);
        addHarmonic(27, 24, 0.18f);

        // 28: VS Warm Pad (creamy progressive house pad wave)
        addHarmonic(28, 1, 1.0f);
        addHarmonic(28, 2, 0.62f, 0.4f);
        addHarmonic(28, 3, 0.42f, 1.1f);
        addHarmonic(28, 4, 0.30f, 2.0f);
        addHarmonic(28, 5, 0.22f, 0.7f);
        addHarmonic(28, 6, 0.16f, 1.7f);
        addHarmonic(28, 8, 0.12f);

        // 29: VS Dark Drone (rich sub-heavy brooding texture)
        addHarmonic(29, 1, 1.0f);
        addHarmonic(29, 2, 0.72f, 0.9f);
        addHarmonic(29, 3, 0.58f, 2.1f);
        addHarmonic(29, 5, 0.35f, 0.3f);
        addHarmonic(29, 7, 0.24f, 1.4f);

        // 30: VS Airy Pluck (crisp transient-ready bright wave)
        for (int h = 1; h <= 16; ++h)
            addHarmonic(30, h, (h % 3 == 0 ? 0.85f : 0.45f) / std::pow(static_cast<float>(h), 0.6f), h * 0.4f);

        // 31: VS Acid Formant (squelchy 303-meets-VS peak)
        for (int h = 1; h <= 20; ++h) {
            float d = static_cast<float>(h - 5);
            float bump = std::exp(-0.22f * d * d);
            addHarmonic(31, h, (0.5f / static_cast<float>(h)) + 0.85f * bump, h * 0.25f);
        }

        for (int t = 0; t < kNumTables; ++t)
            normalize(t);
    }
};

} // namespace evolver
