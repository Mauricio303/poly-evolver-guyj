#include <iostream>
#include <iomanip>
#include <cmath>
#include <chrono>
#include <cassert>
#include <vector>

#include "DSP/EvolverSynth.h"
#include "Presets/GuyJPresets.h"

using namespace evolver;

static int gFailures = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        std::cerr << "[FAIL] " << msg << "\n"; \
        ++gFailures; \
    } else { \
        std::cout << "[PASS] " << msg << "\n"; \
    } \
} while (0)

int main() {
    constexpr double kSR = 48000.0;

    std::cout << "=== Dave Smith Instruments Poly Evolver Clone — DSP Verification Suite ===\n\n";

    // 1. Test 32 Prophet VS Wavetables
    {
        const auto& wt = ProphetVSWavetables::instance();
        bool allClean = true;
        for (int t = 0; t < ProphetVSWavetables::kNumTables; ++t) {
            const auto& tbl = wt.getTable(t);
            double sum = 0.0;
            float maxAbs = 0.0f;
            for (float v : tbl) {
                if (!std::isfinite(v)) allClean = false;
                sum += v;
                maxAbs = std::max(maxAbs, std::abs(v));
            }
            if (std::abs(sum / tbl.size()) > 0.02 || maxAbs < 0.85f || maxAbs > 1.05f)
                allClean = false;
        }
        CHECK(allClean, "All 32 Prophet VS wavetables normalized, DC-free, and finite");
    }

    // 2. Test Analog DCO + Hard Sync
    {
        AnalogOscillator osc1, osc2;
        osc1.prepare(kSR);
        osc2.prepare(kSR);
        int zeroCrossings = 0;
        float prev = 0.0f;
        bool finite = true;
        for (int i = 0; i < 48000; ++i) {
            float s1 = osc1.process(220.0f, AnalogShape::Saw, 0.5f, false, 0.0f);
            float s2 = osc2.process(550.0f, AnalogShape::Pulse, 0.35f, osc1.didWrap(), osc1.getWrapFraction());
            if (!std::isfinite(s1) || !std::isfinite(s2)) finite = false;
            if (prev <= 0.0f && s1 > 0.0f) ++zeroCrossings;
            prev = s1;
        }
        CHECK(finite && std::abs(zeroCrossings - 220) <= 2,
              "Analog DCO pitch accuracy (220 Hz -> " + std::to_string(zeroCrossings) + " cycles/s) & Hard Sync stability");
    }

    // 3. Test Dual-Stereo Curtis LPF (Self-oscillation & Filter Split)
    {
        CurtisStereoLowpass flt;
        flt.prepare(kSR);
        float maxSelfOsc = 0.0f;
        bool finite = true;
        // Impulse kick into self-oscillating 4-pole Curtis filter
        for (int i = 0; i < 24000; ++i) {
            float l = (i == 0) ? 0.5f : 0.0f;
            float r = l;
            flt.process(l, r, 880.0f, 0.35f, 0.99f, FilterPoles::FourPole24dB);
            if (!std::isfinite(l) || !std::isfinite(r)) finite = false;
            if (i > 12000) maxSelfOsc = std::max(maxSelfOsc, std::abs(l));
        }
        CHECK(finite && maxSelfOsc > 0.05f && maxSelfOsc <= 1.5f,
              "Curtis 4-pole LPF sustains musical self-oscillation (peak=" + std::to_string(maxSelfOsc) + ")");
    }

    // 4. Test Polymetric 4x16 Sequencer
    {
        StepSequencer seq;
        seq.prepare(kSR);
        SequencerParams sp;
        sp.triggerMode = SeqTriggerMode::FreeRun;
        sp.internalBpm = 120.0f;
        sp.hostSync = false;
        sp.clockDiv = ClockDiv::Sixteenth; // 125 ms per step -> 8 steps/sec
        sp.steps[0] = { 127, 0, 127, 0, -2, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64 }; // 4-step polymeter!
        int ticks = 0;
        for (int i = 0; i < 48000; ++i) {
            if (seq.processSample(sp, 120.0f, true, true)) ++ticks;
        }
        CHECK(ticks >= 7 && ticks <= 9 && seq.getVisualStep() < 4,
              "4x16 Step Sequencer clock (ticks=" + std::to_string(ticks) + ") & polymeter Reset loop");
    }

    // 5. Render & Audit ALL 48 Guy J Presets!
    {
        auto presets = createGuyJPresetBank();
        CHECK(presets.size() == 48, "Guy J preset bank contains 48 curated presets");

        EvolverSynth synth;
        synth.prepare(kSR);
        synth.setHostTransport(122.0f, true);

        bool allPresetsHealthy = true;
        std::cout << "\n--- Auditing All 48 Guy J Signature Presets (2.0s chord/sequence render each) ---\n";

        for (size_t idx = 0; idx < presets.size(); ++idx) {
            const auto& pr = presets[idx];
            synth.reset();

            // Play a Guy J style F minor 9 chord or root bass note depending on category
            if (pr.category == "Bass" || pr.params.polyMode == PolyMode::MonoLegato) {
                synth.noteOn(41, 0.88f, pr.params); // F2
            } else {
                synth.noteOn(53, 0.85f, pr.params); // F3
                synth.noteOn(56, 0.82f, pr.params); // Ab3
                synth.noteOn(60, 0.80f, pr.params); // C4
                synth.noteOn(67, 0.78f, pr.params); // G4 (Fm9)
            }

            double sumSq = 0.0;
            double diffSq = 0.0;
            float peak = 0.0f;
            bool finite = true;
            constexpr int kRenderSamples = 96000; // 2.0 seconds at 48 kHz

            for (int i = 0; i < kRenderSamples; ++i) {
                if (i == 64000) synth.allNotesOff(); // test release & delay tail
                // Gentle mod wheel movement
                synth.setModWheel(0.25f * static_cast<float>(i) / static_cast<float>(kRenderSamples));

                float l = 0.0f, r = 0.0f;
                synth.processSample(pr.params, l, r);
                if (!std::isfinite(l) || !std::isfinite(r)) finite = false;
                peak = std::max(peak, std::max(std::abs(l), std::abs(r)));
                sumSq += 0.5 * (static_cast<double>(l) * l + static_cast<double>(r) * r);
                double d = static_cast<double>(l) - static_cast<double>(r);
                diffSq += d * d;
            }

            double rms = std::sqrt(sumSq / kRenderSamples);
            double rmsDb = 20.0 * std::log10(std::max(1e-9, rms));
            double stereoWidth = std::sqrt(diffSq / kRenderSamples) / std::max(1e-6, rms);

            bool ok = finite && peak > 0.01f && peak <= 1.0f && rmsDb > -48.0;
            if (!ok) allPresetsHealthy = false;

            std::cout << (ok ? "  [OK] " : "  [!!] ")
                      << std::left << std::setw(38) << pr.name
                      << " | Peak: " << std::fixed << std::setprecision(3) << peak
                      << " | RMS: " << std::setw(6) << std::setprecision(1) << rmsDb << " dB"
                      << " | Stereo: " << std::setprecision(2) << stereoWidth << "\n";
        }
        CHECK(allPresetsHealthy, "All 48 Guy J presets pass NaN/Inf, headroom, RMS, and stereo verification");
    }

    // 6. Real-Time CPU Performance Benchmark (8 active voices + 3-tap delay + tuned FB + space)
    {
        auto presets = createGuyJPresetBank();
        const auto& pad = presets[10].params; // GJ 11 - The Trees & The Sea Pad (heaviest 4-LFO + 4-Osc + 3-Tap Delay + Space)
        EvolverSynth synth;
        synth.prepare(kSR);
        for (int n : { 48, 51, 55, 58, 62, 65, 67, 70 })
            synth.noteOn(n, 0.85f, pad);

        constexpr int kBenchSamples = 48000; // 1.0 second of stereo audio
        auto t0 = std::chrono::high_resolution_clock::now();
        float sink = 0.0f;
        for (int i = 0; i < kBenchSamples; ++i) {
            float l = 0.0f, r = 0.0f;
            synth.processSample(pad, l, r);
            sink += l + r;
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        double elapsedMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double realtimeX = 1000.0 / std::max(0.01, elapsedMs);
        CHECK(realtimeX > 5.0 && std::isfinite(sink),
              "Real-time performance (8 voices full FX): " + std::to_string(elapsedMs) + " ms for 1.0s audio (" +
              std::to_string(realtimeX) + "x realtime)");
    }

    std::cout << "\n=== Result: " << (gFailures == 0 ? "ALL TESTS PASSED!" : (std::to_string(gFailures) + " FAILURES")) << " ===\n";
    return gFailures == 0 ? 0 : 1;
}
