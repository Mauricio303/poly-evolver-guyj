#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "ParameterIDs.h"

namespace evolver {

inline juce::StringArray getAnalogShapeNames() {
    return { "Sawtooth", "Triangle", "Saw / Tri", "Pulse (PWM)" };
}

inline juce::StringArray getLfoShapeNames() {
    return { "Triangle", "Rev Saw", "Sawtooth", "Square", "Random S&H" };
}

inline juce::StringArray getFilterPoleNames() {
    return { "2-Pole (12dB)", "4-Pole (24dB)" };
}

inline juce::StringArray getHpfModeNames() {
    return { "Pre-Delay", "Post-Delay" };
}

inline juce::StringArray getPolyModeNames() {
    return { "4-Voice (PEK)", "8-Voice Poly", "12-Voice Poly", "16-Voice Poly", "4-Voice Unison", "Mono Legato" };
}

inline juce::StringArray getClockDivNames() {
    return { "Free", "1/1", "1/2", "1/4", "1/8 Dot", "1/8", "1/8T", "1/16", "1/16T", "1/32" };
}

inline juce::StringArray getSeqTriggerNames() {
    return { "Off", "Host Play", "Key Gate", "Key Reset", "Free Run" };
}

inline juce::StringArray getModDestNames() {
    return {
        "Off",
        "Osc All Pitch",
        "Osc 1 Pitch",
        "Osc 2 Pitch",
        "Osc 3 Pitch",
        "Osc 4 Pitch",
        "Osc 1 PW",
        "Osc 2 PW",
        "Osc 3 Shape",
        "Osc 4 Shape",
        "Osc 1 Level",
        "Osc 2 Level",
        "Osc 3 Level",
        "Osc 4 Level",
        "Noise Level",
        "FM 3 -> 4",
        "FM 4 -> 3",
        "Ring Mod 3x4",
        "LPF Cutoff",
        "LPF Resonance",
        "LPF Split L/R",
        "LPF Audio Mod",
        "HPF Cutoff",
        "VCA Level",
        "Voice Pan",
        "Delay 1 Time",
        "Delay 2 Time",
        "Delay 3 Time",
        "Delay Level",
        "Delay Feedback",
        "Tuned FB Freq",
        "Tuned FB Level",
        "Distortion",
        "Output Hack",
        "LFO 1 Freq",
        "LFO 2 Freq",
        "LFO 3 Freq",
        "LFO 4 Freq"
    };
}

inline juce::StringArray getModSourceNames() {
    return {
        "Off",
        "Velocity",
        "Mod Wheel",
        "Aftertouch",
        "Pitch Bend",
        "Note Number",
        "Envelope 3",
        "LFO 1",
        "LFO 2",
        "LFO 3",
        "LFO 4",
        "Seq Track 1",
        "Seq Track 2",
        "Seq Track 3",
        "Seq Track 4"
    };
}

inline juce::StringArray getWavetableNames() {
    return {
        "01 Sine Pure",       "02 VS Bell",         "03 VS Organ",        "04 VS Vocal Ah",
        "05 VS Vocal Oo",     "06 VS Choir",        "07 VS Brass",        "08 VS Strings",
        "09 VS Flute",        "10 VS Glass",        "11 VS Metallic",     "12 VS Harmonic 1",
        "13 VS Harmonic 2",   "14 VS Narrow Pulse", "15 VS Octave Saw",   "16 VS Fifth Stack",
        "17 VS Sub + 5th",    "18 VS Digital Bass", "19 VS Clavinet",     "20 VS Marimba",
        "21 VS FM Bell",      "22 VS FM Growl",     "23 VS Formant E",    "24 VS Formant I",
        "25 VS Air Breath",   "26 VS Sync Sweep",   "27 VS Resonant",     "28 VS Crystalline",
        "29 VS Warm Pad",     "30 VS Dark Drone",   "31 VS Airy Pluck",   "32 VS Acid Formant"
    };
}

inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
    using APF = juce::AudioParameterFloat;
    using APC = juce::AudioParameterChoice;
    using APB = juce::AudioParameterBool;
    using API = juce::AudioParameterInt;
    using NR  = juce::NormalisableRange<float>;

    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.reserve(160);

