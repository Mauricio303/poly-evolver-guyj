#pragma once

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include "../Parameters/ParameterIDs.h"
#include "AnalogOscillator.h"
#include "DigitalOscillator.h"
#include "CurtisFilter.h"
#include "Envelope.h"
#include "LFO.h"

namespace evolver {

struct GlobalModState {
    float modWheel = 0.0f;       // 0..1
    float aftertouch = 0.0f;     // 0..1
    float pitchBend = 0.0f;      // -1..+1
    float hostBpm = 122.0f;
    std::array<float, 4> seqVal { 0.0f, 0.0f, 0.0f, 0.0f };
};

//==============================================================================
// Complete Dave Smith Instruments Poly Evolver Stereo Hybrid Voice
// 2 Analog DCOs + 2 Digital Prophet VS Wavetables + Noise + FM/RM +
// Dual-Stereo Curtis LPF + Stereo HPF + 3 Envelopes + 4 LFOs + 4 Mod Slots
//==============================================================================
class EvolverVoice {
public:
    void prepare(double sampleRate, int voiceIndex) noexcept {
        sampleRate_ = std::max(8000.0, sampleRate);
        voiceIndex_ = voiceIndex;
        rngState_ = 0x9E3779B9u ^ static_cast<uint32_t>(voiceIndex * 2654435761u + 17u);

        osc1_.prepare(sampleRate);
        osc2_.prepare(sampleRate);
        osc3_.prepare(sampleRate);
        osc4_.prepare(sampleRate);
        lpf_.prepare(sampleRate);
        hpf_.prepare(sampleRate);
        filterEnv_.prepare(sampleRate);
        ampEnv_.prepare(sampleRate);
        env3_.prepare(sampleRate);

        for (int i = 0; i < 4; ++i)
            lfos_[static_cast<size_t>(i)].prepare(sampleRate, rngState_ + static_cast<uint32_t>(i * 7919));

        // Unique per-voice analog component tolerance (like real discrete PEK voice cards!)
        voiceCardPitchBias_ = nextRandomBipolar() * 0.025f;   // +/- 2.5 cents static card bias
        voiceCardFilterBias_ = nextRandomBipolar() * 0.035f;  // +/- 3.5% static Curtis tolerance
        slopState_ = nextRandomBipolar() * 0.3f;
        reset();
    }

    void reset() noexcept {
        active_ = false;
        held_ = false;
        sustained_ = false;
        midiNote_ = 60;
        velocity_ = 0.0f;
        currentPitchNote_ = 60.0f;
        targetPitchNote_ = 60.0f;
        unisonDetuneSemis_ = 0.0f;
        unisonPan_ = 0.0f;
        age_ = 0;
        filterEnv_.reset();
        ampEnv_.reset();
        env3_.reset();
        lpf_.reset();
        hpf_.reset();
    }

    void noteOn(int midiNote, float velocity, float unisonDetuneSemis, float unisonPan,
                const EvolverParams& p, bool legato, float prevNote) noexcept {
        midiNote_ = midiNote;
        velocity_ = std::clamp(velocity, 0.0f, 1.0f);
        targetPitchNote_ = static_cast<float>(midiNote);
        if (!legato || !active_)
            currentPitchNote_ = (p.glide > 0.005f && prevNote > 0.0f) ? prevNote : targetPitchNote_;

        unisonDetuneSemis_ = unisonDetuneSemis;
        unisonPan_ = unisonPan;
        held_ = true;
        sustained_ = false;
        active_ = true;
        age_ = 0;

        if (!legato) {
            // Subtle phase randomization for organic analog polyphony
            float phOff = (p.oscSlop > 0.01f) ? (0.5f + 0.5f * nextRandomBipolar()) : 0.0f;
            osc1_.reset(phOff * 0.25f);
            osc2_.reset(phOff * 0.5f);
            osc3_.reset(phOff * 0.33f);
            osc4_.reset(phOff * 0.71f);

            filterEnv_.noteOn(0.0f);
            ampEnv_.noteOn(0.0f);
            env3_.noteOn(p.env3Delay);

            for (int i = 0; i < 4; ++i) {
                if (p.lfos[static_cast<size_t>(i)].keySync)
                    lfos_[static_cast<size_t>(i)].reset(0.0f);
            }
        }
    }

