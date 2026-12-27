#pragma once

#include <string>
#include <vector>
#include "../Parameters/ParameterIDs.h"

namespace evolver {

struct EvolverPreset {
    std::string name;
    std::string category;
    std::string description;
    EvolverParams params;
};

//==============================================================================
// 48 Curated Dave Smith Poly Evolver Presets — Guy J / Lost & Found Edition
// Crafted specifically around Guy J's progressive house sonic signature:
// warm Curtis analog depth, Prophet VS crystalline shimmer, polymetric 4x16
// sequences, wide stereo filter split, and dubby 3-tap cross-feedback delays.
//==============================================================================
inline std::vector<EvolverPreset> createGuyJPresetBank() {
    std::vector<EvolverPreset> bank;
    bank.reserve(48);

    // Helper: base clean patch so every preset starts from known musical defaults
    auto makeBase = []() -> EvolverParams {
        EvolverParams p;
        p.masterVolume = 0.78f;
        p.polyMode = PolyMode::Poly8;
        p.unisonDetune = 0.16f;
        p.voiceSpread = 0.35f;
        p.oscSlop = 0.25f;
        p.glide = 0.0f;
        p.pitchBendRange = 2;
        p.noiseLevel = 0.0f;

        p.osc1Freq = 0.0f; p.osc1Fine = -4.0f; p.osc1Shape = AnalogShape::Saw; p.osc1PW = 0.5f; p.osc1Level = 0.80f;
        p.osc2Freq = 0.0f; p.osc2Fine = 5.0f;  p.osc2Shape = AnalogShape::Saw; p.osc2PW = 0.5f; p.osc2Level = 0.70f; p.osc2Sync = false;
        p.osc3Freq = 0.0f; p.osc3Fine = -3.0f; p.osc3Wave = 1.0f; p.osc3Level = 0.0f; p.osc3BitGrit = 0.12f;
        p.osc4Freq = 12.0f; p.osc4Fine = 3.0f; p.osc4Wave = 9.0f; p.osc4Level = 0.0f; p.osc4BitGrit = 0.12f;

        p.fm4to3 = 0.0f; p.fm3to4 = 0.0f; p.ringMod34 = 0.0f; p.shapeStepped = false;

        p.filterCutoff = 1800.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.38f; p.filterKeyTrack = 0.50f; p.filterAudioMod = 0.0f;
        p.filterSplit = 0.06f; p.filterVelAmt = 0.35f;

        p.hpfCutoff = 32.0f; p.hpfMode = HpfMode::PreDelay;

        p.fEnvAttack = 0.008f; p.fEnvDecay = 0.55f; p.fEnvSustain = 0.25f; p.fEnvRelease = 0.65f;
        p.aEnvAttack = 0.006f; p.aEnvDecay = 0.45f; p.aEnvSustain = 0.78f; p.aEnvRelease = 0.55f;
        p.aEnvVelAmt = 0.45f; p.vcaInitLevel = 0.0f; p.voicePan = 0.0f;

        p.env3Delay = 0.0f; p.env3Attack = 0.25f; p.env3Decay = 0.9f; p.env3Sustain = 0.0f; p.env3Release = 0.5f;
        p.env3Amount = 0.0f; p.env3Dest = ModDest::Off;

        for (auto& l : p.lfos) {
            l.shape = LfoShape::Triangle; l.freqHz = 0.35f; l.syncDiv = ClockDiv::Free;
            l.amount = 0.0f; l.dest = ModDest::Off; l.keySync = false;
        }

        // Musical performance defaults: ModWheel -> Filter Cutoff, Aftertouch -> Resonance
        p.modSlots[0] = { ModSource::ModWheel, 0.45f, ModDest::FilterCutoff };
        p.modSlots[1] = { ModSource::Aftertouch, 0.22f, ModDest::FilterRes };
        p.modSlots[2] = { ModSource::ModWheel, 0.20f, ModDest::DelayFeedback };
        p.modSlots[3] = { ModSource::Off, 0.0f, ModDest::Off };

        // Classic Guy J 3-Tap Stereo Delay defaults
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.28f, -0.70f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.22f,  0.70f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.14f,  0.00f };
        p.delayFeedback1 = 0.34f;
        p.delayFeedback2 = 0.24f;

        p.fbFreq = 110.0f; p.fbLevel = 0.0f; p.fbGrunge = false;
        p.distortion = 0.06f; p.outputHack = 0.0f; p.masterSpace = 0.20f;

        p.seq.triggerMode = SeqTriggerMode::Off;
        p.seq.internalBpm = 122.0f;
        p.seq.hostSync = true;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.08f;
        return p;
    };

    //--------------------------------------------------------------------------
    // 01. GJ 01 - Lost & Found Rolling Seq (Signature Guy J Polymetric Groove)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.oscSlop = 0.28f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.85f; p.osc1Fine = -5.0f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.32f; p.osc2Level = 0.65f; p.osc2Fine = 6.0f;
        p.osc3Wave = 1.0f; p.osc3Freq = 12.0f; p.osc3Level = 0.36f; p.osc3BitGrit = 0.18f; // VS Bell +1 oct
        p.osc4Wave = 15.0f; p.osc4Freq = 7.0f; p.osc4Level = 0.18f; // Subtle VS Fifth