    auto addFloat = [&](const char* id, const char* name, float minV, float maxV, float defV, float skew = 1.0f) {
        NR range(minV, maxV, 0.0f, skew);
        p.push_back(std::make_unique<APF>(juce::ParameterID{ id, 1 }, name, range, defV));
    };
    auto addChoice = [&](const char* id, const char* name, const juce::StringArray& choices, int defIdx) {
        p.push_back(std::make_unique<APC>(juce::ParameterID{ id, 1 }, name, choices, defIdx));
    };
    auto addBool = [&](const char* id, const char* name, bool defV) {
        p.push_back(std::make_unique<APB>(juce::ParameterID{ id, 1 }, name, defV));
    };
    auto addInt = [&](const char* id, const char* name, int minV, int maxV, int defV) {
        p.push_back(std::make_unique<API>(juce::ParameterID{ id, 1 }, name, minV, maxV, defV));
    };

    // Global / Voice
    addFloat(pid::masterVolume, "Master Volume", 0.0f, 1.0f, 0.78f);
    addChoice(pid::polyMode, "Poly Mode", getPolyModeNames(), 1);
    addFloat(pid::unisonDetune, "Unison Detune", 0.0f, 1.0f, 0.18f);
    addFloat(pid::voiceSpread, "Stereo Spread", 0.0f, 1.0f, 0.35f);
    addFloat(pid::oscSlop, "Osc Slop", 0.0f, 1.0f, 0.22f);
    addFloat(pid::glide, "Glide", 0.0f, 1.0f, 0.0f, 0.45f);
    addInt(pid::pitchBendRange, "Pitch Bend Range", 1, 24, 2);
    addFloat(pid::noiseLevel, "Noise Level", 0.0f, 1.0f, 0.0f);

    // Analog Osc 1
    addFloat(pid::osc1Freq, "Osc 1 Semitones", -24.0f, 24.0f, 0.0f);
    addFloat(pid::osc1Fine, "Osc 1 Fine", -50.0f, 50.0f, 0.0f);
    addChoice(pid::osc1Shape, "Osc 1 Shape", getAnalogShapeNames(), 0);
    addFloat(pid::osc1PW, "Osc 1 PW", 0.05f, 0.95f, 0.5f);
    addFloat(pid::osc1Level, "Osc 1 Level", 0.0f, 1.0f, 0.8f);

    // Analog Osc 2
    addFloat(pid::osc2Freq, "Osc 2 Semitones", -24.0f, 24.0f, 0.0f);
    addFloat(pid::osc2Fine, "Osc 2 Fine", -50.0f, 50.0f, 6.0f);
    addChoice(pid::osc2Shape, "Osc 2 Shape", getAnalogShapeNames(), 0);
    addFloat(pid::osc2PW, "Osc 2 PW", 0.05f, 0.95f, 0.5f);
    addFloat(pid::osc2Level, "Osc 2 Level", 0.0f, 1.0f, 0.7f);
    addBool(pid::osc2Sync, "Osc 2 Hard Sync", false);

    // Digital Osc 3 (Prophet VS)
    addFloat(pid::osc3Freq, "Osc 3 Semitones", -24.0f, 24.0f, 0.0f);
    addFloat(pid::osc3Fine, "Osc 3 Fine", -50.0f, 50.0f, -4.0f);
    addFloat(pid::osc3Wave, "Osc 3 Wave", 0.0f, 31.0f, 1.0f);
    addFloat(pid::osc3Level, "Osc 3 Level", 0.0f, 1.0f, 0.35f);
    addFloat(pid::osc3BitGrit, "Osc 3 VS Grit", 0.0f, 1.0f, 0.15f);