    void noteOff(bool sustainPedalDown) noexcept {
        held_ = false;
        if (sustainPedalDown) {
            sustained_ = true;
            return;
        }
        sustained_ = false;
        filterEnv_.noteOff();
        ampEnv_.noteOff();
        env3_.noteOff();
    }

    void releaseSustain() noexcept {
        if (sustained_) {
            sustained_ = false;
            filterEnv_.noteOff();
            ampEnv_.noteOff();
            env3_.noteOff();
        }
    }

    // Subtle filter envelope re-pluck when step sequencer triggers rhythmic steps
    void seqRePluck(const EvolverParams& p) noexcept {
        if (!active_) return;
        filterEnv_.noteOn(0.0f);
        if (p.aEnvSustain < 0.85f)
            ampEnv_.noteOn(0.0f);
    }

    inline void processSample(const EvolverParams& p, const GlobalModState& g,
                              float& outL, float& outR) noexcept {
        if (!active_) {
            outL = 0.0f;
            outR = 0.0f;
            return;
        }
        ++age_;

        // Glide (Portamento)
        if (p.glide > 0.001f) {
            float glideSec = 0.005f + p.glide * p.glide * 1.4f;
            float coeff = 1.0f - std::exp(-4.0f / std::max(1.0f, glideSec * static_cast<float>(sampleRate_)));
            currentPitchNote_ += (targetPitchNote_ - currentPitchNote_) * coeff;
        } else {
            currentPitchNote_ = targetPitchNote_;
        }

        // Slow analog drift (DSI Osc Slop) — Ornstein-Uhlenbeck random walk
        slopCounter_++;
        if ((slopCounter_ & 63) == 0) {
            float target = nextRandomBipolar();
            slopState_ += 0.015f * (target - slopState_);
        }
        float slopSemis = (voiceCardPitchBias_ + slopState_ * 0.14f) * p.oscSlop;

        // Process Envelopes
        float fEnv = filterEnv_.process(p.fEnvAttack, p.fEnvDecay, p.fEnvSustain, p.fEnvRelease);
        float aEnv = ampEnv_.process(p.aEnvAttack, p.aEnvDecay, p.aEnvSustain, p.aEnvRelease);
        float e3   = env3_.process(p.env3Attack, p.env3Decay, p.env3Sustain, p.env3Release);

        // Check voice completion
        if (!ampEnv_.isActive() && p.vcaInitLevel < 0.001f) {
            active_ = false;
            outL = outR = 0.0f;
            return;
        }

        auto fastExp2 = [](float x) noexcept -> float {
            x = std::clamp(x, -12.0f, 12.0f);
            int i = static_cast<int>(x) - (x < 0.0f ? 1 : 0);
            float f = x - static_cast<float>(i);
            float p2 = 1.0f + f * (0.6931472f + f * (0.2402265f + f * 0.0555041f));
            return p2 * std::bit_cast<float>(static_cast<uint32_t>((i + 127) << 23));
        };

        // 12 kHz control-rate update (every 4 audio samples — 12x faster than hardware Evolver!)
        if ((age_ & 3u) == 1u) {
            // Process 4 LFOs (scaled 4x per step)
            std::array<float, 4> lfoVal {};
            for (int i = 0; i < 4; ++i) {
                const auto& lp = p.lfos[static_cast<size_t>(i)];
                float effFreq = (lp.syncDiv == ClockDiv::Free) ? (lp.freqHz * 4.0f) : lp.freqHz;
                // Advance 4 samples worth of phase when synced
                if (lp.syncDiv != ClockDiv::Free) {
                    lfoVal[static_cast<size_t>(i)] = lfos_[static_cast<size_t>(i)].process(
                        lp.shape, effFreq, lp.syncDiv, g.hostBpm * 4.0f, lastLfoFreqMod_[static_cast<size_t>(i)]);
                } else {
                    lfoVal[static_cast<size_t>(i)] = lfos_[static_cast<size_t>(i)].process(
                        lp.shape, effFreq, ClockDiv::Free, g.hostBpm, lastLfoFreqMod_[static_cast<size_t>(i)]);
                }
            }

            modCache_.fill(0.0f);
            auto addMod = [&](ModDest d, float v) noexcept {
                int idx = static_cast<int>(d);
                if (idx > 0 && idx < static_cast<int>(ModDest::Count))
                    modCache_[static_cast<size_t>(idx)] += v;
            };

            addMod(p.env3Dest, e3 * p.env3Amount);
            for (int i = 0; i < 4; ++i)
                addMod(p.lfos[static_cast<size_t>(i)].dest, lfoVal[static_cast<size_t>(i)] * p.lfos[static_cast<size_t>(i)].amount);
            for (int t = 0; t < 4; ++t)
                addMod(p.seq.trackDest[static_cast<size_t>(t)], g.seqVal[static_cast<size_t>(t)] * p.seq.trackAmount[static_cast<size_t>(t)]);

            float noteNorm = (currentPitchNote_ - 60.0f) / 36.0f;
            for (int s = 0; s < 4; ++s) {
                const auto& slot = p.modSlots[static_cast<size_t>(s)];
                if (slot.src == ModSource::Off || slot.dst == ModDest::Off || std::abs(slot.amount) < 1e-5f)
                    continue;
                float srcVal = 0.0f;
                switch (slot.src) {
                    case ModSource::Velocity:   srcVal = velocity_; break;
                    case ModSource::ModWheel:   srcVal = g.modWheel; break;
                    case ModSource::Aftertouch: srcVal = g.aftertouch; break;
                    case ModSource::PitchBend:  srcVal = g.pitchBend; break;
                    case ModSource::NoteNumber: srcVal = noteNorm; break;
                    case ModSource::Env3:       srcVal = e3; break;
                    case ModSource::LFO1:       srcVal = lfoVal[0]; break;
                    case ModSource::LFO2:       srcVal = lfoVal[1]; break;
                    case ModSource::LFO3:       srcVal = lfoVal[2]; break;
                    case ModSource::LFO4:       srcVal = lfoVal[3]; break;
                    case ModSource::SeqTrack1:  srcVal = g.seqVal[0]; break;
                    case ModSource::SeqTrack2:  srcVal = g.seqVal[1]; break;
                    case ModSource::SeqTrack3:  srcVal = g.seqVal[2]; break;
                    case ModSource::SeqTrack4:  srcVal = g.seqVal[3]; break;
                    default: break;
                }
                addMod(slot.dst, srcVal * slot.amount);
            }

            lastLfoFreqMod_[0] = modCache_[static_cast<size_t>(ModDest::LFO1Freq)] * 24.0f;
            lastLfoFreqMod_[1] = modCache_[static_cast<size_t>(ModDest::LFO2Freq)] * 24.0f;
            lastLfoFreqMod_[2] = modCache_[static_cast<size_t>(ModDest::LFO3Freq)] * 24.0f;
            lastLfoFreqMod_[3] = modCache_[static_cast<size_t>(ModDest::LFO4Freq)] * 24.0f;

            float basePitch = currentPitchNote_
                            + g.pitchBend * static_cast<float>(p.pitchBendRange)
                            + unisonDetuneSemis_
                            + slopSemis
                            + modCache_[static_cast<size_t>(ModDest::OscAllPitch)] * 12.0f;

            auto noteToHz = [&](float note) noexcept -> float {
                return 440.0f * fastExp2((note - 69.0f) * (1.0f / 12.0f));
            };

            f1Cache_ = noteToHz(basePitch + p.osc1Freq + p.osc1Fine * 0.01f
                                + modCache_[static_cast<size_t>(ModDest::Osc1Pitch)] * 12.0f);
            f2Cache_ = noteToHz(basePitch + p.osc2Freq + p.osc2Fine * 0.01f
                                + slopSemis * 0.45f
                                + modCache_[static_cast<size_t>(ModDest::Osc2Pitch)] * 12.0f);
            f3Cache_ = noteToHz(basePitch + p.osc3Freq + p.osc3Fine * 0.01f
                                + modCache_[static_cast<size_t>(ModDest::Osc3Pitch)] * 12.0f);
            f4Cache_ = noteToHz(basePitch + p.osc4Freq + p.osc4Fine * 0.01f
                                + modCache_[static_cast<size_t>(ModDest::Osc4Pitch)] * 12.0f);

            float velFilterScale = (1.0f - p.filterVelAmt) + p.filterVelAmt * velocity_;
            float keyTrackOct = ((currentPitchNote_ - 60.0f) / 12.0f) * p.filterKeyTrack;
            float envOct = fEnv * p.filterEnvAmt * 6.0f * velFilterScale;
            float modOct = modCache_[static_cast<size_t>(ModDest::FilterCutoff)] * 5.0f;
            float cardDriftOct = voiceCardFilterBias_ * p.oscSlop;
            baseCutoffCache_ = p.filterCutoff * fastExp2(keyTrackOct + envOct + modOct + cardDriftOct);
            hpfFreqCache_ = std::clamp(p.hpfCutoff * fastExp2(modCache_[static_cast<size_t>(ModDest::HPFCutoff)] * 4.0f), 20.0f, 8000.0f);

            float pan = std::clamp(p.voicePan + unisonPan_ + modCache_[static_cast<size_t>(ModDest::Pan)], -1.0f, 1.0f);
            float p01 = 0.5f * (pan + 1.0f);
            panGainL_ = std::sqrt(1.0f - p01);
            panGainR_ = std::sqrt(p01);
        }

        // Render Analog Osc 1 & 2 (with optional Hard Sync Osc 1 -> Osc 2)
        float pw1 = std::clamp(p.osc1PW + modCache_[static_cast<size_t>(ModDest::Osc1PW)] * 0.42f, 0.05f, 0.95f);
        float pw2 = std::clamp(p.osc2PW + modCache_[static_cast<size_t>(ModDest::Osc2PW)] * 0.42f, 0.05f, 0.95f);

        float l1 = std::clamp(p.osc1Level + modCache_[static_cast<size_t>(ModDest::Osc1Level)], 0.0f, 1.0f);
        float l2 = std::clamp(p.osc2Level + modCache_[static_cast<size_t>(ModDest::Osc2Level)], 0.0f, 1.0f);
        float l3 = std::clamp(p.osc3Level + modCache_[static_cast<size_t>(ModDest::Osc3Level)], 0.0f, 1.0f);
        float l4 = std::clamp(p.osc4Level + modCache_[static_cast<size_t>(ModDest::Osc4Level)], 0.0f, 1.0f);
        float audioModAmt = std::clamp(p.filterAudioMod + modCache_[static_cast<size_t>(ModDest::FilterAudioMod)], 0.0f, 1.0f);

        float s1 = (l1 > 0.0005f || p.osc2Sync || audioModAmt > 0.001f)
                       ? osc1_.process(f1Cache_, p.osc1Shape, pw1, false, 0.0f)
                       : 0.0f;
        bool syncReset = p.osc2Sync && osc1_.didWrap();
        float s2 = (l2 > 0.0005f)
                       ? osc2_.process(f2Cache_, p.osc2Shape, pw2, syncReset, osc1_.getWrapFraction())
                       : 0.0f;

        // Render Digital Prophet VS Osc 3 & 4 (with mutual Linear FM & Ring Mod)
        float fm43 = std::clamp(p.fm4to3 + modCache_[static_cast<size_t>(ModDest::FM4to3)], 0.0f, 1.0f);
        float fm34 = std::clamp(p.fm3to4 + modCache_[static_cast<size_t>(ModDest::FM3to4)], 0.0f, 1.0f);
        float rmAmt = std::clamp(p.ringMod34 + modCache_[static_cast<size_t>(ModDest::RingMod)], 0.0f, 1.0f);

        float s3 = 0.0f, s4 = 0.0f;
        if (l3 > 0.0005f || fm34 > 0.001f || rmAmt > 0.001f) {
            float w3 = std::clamp(p.osc3Wave + modCache_[static_cast<size_t>(ModDest::Osc3Shape)] * 15.0f, 0.0f, 31.0f);
            s3 = osc3_.process(f3Cache_, w3, osc4_.getLastSample(), fm43, p.osc3BitGrit, p.shapeStepped);
        }
        if (l4 > 0.0005f || fm43 > 0.001f || rmAmt > 0.001f) {
            float w4 = std::clamp(p.osc4Wave + modCache_[static_cast<size_t>(ModDest::Osc4Shape)] * 15.0f, 0.0f, 31.0f);
            s4 = osc4_.process(f4Cache_, w4, s3, fm34, p.osc4BitGrit, p.shapeStepped);
        }
        float ring = (rmAmt > 0.001f) ? (s3 * s4 * rmAmt * 0.45f) : 0.0f;

        // White/Warm Noise
        float noiseLvl = std::clamp(p.noiseLevel + modCache_[static_cast<size_t>(ModDest::NoiseLevel)], 0.0f, 1.0f);
        float noise = (noiseLvl > 0.001f) ? (nextRandomBipolar() * noiseLvl * 0.45f) : 0.0f;

        float analogMix = (s1 * l1 + s2 * l2) * 0.42f;
        float digiL = (s3 * l3 * 0.44f + s4 * l4 * 0.36f) + ring;
        float digiR = (s3 * l3 * 0.36f + s4 * l4 * 0.44f) + ring;

        float sigL = analogMix + digiL + noise;
        float sigR = analogMix + digiR + noise;

        // Dual-Stereo Curtis Lowpass Filter (with sample-accurate Audio-Rate Cutoff FM!)
        float totalCutoff = (audioModAmt > 0.001f)
                                ? (baseCutoffCache_ * fastExp2(s1 * audioModAmt * 2.5f))
                                : baseCutoffCache_;
        float res = std::clamp(p.filterRes + modCache_[static_cast<size_t>(ModDest::FilterRes)] * 0.65f, 0.0f, 0.995f);
        float split = std::clamp(p.filterSplit + modCache_[static_cast<size_t>(ModDest::FilterSplit)], -1.0f, 1.0f);

        lpf_.process(sigL, sigR, totalCutoff, split, res, p.filterPoles);

        // Pre-Delay Stereo HPF
        if (p.hpfMode == HpfMode::PreDelay)
            hpf_.process(sigL, sigR, hpfFreqCache_);

        // VCA (Amp Env + Velocity + Initial VCA Level + VCA Mod)
        float velAmpScale = (1.0f - p.aEnvVelAmt) + p.aEnvVelAmt * velocity_;
        float vca = std::clamp(p.vcaInitLevel + aEnv * velAmpScale + modCache_[static_cast<size_t>(ModDest::VCALevel)] * 0.5f, 0.0f, 1.5f);

        outL = sigL * panGainL_ * vca;
        outR = sigR * panGainR_ * vca;
    }