        p.filterCutoff = 480.0f; p.filterRes = 0.42f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.55f; p.filterSplit = 0.16f;
        p.fEnvAttack = 0.003f; p.fEnvDecay = 0.26f; p.fEnvSustain = 0.12f; p.fEnvRelease = 0.35f;
        p.aEnvAttack = 0.003f; p.aEnvDecay = 0.30f; p.aEnvSustain = 0.68f; p.aEnvRelease = 0.40f;
        p.hpfCutoff = 55.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.09f, ClockDiv::Free, 0.22f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.13f, ClockDiv::Free, 0.20f, ModDest::Osc3Shape, false };

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.10f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::FilterRes, ModDest::Pan };
        p.seq.trackAmount = { 0.55f, 0.35f, 0.28f, 0.45f };
        // Track 1: Hypnotic rhythmic cutoff accents
        p.seq.steps[0] = { 112, 42, 76, 98, 36, 88, 120, 48, 92, 38, 108, 62, 40, 104, 72, 54 };
        // Track 2: Subtle minor-pentatonic rolling pulse (64 = 0, ~5.3 per semi at 0.35 amt -> hypnotic motif)
        p.seq.steps[1] = { 64, 64, 76, 64, 88, 64, 76, 64, 64, 82, 64, 96, 64, 76, 64, 70 };
        // Track 3: Polymetric 12-step resonance breath (Reset at step 12!)
        p.seq.steps[2] = { 48, 68, 86, 60, 44, 92, 74, 52, 100, 64, 80, 56, -2, 64, 64, 64 };
        // Track 4: Stereo dance left/right
        p.seq.steps[3] = { 40, 88, 52, 76, 30, 98, 64, 84, 38, 92, 56, 72, 28, 100, 60, 80 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.78f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.18f,  0.00f };
        p.delayFeedback1 = 0.42f; p.delayFeedback2 = 0.32f;
        p.distortion = 0.14f; p.masterSpace = 0.24f;
        bank.push_back({ "GJ 01 - Lost & Found Rolling Seq", "Sequence", "Hypnotic 4-track polymetric Curtis + VS bell sequence", p });
    }

    //--------------------------------------------------------------------------
    // 02. GJ 02 - Tel Aviv Dusk Arp
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.osc1Shape = AnalogShape::SawTri; p.osc1Level = 0.78f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = 12.0f; p.osc2Level = 0.55f;
        p.osc3Wave = 30.0f; p.osc3Level = 0.48f; p.osc3Fine = 4.0f; // VS Airy Pluck
        p.osc4Wave = 9.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.28f; // VS Glass

        p.filterCutoff = 680.0f; p.filterRes = 0.30f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.52f; p.filterSplit = 0.22f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.22f; p.fEnvSustain = 0.08f; p.fEnvRelease = 0.45f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.28f; p.aEnvSustain = 0.55f; p.aEnvRelease = 0.55f;
        p.hpfCutoff = 95.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.12f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::Osc3Shape, ModDest::FilterSplit };
        p.seq.trackAmount = { 0.42f, 0.50f, 0.25f, 0.35f };
        p.seq.steps[0] = { 105, 50, 82, 65, 118, 45, 90, 58, 100, 48, 86, 70, 115, 52, 78, 60 };
        p.seq.steps[1] = { 64, 79, 89, 100, 89, 79, 64, 89, 64, 79, 100, 112, 89, 79, 74, 64 };
        p.seq.steps[2] = { 50, 62, 74, 86, 98, 82, 70, 58, 64, 78, 92, -2, 64, 64, 64, 64 };
        p.seq.steps[3] = { 35, 90, 45, 85, 55, 75, 40, 95, 50, 80, 60, 70, 30, 96, 64, 64 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.42f, -0.82f };
        p.delays[1] = { 184.0f, ClockDiv::EighthTriplet, 0.24f, 0.80f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter, 0.22f, 0.10f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.36f;
        p.masterSpace = 0.35f;
        bank.push_back({ "GJ 02 - Tel Aviv Dusk Arp", "Sequence", "Airy Prophet VS pluck arpeggio with dotted-8th stereo echoes", p });
    }

    //--------------------------------------------------------------------------
    // 03. GJ 03 - Esperanza Pulse (Deep Evolving 4-Track Sequence)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.osc1Shape = AnalogShape::Pulse; p.osc1PW = 0.28f; p.osc1Level = 0.80f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = -12.0f; p.osc2Level = 0.58f;
        p.osc3Wave = 26.0f; p.osc3Level = 0.42f; // VS Resonant
        p.osc4Wave = 16.0f; p.osc4Level = 0.26f; // VS Sub + 5th
        p.fm4to3 = 0.16f;

        p.filterCutoff = 380.0f; p.filterRes = 0.48f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.48f; p.filterSplit = 0.18f;
        p.fEnvAttack = 0.006f; p.fEnvDecay = 0.34f; p.fEnvSustain = 0.18f; p.fEnvRelease = 0.50f;
        p.aEnvAttack = 0.005f; p.aEnvDecay = 0.40f; p.aEnvSustain = 0.72f; p.aEnvRelease = 0.60f;
        p.hpfCutoff = 48.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.07f, ClockDiv::Free, 0.28f, ModDest::Osc1PW, false };
        p.lfos[1] = { LfoShape::Triangle, 0.11f, ClockDiv::Free, 0.25f, ModDest::FM4to3, false };

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.06f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::Osc3Shape, ModDest::FilterSplit, ModDest::DelayLevel };
        p.seq.trackAmount = { 0.62f, 0.35f, 0.45f, 0.35f };
        p.seq.steps[0] = { 120, 44, 52, 98, 38, 86, 46, 114, 42, 76, 94, 40, 108, 56, 84, 48 };
        p.seq.steps[1] = { 30, 50, 70, 95, 110, 80, 60, 40, 88, -2, 64, 64, 64, 64, 64, 64 }; // 9-step polymeter!
        p.seq.steps[2] = { 24, 64, 104, 64, 40, 88, 64, -2, 64, 64, 64, 64, 64, 64, 64, 64 };  // 7-step polymeter!
        p.seq.steps[3] = { 48, 55, 64, 90, 50, 60, 110, 55, 48, 72, 64, 102, 52, 66, 80, 58 };

        p.fbFreq = 164.0f; p.fbLevel = 0.14f;
        p.distortion = 0.16f;
        p.delayFeedback1 = 0.40f; p.delayFeedback2 = 0.30f;
        p.masterSpace = 0.28f;
        bank.push_back({ "GJ 03 - Esperanza Pulse", "Sequence", "Deep 16/9/7 polymetric groove with FM & stereo filter split", p });
    }

    //--------------------------------------------------------------------------
    // 04. GJ 04 - Midnight Acidic Groove
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.22f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.92f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.22f; p.osc2Freq = 0.0f; p.osc2Fine = 9.0f; p.osc2Level = 0.65f;
        p.osc3Wave = 31.0f; p.osc3Level = 0.38f; p.osc3BitGrit = 0.25f; // VS Acid Formant

        p.filterCutoff = 320.0f; p.filterRes = 0.68f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.62f; p.filterSplit = 0.12f; p.filterAudioMod = 0.14f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.24f; p.fEnvSustain = 0.10f; p.fEnvRelease = 0.22f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.28f; p.aEnvSustain = 0.65f; p.aEnvRelease = 0.24f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.12f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::Distortion, ModDest::FilterRes };
        p.seq.trackAmount = { 0.58f, 0.42f, 0.28f, 0.24f };
        p.seq.steps[0] = { 124, 34, 62, 110, 40, 88, 126, 36, 94, 48, 118, 52, 34, 102, 78, 44 };
        p.seq.steps[1] = { 64, 64, 72, 64, 64, 82, 64, 64, 76, 64, 90, 64, 64, 72, 56, 64 };
        p.seq.steps[2] = { 96, 40, 50, 88, 45, 70, 110, 42, 64, 52, 104, 48, 44, 86, 60, 50 };
        p.seq.steps[3] = { 80, 54, 64, 92, 50, 76, 104, 58, 70, 60, 96, 54, -2, 64, 64, 64 };

        p.fbFreq = 130.0f; p.fbLevel = 0.18f; p.fbGrunge = true;
        p.distortion = 0.34f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.32f, -0.65f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.24f,  0.65f };
        p.delayFeedback1 = 0.38f; p.delayFeedback2 = 0.34f;
        p.masterSpace = 0.16f;
        bank.push_back({ "GJ 04 - Midnight Acidic Groove", "Sequence", "Liquid 2-pole Curtis resonant acid sequence with grunge feedback", p });
    }

    //--------------------------------------------------------------------------
    // 05. GJ 05 - Hypnotic Sub-Sequence
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Level = 0.90f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = -12.0f; p.osc2Fine = 4.0f; p.osc2Level = 0.85f;
        p.osc3Wave = 17.0f; p.osc3Freq = 0.0f; p.osc3Level = 0.30f; // VS Digital Bass

        p.filterCutoff = 220.0f; p.filterRes = 0.28f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.44f; p.filterSplit = 0.04f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.19f; p.fEnvSustain = 0.08f; p.fEnvRelease = 0.18f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.24f; p.aEnvSustain = 0.72f; p.aEnvRelease = 0.18f;
        p.hpfCutoff = 28.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.10f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::Osc3Level, ModDest::HPFCutoff, ModDest::Off };
        p.seq.trackAmount = { 0.45f, 0.35f, 0.18f, 0.0f };
        p.seq.steps[0] = { 96, 40, 74, 88, 36, 82, 104, 44, 78, 38, 92, 62, 42, 86, 68, 52 };
        p.seq.steps[1] = { 80, 48, 64, 96, 40, 72, 108, 48, 64, 52, 88, 60, 44, 76, 64, 50 };
        p.seq.steps[2] = { 64, 64, 72, 64, 64, 64, 80, 64, 64, 64, 76, 64, 64, 64, 86, 64 };

        p.delays[0].level = 0.10f; p.delays[1].level = 0.08f; p.delays[2].level = 0.0f;
        p.delayFeedback1 = 0.18f; p.delayFeedback2 = 0.28f;
        p.distortion = 0.18f; p.masterSpace = 0.06f;
        bank.push_back({ "GJ 05 - Hypnotic Sub-Sequence", "Sequence", "Dark rolling progressive house sub-bassline sequence", p });
    }

    //--------------------------------------------------------------------------
    // 06. GJ 06 - Shimmering VS Pluck Seq
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.55f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Level = 0.35f; p.osc2Freq = 12.0f;
        p.osc3Wave = 27.0f; p.osc3Level = 0.72f; p.osc3BitGrit = 0.22f; // VS Crystalline
        p.osc4Wave = 20.0f; p.osc4Freq = 7.0f; p.osc4Level = 0.45f; // VS FM Bell +5th
        p.fm4to3 = 0.18f;

        p.filterCutoff = 1100.0f; p.filterRes = 0.26f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.45f; p.filterSplit = 0.30f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.28f; p.fEnvSustain = 0.08f; p.fEnvRelease = 0.65f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.32f; p.aEnvSustain = 0.42f; p.aEnvRelease = 0.75f;
        p.hpfCutoff = 140.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::Osc3Shape, ModDest::Pan, ModDest::FM4to3 };
        p.seq.trackAmount = { 0.40f, 0.38f, 0.65f, 0.25f };
        p.seq.steps[0] = { 108, 60, 88, 52, 116, 48, 96, 68, 102, 56, 84, 62, 120, 50, 92, 64 };
        p.seq.steps[1] = { 44, 58, 74, 92, 104, 86, 68, 52, 78, 98, -2, 64, 64, 64, 64, 64 };
        p.seq.steps[2] = { 24, 104, 40, 88, 28, 100, 48, 80, 32, 96, 44, 84, 20, 108, 52, 76 };
        p.seq.steps[3] = { 54, 70, 92, 60, 80, 106, 58, -2, 64, 64, 64, 64, 64, 64, 64, 64 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.46f, -0.85f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.36f,  0.85f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.24f,  0.00f };
        p.delayFeedback1 = 0.48f; p.delayFeedback2 = 0.40f;
        p.masterSpace = 0.42f;
        bank.push_back({ "GJ 06 - Shimmering VS Pluck Seq", "Sequence", "Crystalline Prophet VS harmonics dancing across 3 stereo delays", p });
    }

    //--------------------------------------------------------------------------
    // 07. GJ 07 - Bedrock Deep Analog Bass
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.08f;
        p.oscSlop = 0.18f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Fine = -3.0f; p.osc1Level = 0.92f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2Freq = -12.0f; p.osc2Fine = 4.0f; p.osc2PW = 0.44f; p.osc2Level = 0.80f;
        p.osc3Wave = 0.0f; p.osc3Freq = -12.0f; p.osc3Level = 0.42f; // Pure sub reinforcement

        p.filterCutoff = 165.0f; p.filterRes = 0.24f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.56f; p.filterKeyTrack = 0.42f; p.filterSplit = 0.03f; p.filterVelAmt = 0.45f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.28f; p.fEnvSustain = 0.14f; p.fEnvRelease = 0.20f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.35f; p.aEnvSustain = 0.82f; p.aEnvRelease = 0.18f;
        p.hpfCutoff = 24.0f;

        p.delays[0].level = 0.0f; p.delays[1].level = 0.0f; p.delays[2].level = 0.0f;
        p.distortion = 0.22f; p.masterSpace = 0.0f;
        bank.push_back({ "GJ 07 - Bedrock Deep Analog Bass", "Bass", "Punchy warm CEM3396 dual-DCO progressive house sub bass", p });
    }

    //--------------------------------------------------------------------------
    // 08. GJ 08 - Progressive Moogy Pluck
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.oscSlop = 0.26f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -6.0f; p.osc1Level = 0.86f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 6.0f; p.osc2Level = 0.84f;
        p.osc3Wave = 19.0f; p.osc3Level = 0.24f; // Subtle woody VS Marimba transient

        p.filterCutoff = 260.0f; p.filterRes = 0.32f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.64f; p.filterKeyTrack = 0.58f; p.filterSplit = 0.10f; p.filterVelAmt = 0.55f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.24f; p.fEnvSustain = 0.05f; p.fEnvRelease = 0.28f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.30f; p.aEnvSustain = 0.12f; p.aEnvRelease = 0.32f;
        p.hpfCutoff = 42.0f;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.32f, -0.72f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.20f,  0.72f };
        p.delays[2].level = 0.10f;
        p.delayFeedback1 = 0.36f; p.delayFeedback2 = 0.28f;
        p.distortion = 0.14f; p.masterSpace = 0.22f;
        bank.push_back({ "GJ 08 - Progressive Moogy Pluck", "Bass", "Classic snappy progressive bass/chord pluck with Curtis warmth", p });
    }

    //--------------------------------------------------------------------------
    // 09. GJ 09 - Reese Hybrid Growl
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Unison4;
        p.unisonDetune = 0.38f;
        p.voiceSpread = 0.55f;
        p.glide = 0.26f;
        p.oscSlop = 0.32f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Fine = -14.0f; p.osc1Level = 0.85f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = -12.0f; p.osc2Fine = 14.0f; p.osc2Level = 0.85f;
        p.osc3Wave = 21.0f; p.osc3Freq = -12.0f; p.osc3Level = 0.38f; p.osc3BitGrit = 0.28f; // VS FM Growl
        p.osc4Wave = 29.0f; p.osc4Freq = 0.0f; p.osc4Level = 0.24f; // VS Dark Drone

        p.filterCutoff = 520.0f; p.filterRes = 0.36f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.25f; p.filterSplit = 0.24f;
        p.fEnvAttack = 0.18f; p.fEnvDecay = 1.2f; p.fEnvSustain = 0.45f; p.fEnvRelease = 0.70f;
        p.aEnvAttack = 0.04f; p.aEnvDecay = 0.8f; p.aEnvSustain = 0.88f; p.aEnvRelease = 0.65f;

        p.lfos[0] = { LfoShape::Triangle, 0.22f, ClockDiv::Free, 0.24f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.17f, ClockDiv::Free, 0.30f, ModDest::FilterSplit, false };

        p.fbFreq = 73.0f; p.fbLevel = 0.16f;
        p.distortion = 0.32f;
        p.delays[0].level = 0.14f; p.delays[1].level = 0.14f; p.delays[2].level = 0.0f;
        p.masterSpace = 0.18f;
        bank.push_back({ "GJ 09 - Reese Hybrid Growl", "Bass", "Wide 4-voice Unison analog/VS Reese bass with moving filter split", p });
    }

    //--------------------------------------------------------------------------
    // 10. GJ 10 - Dubby Sub-Chord Bass
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Freq = -12.0f; p.osc1Level = 0.85f;
        p.osc2Shape = AnalogShape::SawTri; p.osc2Freq = 0.0f; p.osc2Level = 0.55f;
        p.osc3Wave = 16.0f; p.osc3Freq = 0.0f; p.osc3Level = 0.68f; p.osc3BitGrit = 0.22f; // VS Sub + 5th
        p.osc4Wave = 2.0f; p.osc4Freq = 7.0f; p.osc4Level = 0.32f; // VS Organ fifth

        p.filterCutoff = 340.0f; p.filterRes = 0.34f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.42f; p.filterSplit = 0.16f;
        p.fEnvAttack = 0.008f; p.fEnvDecay = 0.45f; p.fEnvSustain = 0.18f; p.fEnvRelease = 0.60f;
        p.aEnvAttack = 0.006f; p.aEnvDecay = 0.50f; p.aEnvSustain = 0.68f; p.aEnvRelease = 0.65f;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.34f, -0.75f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.75f };
        p.delayFeedback1 = 0.40f; p.delayFeedback2 = 0.38f;
        p.distortion = 0.12f; p.masterSpace = 0.26f;
        bank.push_back({ "GJ 10 - Dubby Sub-Chord Bass", "Bass", "Dark filtered fifth-stack organ/sub hybrid for underground grooves", p });
    }

    //--------------------------------------------------------------------------
    // 11. GJ 11 - The Trees & The Sea Pad (Signature Guy J Evolving Pad!)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.68f;
        p.oscSlop = 0.42f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -9.0f; p.osc1Level = 0.65f;
        p.osc2Shape = AnalogShape::SawTri; p.osc2Fine = 9.0f; p.osc2Level = 0.62f;
        p.osc3Wave = 5.0f; p.osc3Fine = -5.0f; p.osc3Level = 0.68f; p.osc3BitGrit = 0.16f; // VS Choir
        p.osc4Wave = 7.0f; p.osc4Freq = 12.0f; p.osc4Fine = 6.0f; p.osc4Level = 0.46f; // VS Strings +1 oct

        p.filterCutoff = 850.0f; p.filterRes = 0.26f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.34f; p.filterSplit = 0.32f; p.filterKeyTrack = 0.60f;
        p.fEnvAttack = 1.60f; p.fEnvDecay = 2.80f; p.fEnvSustain = 0.55f; p.fEnvRelease = 3.20f;
        p.aEnvAttack = 1.25f; p.aEnvDecay = 2.00f; p.aEnvSustain = 0.86f; p.aEnvRelease = 3.40f;
        p.hpfCutoff = 95.0f;

        p.env3Delay = 0.8f; p.env3Attack = 2.5f; p.env3Decay = 3.5f; p.env3Sustain = 0.6f; p.env3Release = 2.5f;
        p.env3Amount = 0.28f; p.env3Dest = ModDest::Osc3Shape;

        p.lfos[0] = { LfoShape::Triangle, 0.08f, ClockDiv::Free, 0.26f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.11f, ClockDiv::Free, 0.38f, ModDest::FilterSplit, false };
        p.lfos[2] = { LfoShape::Triangle, 0.06f, ClockDiv::Free, 0.22f, ModDest::Osc4Shape, false };
        p.lfos[3] = { LfoShape::Triangle, 0.15f, ClockDiv::Free, 0.05f, ModDest::OscAllPitch, false }; // Tape drift

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.38f, -0.82f };
        p.delays[1] = { 491.0f, ClockDiv::Quarter,   0.32f,  0.82f };
        p.delays[2] = { 736.0f, ClockDiv::Half,      0.22f,  0.00f };
        p.delayFeedback1 = 0.46f; p.delayFeedback2 = 0.38f;
        p.masterSpace = 0.62f;
        bank.push_back({ "GJ 11 - The Trees & The Sea Pad", "Pad", "Lush wide evolving analog + VS choir pad with breathing stereo filter split", p });
    }

    //--------------------------------------------------------------------------
    // 12. GJ 12 - 1000 Words Horizon
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.60f;
        p.oscSlop = 0.35f;
        p.osc1Shape = AnalogShape::Pulse; p.osc1PW = 0.38f; p.osc1Level = 0.62f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = 12.0f; p.osc2Level = 0.45f;
        p.osc3Wave = 28.0f; p.osc3Level = 0.70f; // VS Warm Pad
        p.osc4Wave = 15.0f; p.osc4Freq = 0.0f; p.osc4Fine = 8.0f; p.osc4Level = 0.34f; // VS Fifth Stack

        p.filterCutoff = 1150.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.28f; p.filterSplit = 0.25f;
        p.fEnvAttack = 1.10f; p.fEnvDecay = 2.40f; p.fEnvSustain = 0.60f; p.fEnvRelease = 2.80f;
        p.aEnvAttack = 0.85f; p.aEnvDecay = 1.60f; p.aEnvSustain = 0.85f; p.aEnvRelease = 3.00f;
        p.hpfCutoff = 85.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.14f, ClockDiv::Free, 0.32f, ModDest::Osc1PW, false };
        p.lfos[1] = { LfoShape::Triangle, 0.07f, ClockDiv::Free, 0.24f, ModDest::FilterCutoff, false };
        p.lfos[2] = { LfoShape::Triangle, 0.09f, ClockDiv::Free, 0.20f, ModDest::Osc3Shape, false };

        p.fbFreq = 220.0f; p.fbLevel = 0.14f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.75f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.28f,  0.75f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.32f;
        p.masterSpace = 0.58f;
        bank.push_back({ "GJ 12 - 1000 Words Horizon", "Pad", "Warm emotional progressive horizon pad with delicate tuned feedback halo", p });
    }

    //--------------------------------------------------------------------------
    // 13. GJ 13 - Sunrise Afterhours Drone
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.voiceSpread = 0.72f;
        p.oscSlop = 0.55f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Level = 0.65f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.24f; p.osc2Freq = 7.0f; p.osc2Level = 0.42f;
        p.osc3Wave = 29.0f; p.osc3Level = 0.72f; p.osc3BitGrit = 0.32f; // VS Dark Drone
        p.osc4Wave = 24.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.38f; // VS Air Breath
        p.fm4to3 = 0.14f;
        p.noiseLevel = 0.08f;

        p.filterCutoff = 540.0f; p.filterRes = 0.42f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.22f; p.filterSplit = 0.40f;
        p.fEnvAttack = 2.40f; p.fEnvDecay = 4.00f; p.fEnvSustain = 0.65f; p.fEnvRelease = 4.20f;
        p.aEnvAttack = 2.00f; p.aEnvDecay = 3.00f; p.aEnvSustain = 0.90f; p.aEnvRelease = 4.50f;
        p.hpfCutoff = 60.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.05f, ClockDiv::Free, 0.36f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.08f, ClockDiv::Free, 0.45f, ModDest::FilterSplit, false };
        p.lfos[2] = { LfoShape::Triangle, 0.06f, ClockDiv::Free, 0.32f, ModDest::Osc3Shape, false };
        p.lfos[3] = { LfoShape::Random,   0.18f, ClockDiv::Free, 0.14f, ModDest::FM4to3, false };

        p.fbFreq = 110.0f; p.fbLevel = 0.24f;
        p.outputHack = 0.10f;
        p.delays[0] = { 491.0f, ClockDiv::Quarter,   0.40f, -0.80f };
        p.delays[1] = { 736.0f, ClockDiv::Half,      0.34f,  0.80f };
        p.delayFeedback1 = 0.54f; p.delayFeedback2 = 0.42f;
        p.masterSpace = 0.68f;
        bank.push_back({ "GJ 13 - Sunrise Afterhours Drone", "Pad", "Deep hypnotic evolving drone with 4 free LFOs & subtle Output Hack grit", p });
    }

    //--------------------------------------------------------------------------
    // 14. GJ 14 - Melancholic Analog Strings
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly12;
        p.voiceSpread = 0.52f;
        p.oscSlop = 0.46f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -10.0f; p.osc1Level = 0.82f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 11.0f; p.osc2Level = 0.80f;
        p.osc3Wave = 7.0f; p.osc3Fine = -4.0f; p.osc3Level = 0.42f; // VS Strings

        p.filterCutoff = 1650.0f; p.filterRes = 0.16f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.24f; p.filterSplit = 0.18f; p.filterKeyTrack = 0.68f;
        p.fEnvAttack = 0.90f; p.fEnvDecay = 2.00f; p.fEnvSustain = 0.72f; p.fEnvRelease = 2.40f;
        p.aEnvAttack = 0.65f; p.aEnvDecay = 1.50f; p.aEnvSustain = 0.88f; p.aEnvRelease = 2.60f;
        p.hpfCutoff = 110.0f;

        p.lfos[0] = { LfoShape::Triangle, 4.4f, ClockDiv::Free, 0.025f, ModDest::OscAllPitch, false };
        p.lfos[1] = { LfoShape::Triangle, 0.12f, ClockDiv::Free, 0.18f, ModDest::FilterSplit, false };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.28f, -0.70f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.24f,  0.70f };
        p.delayFeedback1 = 0.34f; p.delayFeedback2 = 0.24f;
        p.masterSpace = 0.56f;
        bank.push_back({ "GJ 14 - Melancholic Analog Strings", "Pad", "Classic Sequential-style velvety detuned strings with organic Osc Slop", p });
    }

    //--------------------------------------------------------------------------
    // 15. GJ 15 - Glacial VS Choir Wash
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.75f;
        p.oscSlop = 0.30f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.40f;
        p.osc2Level = 0.0f;
        p.osc3Wave = 3.0f; p.osc3Fine = -6.0f; p.osc3Level = 0.82f; p.osc3BitGrit = 0.20f; // VS Vocal Ah
        p.osc4Wave = 27.0f; p.osc4Freq = 12.0f; p.osc4Fine = 7.0f; p.osc4Level = 0.58f; // VS Crystalline

        p.filterCutoff = 2200.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.20f; p.filterSplit = 0.36f;
        p.fEnvAttack = 1.40f; p.fEnvDecay = 2.60f; p.fEnvSustain = 0.65f; p.fEnvRelease = 3.50f;
        p.aEnvAttack = 1.15f; p.aEnvDecay = 2.00f; p.aEnvSustain = 0.86f; p.aEnvRelease = 3.80f;
        p.hpfCutoff = 160.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.09f, ClockDiv::Free, 0.28f, ModDest::Osc3Shape, false }; // Morphs Ah->Oo->Choir!
        p.lfos[1] = { LfoShape::Triangle, 0.13f, ClockDiv::Free, 0.30f, ModDest::FilterSplit, false };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.44f, -0.88f };
        p.delays[1] = { 491.0f, ClockDiv::Quarter,   0.38f,  0.88f };
        p.delays[2] = { 245.0f, ClockDiv::Eighth,    0.20f,  0.00f };
        p.delayFeedback1 = 0.50f; p.delayFeedback2 = 0.44f;
        p.masterSpace = 0.72f;
        bank.push_back({ "GJ 15 - Glacial VS Choir Wash", "Pad", "Prophet VS vocal & crystalline wavetable wash for breakdowns", p });
    }

    //--------------------------------------------------------------------------
    // 16. GJ 16 - Emotional Progressive Lead
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.18f;
        p.oscSlop = 0.28f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -5.0f; p.osc1Level = 0.88f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.35f; p.osc2Fine = 6.0f; p.osc2Level = 0.72f;
        p.osc3Wave = 8.0f; p.osc3Freq = 12.0f; p.osc3Level = 0.26f; // Airy VS Flute octave

        p.filterCutoff = 920.0f; p.filterRes = 0.34f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.48f; p.filterKeyTrack = 0.75f; p.filterSplit = 0.14f; p.filterVelAmt = 0.50f;
        p.fEnvAttack = 0.014f; p.fEnvDecay = 0.65f; p.fEnvSustain = 0.42f; p.fEnvRelease = 0.60f;
        p.aEnvAttack = 0.010f; p.aEnvDecay = 0.50f; p.aEnvSustain = 0.85f; p.aEnvRelease = 0.65f;
        p.hpfCutoff = 110.0f;

        p.lfos[0] = { LfoShape::Triangle, 5.2f, ClockDiv::Free, 0.0f, ModDest::Off, false };
        p.modSlots[0] = { ModSource::ModWheel, 0.38f, ModDest::FilterCutoff };
        p.modSlots[1] = { ModSource::Aftertouch, 0.08f, ModDest::OscAllPitch };
        p.modSlots[2] = { ModSource::LFO1, 0.03f, ModDest::OscAllPitch };
        p.modSlots[3] = { ModSource::Velocity, 0.25f, ModDest::Osc2PW };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.42f, -0.76f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.30f,  0.76f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.18f,  0.00f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.34f;
        p.distortion = 0.14f; p.masterSpace = 0.36f;
        bank.push_back({ "GJ 16 - Emotional Progressive Lead", "Lead", "Singing legato lead with Curtis resonance, glide & lush stereo echoes", p });
    }

    //--------------------------------------------------------------------------
    // 17. GJ 17 - Nostalgic Poly Brass Lead
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.44f;
        p.oscSlop = 0.48f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -8.0f; p.osc1Level = 0.86f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 8.0f; p.osc2Level = 0.84f;
        p.osc3Wave = 6.0f; p.osc3Level = 0.34f; // VS Brass

        p.filterCutoff = 680.0f; p.filterRes = 0.26f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.56f; p.filterKeyTrack = 0.65f; p.filterSplit = 0.16f;
        p.fEnvAttack = 0.045f; p.fEnvDecay = 0.72f; p.fEnvSustain = 0.48f; p.fEnvRelease = 0.85f;
        p.aEnvAttack = 0.025f; p.aEnvDecay = 0.60f; p.aEnvSustain = 0.84f; p.aEnvRelease = 0.90f;
        p.hpfCutoff = 80.0f;

        // Subtle vintage brass pitch bloom via Env 3
        p.env3Attack = 0.004f; p.env3Decay = 0.09f; p.env3Sustain = 0.0f; p.env3Release = 0.1f;
        p.env3Amount = 0.045f; p.env3Dest = ModDest::OscAllPitch;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.34f, -0.72f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.72f };
        p.delayFeedback1 = 0.36f; p.delayFeedback2 = 0.28f;
        p.distortion = 0.10f; p.masterSpace = 0.38f;
        bank.push_back({ "GJ 17 - Nostalgic Poly Brass Lead", "Lead", "Warm Prophet-heritage polyphonic brass lead with analog pitch bloom", p });
    }

    //--------------------------------------------------------------------------
    // 18. GJ 18 - FM Bell Melodic Hook
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.50f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.62f;
        p.osc2Level = 0.0f;
        p.osc3Wave = 1.0f; p.osc3Level = 0.78f; p.osc3BitGrit = 0.16f; // VS Bell
        p.osc4Wave = 20.0f; p.osc4Freq = 12.0f; p.osc4Fine = 5.0f; p.osc4Level = 0.42f;
        p.fm4to3 = 0.30f;

        p.filterCutoff = 1800.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.42f; p.filterSplit = 0.22f; p.filterVelAmt = 0.55f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.75f; p.fEnvSustain = 0.18f; p.fEnvRelease = 1.40f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 1.10f; p.aEnvSustain = 0.28f; p.aEnvRelease = 1.60f;
        p.hpfCutoff = 130.0f;

        // Env 3 decays the FM brightness for glassy bell transient!
        p.env3Attack = 0.001f; p.env3Decay = 0.38f; p.env3Sustain = 0.05f; p.env3Release = 0.4f;
        p.env3Amount = 0.45f; p.env3Dest = ModDest::FM4to3;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.44f, -0.82f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.32f,  0.82f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.20f,  0.00f };
        p.delayFeedback1 = 0.46f; p.delayFeedback2 = 0.38f;
        p.masterSpace = 0.48f;
        bank.push_back({ "GJ 18 - FM Bell Melodic Hook", "Lead", "Delicate Osc 3/4 linear FM bell hook over warm analog triangle body", p });
    }

    //--------------------------------------------------------------------------
    // 19. GJ 19 - Acidic Resonance Lead
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.24f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.85f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = 7.0f; p.osc2Level = 0.72f; p.osc2Sync = true;
        p.osc3Wave = 25.0f; p.osc3Level = 0.30f; // VS Sync Sweep

        p.filterCutoff = 760.0f; p.filterRes = 0.62f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.58f; p.filterKeyTrack = 0.70f; p.filterAudioMod = 0.12f;
        p.fEnvAttack = 0.006f; p.fEnvDecay = 0.42f; p.fEnvSustain = 0.30f; p.fEnvRelease = 0.45f;
        p.aEnvAttack = 0.004f; p.aEnvDecay = 0.45f; p.aEnvSustain = 0.82f; p.aEnvRelease = 0.45f;

        // Env 3 sweeps synced Osc 2 pitch for aggressive DSI sync bite!
        p.env3Attack = 0.01f; p.env3Decay = 0.55f; p.env3Sustain = 0.15f; p.env3Release = 0.35f;
        p.env3Amount = 0.65f; p.env3Dest = ModDest::Osc2Pitch;

        p.distortion = 0.28f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.38f, -0.75f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.28f,  0.75f };
        p.delayFeedback1 = 0.42f; p.delayFeedback2 = 0.34f;
        p.masterSpace = 0.26f;
        bank.push_back({ "GJ 19 - Acidic Resonance Lead", "Lead", "Expressive hard-sync Osc 2 + high-resonance Curtis 4-pole lead", p });
    }

    //--------------------------------------------------------------------------
    // 20. GJ 20 - Lost Dub Minor Stab (Signature Progressive Dub Chord!)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.48f;
        p.oscSlop = 0.34f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -7.0f; p.osc1Level = 0.80f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.36f; p.osc2Fine = 7.0f; p.osc2Level = 0.72f;
        p.osc3Wave = 2.0f; p.osc3Level = 0.48f; p.osc3BitGrit = 0.24f; // VS Organ
        p.osc4Wave = 15.0f; p.osc4Level = 0.28f; // VS Fifth Stack

        p.filterCutoff = 320.0f; p.filterRes = 0.42f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.62f; p.filterSplit = 0.24f; p.filterVelAmt = 0.55f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.28f; p.fEnvSustain = 0.06f; p.fEnvRelease = 0.35f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.32f; p.aEnvSustain = 0.08f; p.aEnvRelease = 0.38f;
        p.hpfCutoff = 135.0f; p.hpfMode = HpfMode::PostDelay;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.58f, -0.86f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.42f,  0.86f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.32f,  0.00f };
        p.delayFeedback1 = 0.52f; p.delayFeedback2 = 0.56f; // Huge dubby HPF cross-feedback!
        p.distortion = 0.18f; p.masterSpace = 0.40f;
        bank.push_back({ "GJ 20 - Lost Dub Minor Stab", "Stab / FX", "Classic dub/progressive chord stab drenched in 3-tap cross-feedback delay", p });
    }

    //--------------------------------------------------------------------------
    // 21. GJ 21 - Crystalline Metallic Perc
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.osc1Level = 0.0f; p.osc2Level = 0.0f;
        p.osc3Wave = 10.0f; p.osc3Level = 0.70f; p.osc3BitGrit = 0.35f; // VS Metallic
        p.osc4Wave = 9.0f; p.osc4Freq = 19.0f; p.osc4Level = 0.55f; // VS Glass +19st
        p.fm4to3 = 0.42f;
        p.ringMod34 = 0.55f;
        p.noiseLevel = 0.14f;

        p.filterCutoff = 1400.0f; p.filterRes = 0.52f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.48f; p.filterSplit = 0.38f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.16f; p.fEnvSustain = 0.0f; p.fEnvRelease = 0.22f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.18f; p.aEnvSustain = 0.0f; p.aEnvRelease = 0.25f;
        p.hpfCutoff = 320.0f;

        p.fbFreq = 440.0f; p.fbLevel = 0.44f; p.fbGrunge = true;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.48f, -0.90f };
        p.delays[1] = { 184.0f, ClockDiv::EighthTriplet, 0.38f, 0.90f };
        p.delayFeedback1 = 0.48f; p.delayFeedback2 = 0.45f;
        p.masterSpace = 0.36f;
        bank.push_back({ "GJ 21 - Crystalline Metallic Perc", "Stab / FX", "Psychedelic tuned-feedback + ring-mod Prophet VS percussive top hit", p });
    }

    //--------------------------------------------------------------------------
    // 22. GJ 22 - Dark Underground Chord
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.52f;
        p.oscSlop = 0.40f;
        p.osc1Shape = AnalogShape::SawTri; p.osc1Level = 0.72f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.30f; p.osc2Level = 0.58f;
        p.osc3Wave = 2.0f; p.osc3Level = 0.64f; p.osc3BitGrit = 0.48f; // Gritty 12-bit VS Organ
        p.osc4Wave = 29.0f; p.osc4Freq = -12.0f; p.osc4Level = 0.30f;

        p.filterCutoff = 540.0f; p.filterRes = 0.34f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.38f; p.filterSplit = 0.24f;
        p.fEnvAttack = 0.025f; p.fEnvDecay = 0.90f; p.fEnvSustain = 0.28f; p.fEnvRelease = 1.20f;
        p.aEnvAttack = 0.018f; p.aEnvDecay = 0.85f; p.aEnvSustain = 0.65f; p.aEnvRelease = 1.40f;
        p.hpfCutoff = 120.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.24f, ClockDiv::Free, 0.26f, ModDest::HPFCutoff, false };
        p.outputHack = 0.18f;
        p.distortion = 0.20f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.42f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.32f,  0.78f };
        p.delayFeedback1 = 0.46f; p.delayFeedback2 = 0.42f;
        p.masterSpace = 0.44f;
        bank.push_back({ "GJ 22 - Dark Underground Chord", "Stab / FX", "Smoky 12-bit hacked VS organ & analog saw chord with HPF motion", p });
    }

    //--------------------------------------------------------------------------
    // 23. GJ 23 - Psychedelic Feedback Swell
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.voiceSpread = 0.70f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.55f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2Sync = true; p.osc2Freq = 12.0f; p.osc2Level = 0.48f;
        p.osc3Wave = 25.0f; p.osc3Level = 0.55f;
        p.osc4Wave = 10.0f; p.osc4Level = 0.45f;
        p.ringMod34 = 0.35f;
        p.noiseLevel = 0.22f;

        p.filterCutoff = 420.0f; p.filterRes = 0.82f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.65f; p.filterSplit = 0.45f; p.filterAudioMod = 0.24f;
        p.fEnvAttack = 3.20f; p.fEnvDecay = 2.50f; p.fEnvSustain = 0.72f; p.fEnvRelease = 3.50f;
        p.aEnvAttack = 2.20f; p.aEnvDecay = 2.00f; p.aEnvSustain = 0.85f; p.aEnvRelease = 3.80f;
        p.hpfCutoff = 140.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.28f, ClockDiv::Free, 0.35f, ModDest::FeedbackFreq, false };
        p.lfos[1] = { LfoShape::Saw,      0.16f, ClockDiv::Free, 0.42f, ModDest::FilterSplit, false };

        p.fbFreq = 185.0f; p.fbLevel = 0.58f; p.fbGrunge = true;
        p.distortion = 0.26f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.52f, -0.88f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.46f,  0.88f };
        p.delayFeedback1 = 0.60f; p.delayFeedback2 = 0.52f;
        p.masterSpace = 0.65f;
        bank.push_back({ "GJ 23 - Psychedelic Feedback Swell", "Stab / FX", "Resonant Curtis + Tuned Feedback riser/swell for peak-time breakdowns", p });
    }

    //--------------------------------------------------------------------------
    // 24. GJ 24 - Init Poly Evolver
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = 0.0f; p.osc1Level = 0.85f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 5.0f; p.osc2Level = 0.0f;
        p.osc3Level = 0.0f; p.osc4Level = 0.0f;
        p.filterCutoff = 8500.0f; p.filterRes = 0.0f; p.filterEnvAmt = 0.0f; p.filterSplit = 0.0f;
        p.oscSlop = 0.10f;
        p.delays[0].level = 0.0f; p.delays[1].level = 0.0f; p.delays[2].level = 0.0f;
        p.distortion = 0.0f; p.masterSpace = 0.0f;
        bank.push_back({ "GJ 24 - Init Poly Evolver", "Init", "Clean initialized Poly Evolver patch ready for sound design", p });
    }

    //--------------------------------------------------------------------------
    // 25. GJ 25 - Lamur Hypnotic Arp (Signature Rolling Progressive Arp)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.oscSlop = 0.28f;
        p.osc1Shape = AnalogShape::SawTri; p.osc1Fine = -5.0f; p.osc1Level = 0.80f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.36f; p.osc2Fine = 5.0f; p.osc2Level = 0.62f;
        p.osc3Wave = 8.0f; p.osc3Freq = 12.0f; p.osc3Level = 0.42f; // VS Flute +1 oct
        p.osc4Wave = 1.0f; p.osc4Freq = 12.0f; p.osc4Fine = -4.0f; p.osc4Level = 0.24f; // VS Bell

        p.filterCutoff = 540.0f; p.filterRes = 0.36f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.54f; p.filterSplit = 0.20f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.25f; p.fEnvSustain = 0.12f; p.fEnvRelease = 0.45f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.30f; p.aEnvSustain = 0.58f; p.aEnvRelease = 0.55f;
        p.hpfCutoff = 75.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.10f, ClockDiv::Free, 0.24f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.14f, ClockDiv::Free, 0.22f, ModDest::Osc2PW, false };

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.09f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::FilterSplit, ModDest::Pan };
        p.seq.trackAmount = { 0.50f, 0.45f, 0.32f, 0.48f };
        p.seq.steps[0] = { 112, 48, 86, 62, 118, 44, 92, 68, 108, 46, 98, 56, 120, 52, 84, 60 };
        p.seq.steps[1] = { 64, 74, 84, 94, 84, 74, 64, 84, 64, 74, 94, 104, 84, 74, 70, 64 };
        p.seq.steps[2] = { 36, 92, 50, 80, 32, 96, 64, 86, 40, 88, 54, -2, 64, 64, 64, 64 }; // 11-step polymeter
        p.seq.steps[3] = { 34, 94, 48, 82, 28, 100, 60, 74, 38, 90, 52, 78, 30, 98, 58, 72 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.44f, -0.82f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.30f,  0.82f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.18f,  0.00f };
        p.delayFeedback1 = 0.45f; p.delayFeedback2 = 0.36f;
        p.distortion = 0.12f; p.masterSpace = 0.32f;
        bank.push_back({ "GJ 25 - Lamur Hypnotic Arp", "Sequence", "Warm rolling 16/11 progressive arp with VS flute shimmer & dotted-8th echoes", p });
    }

    //--------------------------------------------------------------------------
    // 26. GJ 26 - Armadillo Polyrhythm (16/11/7 Tel Aviv Warehouse Groove)
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.oscSlop = 0.32f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.84f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.26f; p.osc2Freq = -12.0f; p.osc2Level = 0.60f;
        p.osc3Wave = 26.0f; p.osc3Level = 0.46f; p.osc3BitGrit = 0.24f; // VS Resonant
        p.osc4Wave = 15.0f; p.osc4Freq = 7.0f; p.osc4Level = 0.26f; // VS Fifth Stack

        p.filterCutoff = 390.0f; p.filterRes = 0.48f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.56f; p.filterSplit = 0.22f;
        p.fEnvAttack = 0.003f; p.fEnvDecay = 0.28f; p.fEnvSustain = 0.14f; p.fEnvRelease = 0.38f;
        p.aEnvAttack = 0.003f; p.aEnvDecay = 0.32f; p.aEnvSustain = 0.68f; p.aEnvRelease = 0.42f;
        p.hpfCutoff = 52.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.11f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::Osc3Shape, ModDest::FilterRes, ModDest::Pan };
        p.seq.trackAmount = { 0.64f, 0.42f, 0.34f, 0.56f };
        p.seq.steps[0] = { 122, 38, 66, 102, 42, 88, 48, 118, 36, 94, 58, 108, 44, 82, 112, 50 };
        p.seq.steps[1] = { 28, 48, 72, 96, 114, 88, 62, 44, 78, 104, 56, -2, 64, 64, 64, 64 }; // 11-step morph
        p.seq.steps[2] = { 50, 76, 98, 64, 46, 88, 108, -2, 64, 64, 64, 64, 64, 64, 64, 64 };  // 7-step res
        p.seq.steps[3] = { 24, 102, 42, 86, 30, 96, 54, 74, 28, 100, 46, 82, 34, 92, 58, 70 };

        p.fbFreq = 146.0f; p.fbLevel = 0.18f;
        p.distortion = 0.18f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.38f, -0.80f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.28f,  0.80f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.36f;
        p.masterSpace = 0.24f;
        bank.push_back({ "GJ 26 - Armadillo Polyrhythm", "Sequence", "Hypnotic 16/11/7 polymetric cutoff, wavetable morph & stereo warehouse groove", p });
    }

    //--------------------------------------------------------------------------
    // 27. GJ 27 - Heliscope Modular Seq
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.72f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = 7.0f; p.osc2Sync = true; p.osc2Level = 0.55f;
        p.osc3Wave = 20.0f; p.osc3Level = 0.48f; p.osc3BitGrit = 0.22f; // VS FM Bell
        p.osc4Wave = 10.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.30f; // VS Metallic
        p.fm4to3 = 0.24f;

        p.filterCutoff = 620.0f; p.filterRes = 0.44f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.52f; p.filterSplit = 0.28f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.20f; p.fEnvSustain = 0.08f; p.fEnvRelease = 0.35f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.24f; p.aEnvSustain = 0.44f; p.aEnvRelease = 0.40f;
        p.hpfCutoff = 110.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::Osc2Pitch, ModDest::FM4to3, ModDest::Pan };
        p.seq.trackAmount = { 0.50f, 0.36f, 0.38f, 0.60f };
        p.seq.steps[0] = { 116, 52, 84, 100, 44, 92, 122, 48, 88, 56, 110, 62, 46, 98, 76, 58 };
        p.seq.steps[1] = { 64, 72, 86, 64, 94, 68, 78, 64, 102, 70, 82, 64, 90, -2, 64, 64 };
        p.seq.steps[2] = { 44, 68, 92, 58, 104, 52, 78, 112, 48, -2, 64, 64, 64, 64, 64, 64 };
        p.seq.steps[3] = { 26, 102, 44, 84, 22, 106, 50, 78, 30, 98, 42, 86, 24, 104, 56, 72 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.46f, -0.86f };
        p.delays[1] = { 184.0f, ClockDiv::EighthTriplet, 0.30f, 0.86f };
        p.delayFeedback1 = 0.46f; p.delayFeedback2 = 0.40f;
        p.masterSpace = 0.30f;
        bank.push_back({ "GJ 27 - Heliscope Modular Seq", "Sequence", "Hard-sync Osc 2 & metallic FM pluck modular sequence with ping-pong echoes", p });
    }

    //--------------------------------------------------------------------------
    // 28. GJ 28 - Small Alarms Pulse
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.14f;
        p.osc1Shape = AnalogShape::Pulse; p.osc1PW = 0.34f; p.osc1Level = 0.88f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 7.0f; p.osc2Level = 0.72f;
        p.osc3Wave = 18.0f; p.osc3Level = 0.34f; // VS Clavinet bite

        p.filterCutoff = 350.0f; p.filterRes = 0.56f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.58f; p.filterSplit = 0.14f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.22f; p.fEnvSustain = 0.10f; p.fEnvRelease = 0.28f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.26f; p.aEnvSustain = 0.62f; p.aEnvRelease = 0.30f;
        p.hpfCutoff = 65.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.12f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::Osc1PW, ModDest::DelayLevel };
        p.seq.trackAmount = { 0.56f, 0.32f, 0.35f, 0.30f };
        p.seq.steps[0] = { 120, 42, 68, 108, 38, 86, 116, 44, 92, 40, 112, 58, 36, 104, 74, 48 };
        p.seq.steps[1] = { 64, 64, 64, 78, 64, 64, 88, 64, 64, 74, 64, 88, 64, 64, 70, 64 };
        p.seq.steps[2] = { 40, 56, 72, 92, 108, 88, 68, 48, 36, 62, 84, 102, 78, 54, 44, 66 };
        p.seq.steps[3] = { 50, 52, 60, 96, 52, 58, 108, 50, 54, 66, 92, 56, 48, 82, 104, 58 };

        p.distortion = 0.24f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.74f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.74f };
        p.delayFeedback1 = 0.40f; p.delayFeedback2 = 0.35f;
        p.masterSpace = 0.22f;
        bank.push_back({ "GJ 28 - Small Alarms Pulse", "Sequence", "Resonant 2-pole Curtis mid-bass sequence with PWM movement & dub sends", p });
    }

    //--------------------------------------------------------------------------
    // 29. GJ 29 - Sudbeat Night Driver
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.06f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Level = 0.92f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = 0.0f; p.osc2Fine = 8.0f; p.osc2Level = 0.58f;
        p.osc3Wave = 14.0f; p.osc3Freq = -12.0f; p.osc3Level = 0.34f; // VS Octave Saw

        p.filterCutoff = 260.0f; p.filterRes = 0.34f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.54f; p.filterSplit = 0.08f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.18f; p.fEnvSustain = 0.08f; p.fEnvRelease = 0.20f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.22f; p.aEnvSustain = 0.68f; p.aEnvRelease = 0.18f;
        p.hpfCutoff = 32.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.swing = 0.08f;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::Distortion, ModDest::Off };
        p.seq.trackAmount = { 0.48f, 0.50f, 0.22f, 0.0f };
        p.seq.steps[0] = { 104, 48, 80, 96, 44, 86, 112, 52, 92, 46, 102, 70, 48, 94, 78, 56 };
        // Driving progressive octave-jump pattern (64 = 0, 127 = +6 semis at 0.5 -> +12 at 1.0, subtle 5th/octave jumps)
        p.seq.steps[1] = { 64, 64, 96, 64, 64, 64, 96, 64, 64, 78, 96, 64, 64, 64, 84, 64 };
        p.seq.steps[2] = { 90, 50, 70, 88, 48, 76, 104, 52, 82, 54, 96, 62, 50, 84, 72, 58 };

        p.distortion = 0.24f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.20f, -0.68f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.16f,  0.68f };
        p.delayFeedback1 = 0.28f; p.delayFeedback2 = 0.34f;
        p.masterSpace = 0.10f;
        bank.push_back({ "GJ 29 - Sudbeat Night Driver", "Sequence", "Dark driving progressive house octave-jump analog bassline sequence", p });
    }

    //--------------------------------------------------------------------------
    // 30. GJ 30 - Dandelion Shimmer Arp
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.62f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.52f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = 12.0f; p.osc2Fine = 6.0f; p.osc2Level = 0.38f;
        p.osc3Wave = 1.0f; p.osc3Level = 0.68f; // VS Bell
        p.osc4Wave = 19.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.44f; // VS Marimba +1 oct

        p.filterCutoff = 1400.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.42f; p.filterSplit = 0.32f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.30f; p.fEnvSustain = 0.10f; p.fEnvRelease = 0.75f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.36f; p.aEnvSustain = 0.38f; p.aEnvRelease = 0.85f;
        p.hpfCutoff = 160.0f;

        p.seq.triggerMode = SeqTriggerMode::KeyReset;
        p.seq.clockDiv = ClockDiv::Sixteenth;
        p.seq.trackDest = { ModDest::FilterCutoff, ModDest::OscAllPitch, ModDest::Pan, ModDest::Osc3Shape };
        p.seq.trackAmount = { 0.36f, 0.55f, 0.62f, 0.20f };
        p.seq.steps[0] = { 100, 62, 86, 74, 114, 58, 92, 68, 106, 60, 88, 72, 118, 64, 96, 70 };
        p.seq.steps[1] = { 64, 78, 90, 102, 114, 102, 90, 78, 64, 90, 102, 120, 102, 90, 78, 72 };
        p.seq.steps[2] = { 28, 100, 44, 84, 32, 96, 52, 76, 24, 104, 48, 80, 36, 92, 58, 70 };
        p.seq.steps[3] = { 54, 66, 78, 90, 78, 66, 54, -2, 64, 64, 64, 64, 64, 64, 64, 64 };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.48f, -0.86f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.36f,  0.86f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.26f,  0.00f };
        p.delayFeedback1 = 0.48f; p.delayFeedback2 = 0.42f;
        p.masterSpace = 0.52f;
        bank.push_back({ "GJ 30 - Dandelion Shimmer Arp", "Sequence", "Delicate VS bell & marimba upper-register arpeggio for emotional builds", p });
    }

    //--------------------------------------------------------------------------
    // 31. GJ 31 - Mirage Rolling Sub
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.05f;
        p.oscSlop = 0.12f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Freq = -12.0f; p.osc1Level = 0.96f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = -12.0f; p.osc2Fine = 3.0f; p.osc2Level = 0.52f;
        p.osc3Wave = 0.0f; p.osc3Freq = -12.0f; p.osc3Level = 0.48f; // Pure sub sine

        p.filterCutoff = 145.0f; p.filterRes = 0.20f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.46f; p.filterKeyTrack = 0.35f; p.filterSplit = 0.0f; p.filterVelAmt = 0.40f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.22f; p.fEnvSustain = 0.12f; p.fEnvRelease = 0.16f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.30f; p.aEnvSustain = 0.86f; p.aEnvRelease = 0.15f;
        p.hpfCutoff = 24.0f;

        p.delays[0].level = 0.0f; p.delays[1].level = 0.0f; p.delays[2].level = 0.0f;
        p.distortion = 0.18f; p.masterSpace = 0.0f;
        bank.push_back({ "GJ 31 - Mirage Rolling Sub", "Bass", "Ultra-clean chest-hitting progressive house sub bass with warm Curtis punch", p });
    }

    //--------------------------------------------------------------------------
    // 32. GJ 32 - Lost & Found Warm Pluck
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.42f;
        p.oscSlop = 0.30f;
        p.osc1Shape = AnalogShape::SawTri; p.osc1Fine = -7.0f; p.osc1Level = 0.86f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.40f; p.osc2Fine = 7.0f; p.osc2Level = 0.74f;
        p.osc3Wave = 28.0f; p.osc3Level = 0.32f; // VS Warm Pad body

        p.filterCutoff = 220.0f; p.filterRes = 0.30f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.60f; p.filterKeyTrack = 0.62f; p.filterSplit = 0.14f; p.filterVelAmt = 0.58f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.26f; p.fEnvSustain = 0.06f; p.fEnvRelease = 0.34f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.32f; p.aEnvSustain = 0.14f; p.aEnvRelease = 0.38f;
        p.hpfCutoff = 50.0f;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.40f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.78f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.14f,  0.00f };
        p.delayFeedback1 = 0.42f; p.delayFeedback2 = 0.34f;
        p.distortion = 0.12f; p.masterSpace = 0.28f;
        bank.push_back({ "GJ 32 - Lost & Found Warm Pluck", "Bass", "Round emotional progressive chord/bass pluck with snappy Curtis decay & echoes", p });
    }

    //--------------------------------------------------------------------------
    // 33. GJ 33 - Memento Deep Mid-Bass
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.14f;
        p.oscSlop = 0.24f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Fine = -8.0f; p.osc1Level = 0.88f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = 0.0f; p.osc2Fine = 8.0f; p.osc2Level = 0.68f;
        p.osc3Wave = 17.0f; p.osc3Freq = -12.0f; p.osc3Level = 0.52f; p.osc3BitGrit = 0.24f; // VS Digital Bass

        p.filterCutoff = 320.0f; p.filterRes = 0.38f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.44f; p.filterSplit = 0.18f;
        p.fEnvAttack = 0.008f; p.fEnvDecay = 0.42f; p.fEnvSustain = 0.24f; p.fEnvRelease = 0.32f;
        p.aEnvAttack = 0.004f; p.aEnvDecay = 0.48f; p.aEnvSustain = 0.82f; p.aEnvRelease = 0.28f;
        p.hpfCutoff = 35.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.20f, ClockDiv::Free, 0.26f, ModDest::FilterSplit, false };
        p.distortion = 0.28f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.16f, -0.72f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.14f,  0.72f };
        p.delayFeedback1 = 0.24f; p.delayFeedback2 = 0.30f;
        p.masterSpace = 0.12f;
        bank.push_back({ "GJ 33 - Memento Deep Mid-Bass", "Bass", "Growly hybrid analog saw + VS digital bass with breathing stereo filter split", p });
    }

    //--------------------------------------------------------------------------
    // 34. GJ 34 - Cordoba Underground Sub
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.10f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Freq = -12.0f; p.osc1Level = 0.92f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2Freq = -12.0f; p.osc2PW = 0.38f; p.osc2Level = 0.56f;
        p.osc3Wave = 16.0f; p.osc3Freq = 0.0f; p.osc3Level = 0.42f; // VS Sub + 5th harmonic warmth

        p.filterCutoff = 195.0f; p.filterRes = 0.28f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.38f; p.filterSplit = 0.06f;
        p.fEnvAttack = 0.004f; p.fEnvDecay = 0.34f; p.fEnvSustain = 0.18f; p.fEnvRelease = 0.24f;
        p.aEnvAttack = 0.003f; p.aEnvDecay = 0.40f; p.aEnvSustain = 0.84f; p.aEnvRelease = 0.22f;
        p.hpfCutoff = 26.0f;

        p.fbFreq = 65.0f; p.fbLevel = 0.10f;
        p.distortion = 0.16f;
        p.delays[0].level = 0.08f; p.delays[1].level = 0.06f; p.delays[2].level = 0.0f;
        p.masterSpace = 0.05f;
        bank.push_back({ "GJ 34 - Cordoba Underground Sub", "Bass", "Deep South American progressive sub-bass with subtle fifth-stack overtones", p });
    }

    //--------------------------------------------------------------------------
    // 35. GJ 35 - Woody Analog Marimba Bass
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Freq = -12.0f; p.osc1Level = 0.82f;
        p.osc2Shape = AnalogShape::SawTri; p.osc2Fine = 5.0f; p.osc2Level = 0.42f;
        p.osc3Wave = 19.0f; p.osc3Level = 0.72f; // VS Marimba woody knock
        p.osc4Wave = 2.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.20f; // VS Organ subtle top

        p.filterCutoff = 290.0f; p.filterRes = 0.30f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.56f; p.filterSplit = 0.12f; p.filterVelAmt = 0.60f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.18f; p.fEnvSustain = 0.04f; p.fEnvRelease = 0.24f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.24f; p.aEnvSustain = 0.08f; p.aEnvRelease = 0.28f;
        p.hpfCutoff = 38.0f;

        p.distortion = 0.14f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.26f, -0.70f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.18f,  0.70f };
        p.delayFeedback1 = 0.32f; p.delayFeedback2 = 0.30f;
        p.masterSpace = 0.18f;
        bank.push_back({ "GJ 35 - Woody Analog Marimba Bass", "Bass", "Organic percussive progressive pluck bass blending triangle DCO & VS Marimba", p });
    }

    //--------------------------------------------------------------------------
    // 36. GJ 36 - Drifting Memory Pad
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.74f;
        p.oscSlop = 0.48f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -10.0f; p.osc1Level = 0.62f;
        p.osc2Shape = AnalogShape::SawTri; p.osc2Fine = 10.0f; p.osc2Level = 0.60f;
        p.osc3Wave = 3.0f; p.osc3Fine = -6.0f; p.osc3Level = 0.68f; p.osc3BitGrit = 0.18f; // VS Vocal Ah
        p.osc4Wave = 5.0f; p.osc4Freq = 12.0f; p.osc4Fine = 7.0f; p.osc4Level = 0.52f; // VS Choir +1 oct

        p.filterCutoff = 920.0f; p.filterRes = 0.24f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.30f; p.filterSplit = 0.38f; p.filterKeyTrack = 0.62f;
        p.fEnvAttack = 1.80f; p.fEnvDecay = 3.20f; p.fEnvSustain = 0.58f; p.fEnvRelease = 3.80f;
        p.aEnvAttack = 1.40f; p.aEnvDecay = 2.40f; p.aEnvSustain = 0.88f; p.aEnvRelease = 4.00f;
        p.hpfCutoff = 110.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.07f, ClockDiv::Free, 0.28f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.11f, ClockDiv::Free, 0.40f, ModDest::FilterSplit, false };
        p.lfos[2] = { LfoShape::Triangle, 0.05f, ClockDiv::Free, 0.26f, ModDest::Osc3Shape, false };
        p.lfos[3] = { LfoShape::Triangle, 0.13f, ClockDiv::Free, 0.04f, ModDest::OscAllPitch, false };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.42f, -0.86f };
        p.delays[1] = { 491.0f, ClockDiv::Quarter,   0.36f,  0.86f };
        p.delays[2] = { 736.0f, ClockDiv::Half,      0.24f,  0.00f };
        p.delayFeedback1 = 0.48f; p.delayFeedback2 = 0.42f;
        p.masterSpace = 0.70f;
        bank.push_back({ "GJ 36 - Drifting Memory Pad", "Pad", "Lush emotional breakdown pad morphing VS vocal & choir waves in wide stereo", p });
    }

    //--------------------------------------------------------------------------
    // 37. GJ 37 - Last Standing Horizon
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.64f;
        p.oscSlop = 0.38f;
        p.osc1Shape = AnalogShape::Pulse; p.osc1PW = 0.34f; p.osc1Fine = -7.0f; p.osc1Level = 0.68f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 8.0f; p.osc2Level = 0.60f;
        p.osc3Wave = 28.0f; p.osc3Level = 0.62f; // VS Warm Pad
        p.osc4Wave = 7.0f; p.osc4Freq = 7.0f; p.osc4Level = 0.30f; // VS Strings +5th

        p.filterCutoff = 1280.0f; p.filterRes = 0.22f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.26f; p.filterSplit = 0.28f;
        p.fEnvAttack = 1.20f; p.fEnvDecay = 2.60f; p.fEnvSustain = 0.64f; p.fEnvRelease = 3.20f;
        p.aEnvAttack = 0.90f; p.aEnvDecay = 1.80f; p.aEnvSustain = 0.86f; p.aEnvRelease = 3.40f;
        p.hpfCutoff = 95.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.16f, ClockDiv::Free, 0.30f, ModDest::Osc1PW, false };
        p.lfos[1] = { LfoShape::Triangle, 0.08f, ClockDiv::Free, 0.22f, ModDest::FilterCutoff, false };

        p.fbFreq = 196.0f; p.fbLevel = 0.16f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.38f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.30f,  0.78f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.36f;
        p.masterSpace = 0.64f;
        bank.push_back({ "GJ 37 - Last Standing Horizon", "Pad", "Warm melancholic sunset pad with airy 2-pole Curtis & tuned feedback halo", p });
    }

    //--------------------------------------------------------------------------
    // 38. GJ 38 - Early Morning Mist
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.78f;
        p.oscSlop = 0.32f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.36f;
        p.osc2Level = 0.0f;
        p.osc3Wave = 24.0f; p.osc3Fine = -5.0f; p.osc3Level = 0.78f; // VS Air Breath
        p.osc4Wave = 27.0f; p.osc4Freq = 12.0f; p.osc4Fine = 6.0f; p.osc4Level = 0.62f; // VS Crystalline
        p.noiseLevel = 0.06f;

        p.filterCutoff = 2600.0f; p.filterRes = 0.24f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.18f; p.filterSplit = 0.42f;
        p.fEnvAttack = 1.60f; p.fEnvDecay = 3.00f; p.fEnvSustain = 0.68f; p.fEnvRelease = 4.00f;
        p.aEnvAttack = 1.30f; p.aEnvDecay = 2.20f; p.aEnvSustain = 0.85f; p.aEnvRelease = 4.20f;
        p.hpfCutoff = 260.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.09f, ClockDiv::Free, 0.30f, ModDest::Osc3Shape, false };
        p.lfos[1] = { LfoShape::Triangle, 0.12f, ClockDiv::Free, 0.36f, ModDest::FilterSplit, false };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.48f, -0.90f };
        p.delays[1] = { 491.0f, ClockDiv::Quarter,   0.42f,  0.90f };
        p.delays[2] = { 736.0f, ClockDiv::Half,      0.28f,  0.00f };
        p.delayFeedback1 = 0.54f; p.delayFeedback2 = 0.48f;
        p.masterSpace = 0.76f;
        bank.push_back({ "GJ 38 - Early Morning Mist", "Pad", "High-passed ambient morning wash with VS air breath, crystal shimmer & dub space", p });
    }

    //--------------------------------------------------------------------------
    // 39. GJ 39 - Nirvana Analog Choir
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.66f;
        p.oscSlop = 0.44f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -8.0f; p.osc1Level = 0.58f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = 12.0f; p.osc2Fine = 8.0f; p.osc2Level = 0.46f;
        p.osc3Wave = 5.0f; p.osc3Level = 0.80f; p.osc3BitGrit = 0.16f; // VS Choir
        p.osc4Wave = 4.0f; p.osc4Fine = 5.0f; p.osc4Level = 0.52f; // VS Vocal Oo

        p.filterCutoff = 1100.0f; p.filterRes = 0.26f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.32f; p.filterSplit = 0.30f;
        p.fEnvAttack = 1.40f; p.fEnvDecay = 2.80f; p.fEnvSustain = 0.62f; p.fEnvRelease = 3.20f;
        p.aEnvAttack = 1.10f; p.aEnvDecay = 2.00f; p.aEnvSustain = 0.88f; p.aEnvRelease = 3.50f;
        p.hpfCutoff = 120.0f;

        p.env3Delay = 0.5f; p.env3Attack = 2.2f; p.env3Decay = 3.0f; p.env3Sustain = 0.5f; p.env3Release = 2.4f;
        p.env3Amount = 0.26f; p.env3Dest = ModDest::Osc3Shape;

        p.lfos[0] = { LfoShape::Triangle, 0.11f, ClockDiv::Free, 0.26f, ModDest::FilterSplit, false };
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.82f };
        p.delays[1] = { 491.0f, ClockDiv::Quarter,   0.32f,  0.82f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.36f;
        p.masterSpace = 0.66f;
        bank.push_back({ "GJ 39 - Nirvana Analog Choir", "Pad", "Velvety hybrid choir/string bed with slow Env 3 formant morph & Osc Slop", p });
    }

    //--------------------------------------------------------------------------
    // 40. GJ 40 - Deep Sea Sub-Pad
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.voiceSpread = 0.58f;
        p.oscSlop = 0.40f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Freq = -12.0f; p.osc1Fine = -7.0f; p.osc1Level = 0.72f;
        p.osc2Shape = AnalogShape::Triangle; p.osc2Freq = -12.0f; p.osc2Fine = 7.0f; p.osc2Level = 0.68f;
        p.osc3Wave = 29.0f; p.osc3Level = 0.70f; // VS Dark Drone
        p.osc4Wave = 16.0f; p.osc4Level = 0.38f; // VS Sub + 5th

        p.filterCutoff = 320.0f; p.filterRes = 0.36f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.24f; p.filterSplit = 0.34f;
        p.fEnvAttack = 2.00f; p.fEnvDecay = 3.50f; p.fEnvSustain = 0.55f; p.fEnvRelease = 3.60f;
        p.aEnvAttack = 1.60f; p.aEnvDecay = 2.50f; p.aEnvSustain = 0.90f; p.aEnvRelease = 3.80f;
        p.hpfCutoff = 45.0f;

        p.lfos[0] = { LfoShape::Triangle, 0.06f, ClockDiv::Free, 0.32f, ModDest::FilterCutoff, false };
        p.lfos[1] = { LfoShape::Triangle, 0.09f, ClockDiv::Free, 0.38f, ModDest::FilterSplit, false };

        p.fbFreq = 82.0f; p.fbLevel = 0.20f;
        p.distortion = 0.14f;
        p.delays[0] = { 491.0f, ClockDiv::Quarter, 0.32f, -0.78f };
        p.delays[1] = { 736.0f, ClockDiv::Half,    0.28f,  0.78f };
        p.delayFeedback1 = 0.46f; p.delayFeedback2 = 0.40f;
        p.masterSpace = 0.58f;
        bank.push_back({ "GJ 40 - Deep Sea Sub-Pad", "Pad", "Brooding low-mid progressive tension bed for long 32-bar DJ transitions", p });
    }

    //--------------------------------------------------------------------------
    // 41. GJ 41 - August Melodic Lead
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.22f;
        p.oscSlop = 0.26f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -6.0f; p.osc1Level = 0.88f;
        p.osc2Shape = AnalogShape::SawTri; p.osc2Fine = 6.0f; p.osc2Level = 0.78f;
        p.osc3Wave = 28.0f; p.osc3Freq = 12.0f; p.osc3Level = 0.32f; // Warm octave shimmer

        p.filterCutoff = 1050.0f; p.filterRes = 0.32f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.46f; p.filterKeyTrack = 0.78f; p.filterSplit = 0.18f; p.filterVelAmt = 0.52f;
        p.fEnvAttack = 0.018f; p.fEnvDecay = 0.75f; p.fEnvSustain = 0.48f; p.fEnvRelease = 0.75f;
        p.aEnvAttack = 0.012f; p.aEnvDecay = 0.55f; p.aEnvSustain = 0.88f; p.aEnvRelease = 0.80f;
        p.hpfCutoff = 125.0f;

        p.lfos[0] = { LfoShape::Triangle, 5.4f, ClockDiv::Free, 0.03f, ModDest::OscAllPitch, false };
        p.modSlots[0] = { ModSource::ModWheel, 0.42f, ModDest::FilterCutoff };
        p.modSlots[1] = { ModSource::Aftertouch, 0.09f, ModDest::OscAllPitch };

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.46f, -0.80f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.34f,  0.80f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.22f,  0.00f };
        p.delayFeedback1 = 0.48f; p.delayFeedback2 = 0.38f;
        p.distortion = 0.12f; p.masterSpace = 0.44f;
        bank.push_back({ "GJ 41 - August Melodic Lead", "Lead", "Soaring emotional progressive lead with silky glide, vibrato & wide echo bloom", p });
    }

    //--------------------------------------------------------------------------
    // 42. GJ 42 - Save Me Poly Keys
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly12;
        p.voiceSpread = 0.52f;
        p.oscSlop = 0.42f;
        p.osc1Shape = AnalogShape::SawTri; p.osc1Fine = -6.0f; p.osc1Level = 0.74f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.42f; p.osc2Fine = 6.0f; p.osc2Level = 0.62f;
        p.osc3Wave = 1.0f; p.osc3Level = 0.46f; p.osc3BitGrit = 0.24f; // 12-bit VS Bell attack

        p.filterCutoff = 760.0f; p.filterRes = 0.24f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.52f; p.filterKeyTrack = 0.65f; p.filterSplit = 0.18f; p.filterVelAmt = 0.60f;
        p.fEnvAttack = 0.003f; p.fEnvDecay = 0.68f; p.fEnvSustain = 0.26f; p.fEnvRelease = 1.10f;
        p.aEnvAttack = 0.004f; p.aEnvDecay = 0.90f; p.aEnvSustain = 0.46f; p.aEnvRelease = 1.25f;
        p.hpfCutoff = 95.0f;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.76f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.28f,  0.76f };
        p.delayFeedback1 = 0.40f; p.delayFeedback2 = 0.32f;
        p.distortion = 0.08f; p.masterSpace = 0.42f;
        bank.push_back({ "GJ 42 - Save Me Poly Keys", "Lead", "Warm nostalgic Sequential poly keys with glassy 12-bit VS bell transient", p });
    }

    //--------------------------------------------------------------------------
    // 43. GJ 43 - Geko Liquid Acid Hook
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::MonoLegato;
        p.glide = 0.24f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.92f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.20f; p.osc2Fine = 8.0f; p.osc2Level = 0.68f;
        p.osc3Wave = 31.0f; p.osc3Level = 0.44f; // VS Acid Formant

        p.filterCutoff = 440.0f; p.filterRes = 0.76f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.66f; p.filterKeyTrack = 0.68f; p.filterAudioMod = 0.18f; p.filterSplit = 0.12f;
        p.fEnvAttack = 0.003f; p.fEnvDecay = 0.32f; p.fEnvSustain = 0.16f; p.fEnvRelease = 0.32f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.38f; p.aEnvSustain = 0.78f; p.aEnvRelease = 0.34f;
        p.hpfCutoff = 70.0f;

        p.distortion = 0.36f;
        p.fbFreq = 165.0f; p.fbLevel = 0.14f; p.fbGrunge = true;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.38f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.28f,  0.78f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.38f;
        p.masterSpace = 0.22f;
        bank.push_back({ "GJ 43 - Geko Liquid Acid Hook", "Lead", "Squelchy high-resonance Curtis 4-pole acid lead with audio-rate FM & drive", p });
    }

    //--------------------------------------------------------------------------
    // 44. GJ 44 - High Euphoric Synth Lead
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Unison4;
        p.unisonDetune = 0.28f;
        p.voiceSpread = 0.66f;
        p.glide = 0.12f;
        p.oscSlop = 0.30f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -9.0f; p.osc1Level = 0.88f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Fine = 9.0f; p.osc2Level = 0.86f;
        p.osc3Wave = 14.0f; p.osc3Freq = 12.0f; p.osc3Level = 0.42f; // VS Octave Saw

        p.filterCutoff = 1450.0f; p.filterRes = 0.28f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.48f; p.filterKeyTrack = 0.72f; p.filterSplit = 0.22f;
        p.fEnvAttack = 0.012f; p.fEnvDecay = 0.62f; p.fEnvSustain = 0.56f; p.fEnvRelease = 0.75f;
        p.aEnvAttack = 0.008f; p.aEnvDecay = 0.50f; p.aEnvSustain = 0.88f; p.aEnvRelease = 0.80f;
        p.hpfCutoff = 135.0f;

        p.distortion = 0.18f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.42f, -0.84f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.32f,  0.84f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.20f,  0.00f };
        p.delayFeedback1 = 0.44f; p.delayFeedback2 = 0.36f;
        p.masterSpace = 0.46f;
        bank.push_back({ "GJ 44 - High Euphoric Synth Lead", "Lead", "Wide 4-voice Unison peak-time progressive anthem lead with huge stereo spread", p });
    }

    //--------------------------------------------------------------------------
    // 45. GJ 45 - Velvet Glass Rhodes
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly12;
        p.voiceSpread = 0.48f;
        p.oscSlop = 0.24f;
        p.osc1Shape = AnalogShape::Triangle; p.osc1Level = 0.76f;
        p.osc2Level = 0.0f;
        p.osc3Wave = 20.0f; p.osc3Level = 0.56f; p.osc3BitGrit = 0.14f; // VS FM Bell tine
        p.osc4Wave = 9.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.30f; // VS Glass overtone
        p.fm4to3 = 0.22f;

        p.filterCutoff = 1350.0f; p.filterRes = 0.18f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.42f; p.filterKeyTrack = 0.60f; p.filterSplit = 0.20f; p.filterVelAmt = 0.65f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.85f; p.fEnvSustain = 0.20f; p.fEnvRelease = 1.30f;
        p.aEnvAttack = 0.003f; p.aEnvDecay = 1.35f; p.aEnvSustain = 0.32f; p.aEnvRelease = 1.50f;
        p.hpfCutoff = 100.0f;

        p.env3Attack = 0.001f; p.env3Decay = 0.26f; p.env3Sustain = 0.0f; p.env3Release = 0.3f;
        p.env3Amount = 0.36f; p.env3Dest = ModDest::FM4to3;

        p.lfos[0] = { LfoShape::Triangle, 3.2f, ClockDiv::Free, 0.22f, ModDest::Pan, false }; // Classic Rhodes autopan!
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.36f, -0.78f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.26f,  0.78f };
        p.delayFeedback1 = 0.38f; p.delayFeedback2 = 0.32f;
        p.masterSpace = 0.52f;
        bank.push_back({ "GJ 45 - Velvet Glass Rhodes", "Lead", "Dreamy FM/VS electric piano keys with stereo autopan & dotted-8th echoes", p });
    }

    //--------------------------------------------------------------------------
    // 46. GJ 46 - Veko Dub Echo Chord
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly8;
        p.voiceSpread = 0.54f;
        p.oscSlop = 0.36f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Fine = -8.0f; p.osc1Level = 0.78f;
        p.osc2Shape = AnalogShape::Pulse; p.osc2PW = 0.30f; p.osc2Fine = 8.0f; p.osc2Level = 0.70f;
        p.osc3Wave = 15.0f; p.osc3Level = 0.54f; p.osc3BitGrit = 0.30f; // VS Fifth Stack
        p.osc4Wave = 2.0f; p.osc4Level = 0.34f; // VS Organ

        p.filterCutoff = 280.0f; p.filterRes = 0.48f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.64f; p.filterSplit = 0.28f; p.filterVelAmt = 0.58f;
        p.fEnvAttack = 0.002f; p.fEnvDecay = 0.24f; p.fEnvSustain = 0.04f; p.fEnvRelease = 0.32f;
        p.aEnvAttack = 0.002f; p.aEnvDecay = 0.28f; p.aEnvSustain = 0.06f; p.aEnvRelease = 0.36f;
        p.hpfCutoff = 165.0f; p.hpfMode = HpfMode::PostDelay;

        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.62f, -0.88f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.48f,  0.88f };
        p.delays[2] = { 491.0f, ClockDiv::Quarter,   0.36f,  0.00f };
        p.delayFeedback1 = 0.56f; p.delayFeedback2 = 0.62f; // Lush swirling dub echoes
        p.distortion = 0.22f; p.masterSpace = 0.44f;
        bank.push_back({ "GJ 46 - Veko Dub Echo Chord", "Stab / FX", "Punchy underground minor-9th dub chord drenched in cross-feedback stereo delay", p });
    }

    //--------------------------------------------------------------------------
    // 47. GJ 47 - Mod Tuned Resonator Hit
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.osc1Shape = AnalogShape::Pulse; p.osc1PW = 0.18f; p.osc1Level = 0.45f;
        p.osc2Level = 0.0f;
        p.osc3Wave = 10.0f; p.osc3Level = 0.72f; p.osc3BitGrit = 0.34f; // VS Metallic
        p.osc4Wave = 25.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.52f; // VS Sync Sweep
        p.fm4to3 = 0.34f;
        p.ringMod34 = 0.42f;
        p.noiseLevel = 0.18f;

        p.filterCutoff = 1200.0f; p.filterRes = 0.58f; p.filterPoles = FilterPoles::TwoPole12dB;
        p.filterEnvAmt = 0.52f; p.filterSplit = 0.36f;
        p.fEnvAttack = 0.001f; p.fEnvDecay = 0.18f; p.fEnvSustain = 0.0f; p.fEnvRelease = 0.26f;
        p.aEnvAttack = 0.001f; p.aEnvDecay = 0.20f; p.aEnvSustain = 0.0f; p.aEnvRelease = 0.28f;
        p.hpfCutoff = 260.0f;

        p.fbFreq = 329.6f; p.fbLevel = 0.62f; p.fbGrunge = true; // Iconic Evolver tuned comb!
        p.outputHack = 0.14f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.50f, -0.88f };
        p.delays[1] = { 184.0f, ClockDiv::EighthTriplet, 0.40f, 0.88f };
        p.delayFeedback1 = 0.52f; p.delayFeedback2 = 0.48f;
        p.masterSpace = 0.40f;
        bank.push_back({ "GJ 47 - Mod Tuned Resonator Hit", "Stab / FX", "Psychedelic Evolver tuned-feedback + grunge metallic stab with stereo tail", p });
    }

    //--------------------------------------------------------------------------
    // 48. GJ 48 - Breakdown Tension Riser
    //--------------------------------------------------------------------------
    {
        auto p = makeBase();
        p.polyMode = PolyMode::Poly4PEK;
        p.voiceSpread = 0.76f;
        p.osc1Shape = AnalogShape::Saw; p.osc1Level = 0.52f;
        p.osc2Shape = AnalogShape::Saw; p.osc2Freq = 7.0f; p.osc2Sync = true; p.osc2Level = 0.48f;
        p.osc3Wave = 24.0f; p.osc3Level = 0.62f; // VS Air Breath
        p.osc4Wave = 27.0f; p.osc4Freq = 12.0f; p.osc4Level = 0.48f;
        p.noiseLevel = 0.32f;

        p.filterCutoff = 300.0f; p.filterRes = 0.86f; p.filterPoles = FilterPoles::FourPole24dB;
        p.filterEnvAmt = 0.72f; p.filterSplit = 0.48f; p.filterAudioMod = 0.20f;
        p.fEnvAttack = 4.20f; p.fEnvDecay = 2.50f; p.fEnvSustain = 0.85f; p.fEnvRelease = 3.80f;
        p.aEnvAttack = 2.80f; p.aEnvDecay = 2.00f; p.aEnvSustain = 0.90f; p.aEnvRelease = 4.00f;
        p.hpfCutoff = 180.0f;

        p.env3Attack = 4.50f; p.env3Decay = 2.0f; p.env3Sustain = 1.0f; p.env3Release = 2.5f;
        p.env3Amount = 0.55f; p.env3Dest = ModDest::Osc2Pitch;

        p.lfos[0] = { LfoShape::Triangle, 0.22f, ClockDiv::Free, 0.38f, ModDest::FilterSplit, false };
        p.lfos[1] = { LfoShape::Saw,      0.18f, ClockDiv::Free, 0.32f, ModDest::FeedbackFreq, false };

        p.fbFreq = 220.0f; p.fbLevel = 0.54f; p.fbGrunge = true;
        p.distortion = 0.24f;
        p.delays[0] = { 368.0f, ClockDiv::Dotted8th, 0.54f, -0.90f };
        p.delays[1] = { 245.0f, ClockDiv::Eighth,    0.48f,  0.90f };
        p.delayFeedback1 = 0.62f; p.delayFeedback2 = 0.56f;
        p.masterSpace = 0.72f;
        bank.push_back({ "GJ 48 - Breakdown Tension Riser", "Stab / FX", "Self-oscillating Curtis + synced Osc 2 + noise sweep for epic progressive drops", p });
    }

    return bank;
}

} // namespace evolver