    // Digital Osc 4 (Prophet VS)
    addFloat(pid::osc4Freq, "Osc 4 Semitones", -24.0f, 24.0f, 12.0f);
    addFloat(pid::osc4Fine, "Osc 4 Fine", -50.0f, 50.0f, 4.0f);
    addFloat(pid::osc4Wave, "Osc 4 Wave", 0.0f, 31.0f, 9.0f);
    addFloat(pid::osc4Level, "Osc 4 Level", 0.0f, 1.0f, 0.25f);
    addFloat(pid::osc4BitGrit, "Osc 4 VS Grit", 0.0f, 1.0f, 0.15f);

    // Digital Cross Mod
    addFloat(pid::fm4to3, "FM 4 -> 3", 0.0f, 1.0f, 0.0f, 0.5f);
    addFloat(pid::fm3to4, "FM 3 -> 4", 0.0f, 1.0f, 0.0f, 0.5f);
    addFloat(pid::ringMod34, "Ring Mod 3x4", 0.0f, 1.0f, 0.0f);
    addBool(pid::shapeModMode, "Stepped VS Morph", false);

    // Curtis Lowpass Filter
    addFloat(pid::filterCutoff, "LPF Cutoff", 20.0f, 20000.0f, 3200.0f, 0.28f);
    addFloat(pid::filterRes, "LPF Resonance", 0.0f, 1.0f, 0.22f);
    addChoice(pid::filterPoles, "LPF Slope", getFilterPoleNames(), 1);
    addFloat(pid::filterEnvAmt, "LPF Env Amount", -1.0f, 1.0f, 0.4f);
    addFloat(pid::filterKeyTrack, "LPF Key Track", 0.0f, 1.0f, 0.5f);
    addFloat(pid::filterAudioMod, "LPF Audio Mod", 0.0f, 1.0f, 0.0f, 0.5f);
    addFloat(pid::filterSplit, "LPF Stereo Split", -1.0f, 1.0f, 0.08f);
    addFloat(pid::filterVelAmt, "LPF Velocity", 0.0f, 1.0f, 0.35f);

    // Stereo HPF
    addFloat(pid::hpfCutoff, "HPF Cutoff", 20.0f, 8000.0f, 28.0f, 0.28f);
    addChoice(pid::hpfMode, "HPF Routing", getHpfModeNames(), 0);

    // Filter Envelope
    addFloat(pid::fEnvAttack, "Filter Attack", 0.001f, 8.0f, 0.008f, 0.3f);
    addFloat(pid::fEnvDecay, "Filter Decay", 0.005f, 10.0f, 0.65f, 0.3f);
    addFloat(pid::fEnvSustain, "Filter Sustain", 0.0f, 1.0f, 0.35f);
    addFloat(pid::fEnvRelease, "Filter Release", 0.005f, 12.0f, 0.55f, 0.3f);

    // Amp Envelope
    addFloat(pid::aEnvAttack, "Amp Attack", 0.001f, 8.0f, 0.005f, 0.3f);
    addFloat(pid::aEnvDecay, "Amp Decay", 0.005f, 10.0f, 0.50f, 0.3f);
    addFloat(pid::aEnvSustain, "Amp Sustain", 0.0f, 1.0f, 0.75f);
    addFloat(pid::aEnvRelease, "Amp Release", 0.005f, 12.0f, 0.45f, 0.3f);
    addFloat(pid::aEnvVelAmt, "Amp Velocity", 0.0f, 1.0f, 0.5f);
    addFloat(pid::vcaInitLevel, "VCA Init Level", 0.0f, 1.0f, 0.0f);
    addFloat(pid::voicePan, "Voice Pan", -1.0f, 1.0f, 0.0f);