    inline bool isActive() const noexcept { return active_; }
    inline bool isHeld() const noexcept { return held_; }
    inline int getMidiNote() const noexcept { return midiNote_; }
    inline uint64_t getAge() const noexcept { return age_; }
    inline float getAmpLevel() const noexcept { return ampEnv_.getLevel(); }

private:
    inline float nextRandomBipolar() noexcept {
        rngState_ ^= rngState_ << 13;
        rngState_ ^= rngState_ >> 17;
        rngState_ ^= rngState_ << 5;
        return static_cast<float>(static_cast<int32_t>(rngState_)) * (1.0f / 2147483648.0f);
    }

    double sampleRate_ = 48000.0;
    int voiceIndex_ = 0;
    uint32_t rngState_ = 1u;

    AnalogOscillator osc1_;
    AnalogOscillator osc2_;
    DigitalOscillator osc3_;
    DigitalOscillator osc4_;
    CurtisStereoLowpass lpf_;
    StereoHighpassFilter hpf_;
    Envelope filterEnv_;
    Envelope ampEnv_;
    Envelope env3_;
    std::array<LFO, 4> lfos_ {};
    std::array<float, 4> lastLfoFreqMod_ { 0.0f, 0.0f, 0.0f, 0.0f };

    bool active_ = false;
    bool held_ = false;
    bool sustained_ = false;
    int midiNote_ = 60;
    float velocity_ = 0.0f;
    float currentPitchNote_ = 60.0f;
    float targetPitchNote_ = 60.0f;
    float unisonDetuneSemis_ = 0.0f;
    float unisonPan_ = 0.0f;
    uint64_t age_ = 0;

    float voiceCardPitchBias_ = 0.0f;
    float voiceCardFilterBias_ = 0.0f;
    float slopState_ = 0.0f;
    uint32_t slopCounter_ = 0;

    std::array<float, static_cast<size_t>(ModDest::Count)> modCache_ {};
    float f1Cache_ = 440.0f;
    float f2Cache_ = 440.0f;
    float f3Cache_ = 440.0f;
    float f4Cache_ = 440.0f;
    float baseCutoffCache_ = 2000.0f;
    float hpfFreqCache_ = 28.0f;
    float panGainL_ = 0.7071f;
    float panGainR_ = 0.7071f;
};

} // namespace evolver