    // Env 3 (DADSR)
    addFloat(pid::env3Delay, "Env 3 Delay", 0.0f, 5.0f, 0.0f, 0.35f);
    addFloat(pid::env3Attack, "Env 3 Attack", 0.001f, 8.0f, 0.25f, 0.3f);
    addFloat(pid::env3Decay, "Env 3 Decay", 0.005f, 10.0f, 0.8f, 0.3f);
    addFloat(pid::env3Sustain, "Env 3 Sustain", 0.0f, 1.0f, 0.0f);
    addFloat(pid::env3Release, "Env 3 Release", 0.005f, 12.0f, 0.5f, 0.3f);
    addFloat(pid::env3Amount, "Env 3 Amount", -1.0f, 1.0f, 0.0f);
    addChoice(pid::env3Dest, "Env 3 Dest", getModDestNames(), 0);

    // 4 LFOs
    const auto lfoShapes = getLfoShapeNames();
    const auto clockDivs = getClockDivNames();
    const auto modDests  = getModDestNames();
    const auto modSrcs   = getModSourceNames();

    auto addLfo = [&](const char* shapeId, const char* freqId, const char* syncId,
                      const char* amtId, const char* dstId, const char* ksId, const char* label) {
        addChoice(shapeId, (juce::String(label) + " Shape").toRawUTF8(), lfoShapes, 0);
        addFloat(freqId, (juce::String(label) + " Freq").toRawUTF8(), 0.03f, 35.0f, 1.2f, 0.3f);
        addChoice(syncId, (juce::String(label) + " Sync").toRawUTF8(), clockDivs, 0);
        addFloat(amtId, (juce::String(label) + " Amount").toRawUTF8(), -1.0f, 1.0f, 0.0f);
        addChoice(dstId, (juce::String(label) + " Dest").toRawUTF8(), modDests, 0);
        addBool(ksId, (juce::String(label) + " KeySync").toRawUTF8(), false);
    };

    addLfo(pid::lfo1Shape, pid::lfo1Freq, pid::lfo1Sync, pid::lfo1Amount, pid::lfo1Dest, pid::lfo1KeySync, "LFO 1");
    addLfo(pid::lfo2Shape, pid::lfo2Freq, pid::lfo2Sync, pid::lfo2Amount, pid::lfo2Dest, pid::lfo2KeySync, "LFO 2");
    addLfo(pid::lfo3Shape, pid::lfo3Freq, pid::lfo3Sync, pid::lfo3Amount, pid::lfo3Dest, pid::lfo3KeySync, "LFO 3");
    addLfo(pid::lfo4Shape, pid::lfo4Freq, pid::lfo4Sync, pid::lfo4Amount, pid::lfo4Dest, pid::lfo4KeySync, "LFO 4");

    // 4-Slot Mod Matrix
    addChoice(pid::mod1Src, "Mod 1 Source", modSrcs, 2); // ModWheel default
    addFloat(pid::mod1Amt, "Mod 1 Amount", -1.0f, 1.0f, 0.25f);
    addChoice(pid::mod1Dst, "Mod 1 Dest", modDests, static_cast<int>(ModDest::FilterCutoff));

    addChoice(pid::mod2Src, "Mod 2 Source", modSrcs, 3); // Aftertouch default
    addFloat(pid::mod2Amt, "Mod 2 Amount", -1.0f, 1.0f, 0.15f);
    addChoice(pid::mod2Dst, "Mod 2 Dest", modDests, static_cast<int>(ModDest::FilterRes));

    addChoice(pid::mod3Src, "Mod 3 Source", modSrcs, 0);
    addFloat(pid::mod3Amt, "Mod 3 Amount", -1.0f, 1.0f, 0.0f);
    addChoice(pid::mod3Dst, "Mod 3 Dest", modDests, 0);

    addChoice(pid::mod4Src, "Mod 4 Source", modSrcs, 0);
    addFloat(pid::mod4Amt, "Mod 4 Amount", -1.0f, 1.0f, 0.0f);
    addChoice(pid::mod4Dst, "Mod 4 Dest", modDests, 0);

    // 3-Tap Stereo Delay
    addFloat(pid::delay1Time, "Delay 1 Time", 10.0f, 2000.0f, 370.0f, 0.4f);
    addChoice(pid::delay1Sync, "Delay 1 Sync", clockDivs, static_cast<int>(ClockDiv::Dotted8th));
    addFloat(pid::delay1Level, "Delay 1 Level", 0.0f, 1.0f, 0.30f);
    addFloat(pid::delay1Pan, "Delay 1 Pan", -1.0f, 1.0f, -0.65f);

    addFloat(pid::delay2Time, "Delay 2 Time", 10.0f, 2000.0f, 246.0f, 0.4f);
    addChoice(pid::delay2Sync, "Delay 2 Sync", clockDivs, static_cast<int>(ClockDiv::Eighth));
    addFloat(pid::delay2Level, "Delay 2 Level", 0.0f, 1.0f, 0.25f);
    addFloat(pid::delay2Pan, "Delay 2 Pan", -1.0f, 1.0f, 0.65f);

    addFloat(pid::delay3Time, "Delay 3 Time", 10.0f, 2000.0f, 492.0f, 0.4f);
    addChoice(pid::delay3Sync, "Delay 3 Sync", clockDivs, static_cast<int>(ClockDiv::Quarter));
    addFloat(pid::delay3Level, "Delay 3 Level", 0.0f, 1.0f, 0.15f);
    addFloat(pid::delay3Pan, "Delay 3 Pan", -1.0f, 1.0f, 0.0f);

    addFloat(pid::delayFeedback1, "Delay FB 1", 0.0f, 0.92f, 0.35f);
    addFloat(pid::delayFeedback2, "Delay FB 2 (HPF)", 0.0f, 0.92f, 0.20f);

    // Tuned Feedback, Distortion, Output Hack, Master Space
    addFloat(pid::fbFreq, "Tuned FB Freq", 30.0f, 2000.0f, 110.0f, 0.3f);
    addFloat(pid::fbLevel, "Tuned FB Level", 0.0f, 1.0f, 0.0f);
    addBool(pid::fbGrunge, "Tuned FB Grunge", false);
    addFloat(pid::distortion, "Distortion", 0.0f, 1.0f, 0.08f);
    addFloat(pid::outputHack, "Output Hack", 0.0f, 1.0f, 0.0f);
    addFloat(pid::masterSpace, "Master Space", 0.0f, 1.0f, 0.18f);

    // 4x16 Sequencer Controls
    addChoice(pid::seqTrigger, "Seq Mode", getSeqTriggerNames(), 0);
    addFloat(pid::seqBpm, "Seq BPM", 60.0f, 180.0f, 122.0f);
    addBool(pid::seqHostSync, "Seq Host Sync", true);
    addChoice(pid::seqClockDiv, "Seq Clock Div", clockDivs, static_cast<int>(ClockDiv::Sixteenth));
    addFloat(pid::seqSwing, "Seq Swing", 0.0f, 0.45f, 0.0f);

    addChoice(pid::seq1Dest, "Seq 1 Dest", modDests, static_cast<int>(ModDest::FilterCutoff));
    addFloat(pid::seq1Amt, "Seq 1 Amount", -1.0f, 1.0f, 0.45f);
    addChoice(pid::seq2Dest, "Seq 2 Dest", modDests, static_cast<int>(ModDest::OscAllPitch));
    addFloat(pid::seq2Amt, "Seq 2 Amount", -1.0f, 1.0f, 0.0f);
    addChoice(pid::seq3Dest, "Seq 3 Dest", modDests, static_cast<int>(ModDest::FilterRes));
    addFloat(pid::seq3Amt, "Seq 3 Amount", -1.0f, 1.0f, 0.0f);
    addChoice(pid::seq4Dest, "Seq 4 Dest", modDests, static_cast<int>(ModDest::Pan));
    addFloat(pid::seq4Amt, "Seq 4 Amount", -1.0f, 1.0f, 0.0f);

    return { p.begin(), p.end() };
}

} // namespace evolver
