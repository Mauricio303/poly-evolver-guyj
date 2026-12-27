#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace evolver {

//==============================================================================
// Authentic Dave Smith Instruments Poly Evolver Enums
//==============================================================================

enum class AnalogShape : int {
    Saw = 0,
    Triangle = 1,
    SawTri = 2,
    Pulse = 3
};

enum class LfoShape : int {
    Triangle = 0,
    ReverseSaw = 1,
    Saw = 2,
    Square = 3,
    Random = 4
};

enum class FilterPoles : int {
    TwoPole12dB = 0,
    FourPole24dB = 1
};

enum class HpfMode : int {
    PreDelay = 0,
    PostDelay = 1
};

enum class PolyMode : int {
    Poly4PEK = 0,   // Authentic 4-voice Poly Evolver hardware
    Poly8 = 1,
    Poly12 = 2,
    Poly16 = 3,
    Unison4 = 4,    // 4 stacked voices with stereo spread
    MonoLegato = 5
};

enum class ClockDiv : int {
    Free = 0,
    Whole = 1,       // 1/1
    Half = 2,        // 1/2
    Quarter = 3,     // 1/4
    Dotted8th = 4,   // 1/8.
    Eighth = 5,      // 1/8
    EighthTriplet = 6, // 1/8T
    Sixteenth = 7,   // 1/16
    SixteenthTriplet = 8, // 1/16T
    ThirtySecond = 9 // 1/32
};

enum class SeqTriggerMode : int {
    Off = 0,
    NormalRun = 1,   // Runs continuously with host clock / play
    KeyGate = 2,     // Advances while keys are held
    KeyReset = 3,    // Resets to step 1 on new note, runs while held
    FreeRun = 4      // Always running on internal/host clock
};

enum class ModDest : int {
    Off = 0,
    OscAllPitch,
    Osc1Pitch,
    Osc2Pitch,
    Osc3Pitch,
    Osc4Pitch,
    Osc1PW,
    Osc2PW,
    Osc3Shape,
    Osc4Shape,
    Osc1Level,
    Osc2Level,
    Osc3Level,
    Osc4Level,
    NoiseLevel,
    FM3to4,
    FM4to3,
    RingMod,
    FilterCutoff,
    FilterRes,
    FilterSplit,
    FilterAudioMod,
    HPFCutoff,
    VCALevel,
    Pan,
    Delay1Time,
    Delay2Time,
    Delay3Time,
    DelayLevel,
    DelayFeedback,
    FeedbackFreq,
    FeedbackLevel,
    Distortion,
    OutputHack,
    LFO1Freq,
    LFO2Freq,
    LFO3Freq,
    LFO4Freq,
    Count
};

enum class ModSource : int {
    Off = 0,
    Velocity,
    ModWheel,
    Aftertouch,
    PitchBend,
    NoteNumber,
    Env3,
    LFO1,
    LFO2,
    LFO3,
    LFO4,
    SeqTrack1,
    SeqTrack2,
    SeqTrack3,
    SeqTrack4,
    Count
};

//==============================================================================
// Parameter IDs (for APVTS & Presets)
//==============================================================================
namespace pid {
    // Global / Voice
    inline constexpr const char* masterVolume   = "masterVolume";
    inline constexpr const char* polyMode       = "polyMode";
    inline constexpr const char* unisonDetune   = "unisonDetune";
    inline constexpr const char* voiceSpread    = "voiceSpread";
    inline constexpr const char* oscSlop        = "oscSlop";
    inline constexpr const char* glide          = "glide";
    inline constexpr const char* pitchBendRange = "pitchBendRange";
    inline constexpr const char* noiseLevel     = "noiseLevel";

    // Analog Osc 1 (CEM3396 DCO)
    inline constexpr const char* osc1Freq       = "osc1Freq";
    inline constexpr const char* osc1Fine       = "osc1Fine";
    inline constexpr const char* osc1Shape      = "osc1Shape";
    inline constexpr const char* osc1PW         = "osc1PW";
    inline constexpr const char* osc1Level      = "osc1Level";

    // Analog Osc 2 (CEM3396 DCO)
    inline constexpr const char* osc2Freq       = "osc2Freq";
    inline constexpr const char* osc2Fine       = "osc2Fine";
    inline constexpr const char* osc2Shape      = "osc2Shape";
    inline constexpr const char* osc2PW         = "osc2PW";
    inline constexpr const char* osc2Level      = "osc2Level";
    inline constexpr const char* osc2Sync       = "osc2Sync";

    // Digital Osc 3 (Prophet VS Wavetable)
    inline constexpr const char* osc3Freq       = "osc3Freq";
    inline constexpr const char* osc3Fine       = "osc3Fine";
    inline constexpr const char* osc3Wave       = "osc3Wave";
    inline constexpr const char* osc3Level      = "osc3Level";
    inline constexpr const char* osc3BitGrit    = "osc3BitGrit";

    // Digital Osc 4 (Prophet VS Wavetable)
    inline constexpr const char* osc4Freq       = "osc4Freq";
    inline constexpr const char* osc4Fine       = "osc4Fine";
    inline constexpr const char* osc4Wave       = "osc4Wave";
    inline constexpr const char* osc4Level      = "osc4Level";
    inline constexpr const char* osc4BitGrit    = "osc4BitGrit";

    // Digital Cross-Mod (FM & Ring Mod)
    inline constexpr const char* fm4to3         = "fm4to3";
    inline constexpr const char* fm3to4         = "fm3to4";
    inline constexpr const char* ringMod34      = "ringMod34";
    inline constexpr const char* shapeModMode   = "shapeModMode"; // 0=Smooth, 1=Stepped VS

    // Curtis Dual-Stereo Lowpass Filter
    inline constexpr const char* filterCutoff   = "filterCutoff";
    inline constexpr const char* filterRes      = "filterRes";
    inline constexpr const char* filterPoles    = "filterPoles";
    inline constexpr const char* filterEnvAmt   = "filterEnvAmt";
    inline constexpr const char* filterKeyTrack = "filterKeyTrack";
    inline constexpr const char* filterAudioMod = "filterAudioMod";
    inline constexpr const char* filterSplit    = "filterSplit";
    inline constexpr const char* filterVelAmt   = "filterVelAmt";

    // Stereo Highpass Filter
    inline constexpr const char* hpfCutoff      = "hpfCutoff";
    inline constexpr const char* hpfMode        = "hpfMode";

    // Filter Envelope (ADSR)
    inline constexpr const char* fEnvAttack     = "fEnvAttack";
    inline constexpr const char* fEnvDecay      = "fEnvDecay";
    inline constexpr const char* fEnvSustain    = "fEnvSustain";
    inline constexpr const char* fEnvRelease    = "fEnvRelease";

    // VCA / Amp Envelope (ADSR)
    inline constexpr const char* aEnvAttack     = "aEnvAttack";
    inline constexpr const char* aEnvDecay      = "aEnvDecay";
    inline constexpr const char* aEnvSustain    = "aEnvSustain";
    inline constexpr const char* aEnvRelease    = "aEnvRelease";
    inline constexpr const char* aEnvVelAmt     = "aEnvVelAmt";
    inline constexpr const char* vcaInitLevel   = "vcaInitLevel";
    inline constexpr const char* voicePan       = "voicePan";

    // Envelope 3 (Assignable DADSR)
    inline constexpr const char* env3Delay      = "env3Delay";
    inline constexpr const char* env3Attack     = "env3Attack";
    inline constexpr const char* env3Decay      = "env3Decay";
    inline constexpr const char* env3Sustain    = "env3Sustain";
    inline constexpr const char* env3Release    = "env3Release";
    inline constexpr const char* env3Amount     = "env3Amount";
    inline constexpr const char* env3Dest       = "env3Dest";

    // 4 LFOs
    inline constexpr const char* lfo1Shape      = "lfo1Shape";
    inline constexpr const char* lfo1Freq       = "lfo1Freq";
    inline constexpr const char* lfo1Sync       = "lfo1Sync";
    inline constexpr const char* lfo1Amount     = "lfo1Amount";
    inline constexpr const char* lfo1Dest       = "lfo1Dest";
    inline constexpr const char* lfo1KeySync    = "lfo1KeySync";

    inline constexpr const char* lfo2Shape      = "lfo2Shape";
    inline constexpr const char* lfo2Freq       = "lfo2Freq";
    inline constexpr const char* lfo2Sync       = "lfo2Sync";
    inline constexpr const char* lfo2Amount     = "lfo2Amount";
    inline constexpr const char* lfo2Dest       = "lfo2Dest";
    inline constexpr const char* lfo2KeySync    = "lfo2KeySync";

    inline constexpr const char* lfo3Shape      = "lfo3Shape";
    inline constexpr const char* lfo3Freq       = "lfo3Freq";
    inline constexpr const char* lfo3Sync       = "lfo3Sync";
    inline constexpr const char* lfo3Amount     = "lfo3Amount";
    inline constexpr const char* lfo3Dest       = "lfo3Dest";
    inline constexpr const char* lfo3KeySync    = "lfo3KeySync";

    inline constexpr const char* lfo4Shape      = "lfo4Shape";
    inline constexpr const char* lfo4Freq       = "lfo4Freq";
    inline constexpr const char* lfo4Sync       = "lfo4Sync";
    inline constexpr const char* lfo4Amount     = "lfo4Amount";
    inline constexpr const char* lfo4Dest       = "lfo4Dest";
    inline constexpr const char* lfo4KeySync    = "lfo4KeySync";

    // 4-Slot Mod Matrix
    inline constexpr const char* mod1Src        = "mod1Src";
    inline constexpr const char* mod1Amt        = "mod1Amt";
    inline constexpr const char* mod1Dst        = "mod1Dst";

    inline constexpr const char* mod2Src        = "mod2Src";
    inline constexpr const char* mod2Amt        = "mod2Amt";
    inline constexpr const char* mod2Dst        = "mod2Dst";

    inline constexpr const char* mod3Src        = "mod3Src";
    inline constexpr const char* mod3Amt        = "mod3Amt";
    inline constexpr const char* mod3Dst        = "mod3Dst";

    inline constexpr const char* mod4Src        = "mod4Src";
    inline constexpr const char* mod4Amt        = "mod4Amt";
    inline constexpr const char* mod4Dst        = "mod4Dst";

    // 3-Tap Stereo Delay (Authentic Evolver)
    inline constexpr const char* delay1Time     = "delay1Time";
    inline constexpr const char* delay1Sync     = "delay1Sync";
    inline constexpr const char* delay1Level    = "delay1Level";
    inline constexpr const char* delay1Pan      = "delay1Pan";

    inline constexpr const char* delay2Time     = "delay2Time";
    inline constexpr const char* delay2Sync     = "delay2Sync";
    inline constexpr const char* delay2Level    = "delay2Level";
    inline constexpr const char* delay2Pan      = "delay2Pan";

    inline constexpr const char* delay3Time     = "delay3Time";
    inline constexpr const char* delay3Sync     = "delay3Sync";
    inline constexpr const char* delay3Level    = "delay3Level";
    inline constexpr const char* delay3Pan      = "delay3Pan";

    inline constexpr const char* delayFeedback1 = "delayFeedback1"; // Standard feedback
    inline constexpr const char* delayFeedback2 = "delayFeedback2"; // HPF cross-feedback (dub)

    // Tuned Feedback / Grunge / Distortion / Output Hack
    inline constexpr const char* fbFreq         = "fbFreq";
    inline constexpr const char* fbLevel        = "fbLevel";
    inline constexpr const char* fbGrunge       = "fbGrunge";
    inline constexpr const char* distortion     = "distortion";
    inline constexpr const char* outputHack     = "outputHack";     // Bitcrush + Decimation
    inline constexpr const char* masterSpace    = "masterSpace";    // Optional Lush Progressive Space

    // 4x16 Poly Evolver Step Sequencer
    inline constexpr const char* seqTrigger     = "seqTrigger";
    inline constexpr const char* seqBpm         = "seqBpm";
    inline constexpr const char* seqHostSync    = "seqHostSync";
    inline constexpr const char* seqClockDiv    = "seqClockDiv";
    inline constexpr const char* seqSwing       = "seqSwing";

    inline constexpr const char* seq1Dest       = "seq1Dest";
    inline constexpr const char* seq1Amt        = "seq1Amt";
    inline constexpr const char* seq2Dest       = "seq2Dest";
    inline constexpr const char* seq2Amt        = "seq2Amt";
    inline constexpr const char* seq3Dest       = "seq3Dest";
    inline constexpr const char* seq3Amt        = "seq3Amt";
    inline constexpr const char* seq4Dest       = "seq4Dest";
    inline constexpr const char* seq4Amt        = "seq4Amt";
}

//==============================================================================
// Lock-Free Plain-Old-Data Parameter Snapshot for the DSP Engine
//==============================================================================
struct LfoParams {
    LfoShape shape = LfoShape::Triangle;
    float freqHz = 1.5f;
    ClockDiv syncDiv = ClockDiv::Free;
    float amount = 0.0f;       // -1..+1
    ModDest dest = ModDest::Off;
    bool keySync = false;
};

struct ModSlotParams {
    ModSource src = ModSource::Off;
    float amount = 0.0f;       // -1..+1
    ModDest dst = ModDest::Off;
};

struct DelayTapParams {
    float timeMs = 250.0f;
    ClockDiv syncDiv = ClockDiv::Free;
    float level = 0.0f;        // 0..1
    float pan = 0.0f;          // -1..+1
};

struct SequencerParams {
    SeqTriggerMode triggerMode = SeqTriggerMode::Off;
    float internalBpm = 122.0f;
    bool hostSync = true;
    ClockDiv clockDiv = ClockDiv::Sixteenth;
    float swing = 0.0f;        // 0..0.5

    std::array<ModDest, 4> trackDest = {
        ModDest::FilterCutoff,
        ModDest::OscAllPitch,
        ModDest::FilterRes,
        ModDest::Pan
    };
    std::array<float, 4> trackAmount = { 0.45f, 0.0f, 0.0f, 0.0f };
    // Values in 0..127 (authentic Evolver range); -1 = Rest, -2 = Reset loop
    std::array<std::array<int, 16>, 4> steps {};

    SequencerParams() {
        for (auto& track : steps)
            track.fill(64);
    }
};

struct EvolverParams {
    // Global
    float masterVolume = 0.78f;
    PolyMode polyMode = PolyMode::Poly8;
    float unisonDetune = 0.18f;
    float voiceSpread = 0.35f;
    float oscSlop = 0.25f;     // 0..1 (mapped to authentic DSI 0..5)
    float glide = 0.0f;        // 0..1
    int pitchBendRange = 2;    // semitones
    float noiseLevel = 0.0f;

    // Osc 1 (Analog DCO)
    float osc1Freq = 0.0f;     // -24..+24 semitones
    float osc1Fine = 0.0f;     // -50..+50 cents
    AnalogShape osc1Shape = AnalogShape::Saw;
    float osc1PW = 0.5f;
    float osc1Level = 0.8f;

    // Osc 2 (Analog DCO)
    float osc2Freq = 0.0f;
    float osc2Fine = 6.0f;
    AnalogShape osc2Shape = AnalogShape::Saw;
    float osc2PW = 0.5f;
    float osc2Level = 0.7f;
    bool osc2Sync = false;

    // Osc 3 (Digital Prophet VS)
    float osc3Freq = 0.0f;
    float osc3Fine = -4.0f;
    float osc3Wave = 1.0f;     // 0..31 continuous wavetable morph
    float osc3Level = 0.0f;
    float osc3BitGrit = 0.15f; // Authentic 12-bit VS DAC texture

    // Osc 4 (Digital Prophet VS)
    float osc4Freq = 12.0f;
    float osc4Fine = 4.0f;
    float osc4Wave = 9.0f;     // 0..31
    float osc4Level = 0.0f;
    float osc4BitGrit = 0.15f;

    // Cross Mod
    float fm4to3 = 0.0f;
    float fm3to4 = 0.0f;
    float ringMod34 = 0.0f;
    bool shapeStepped = false;

    // Curtis Dual-Stereo LPF
    float filterCutoff = 4200.0f;  // 20..20000 Hz
    float filterRes = 0.18f;       // 0..1 (self-osc near 0.92+)
    FilterPoles filterPoles = FilterPoles::FourPole24dB;
    float filterEnvAmt = 0.35f;    // -1..+1
    float filterKeyTrack = 0.5f;   // 0..1
    float filterAudioMod = 0.0f;   // 0..1 (Osc 1 -> LPF FM)
    float filterSplit = 0.0f;      // -1..+1 (L vs R cutoff offset)
    float filterVelAmt = 0.35f;    // 0..1

    // Stereo HPF
    float hpfCutoff = 28.0f;       // 20..8000 Hz
    HpfMode hpfMode = HpfMode::PreDelay;

    // Filter Env
    float fEnvAttack = 0.008f;
    float fEnvDecay = 0.65f;
    float fEnvSustain = 0.35f;
    float fEnvRelease = 0.55f;

    // Amp Env
    float aEnvAttack = 0.005f;
    float aEnvDecay = 0.50f;
    float aEnvSustain = 0.75f;
    float aEnvRelease = 0.45f;
    float aEnvVelAmt = 0.5f;
    float vcaInitLevel = 0.0f;
    float voicePan = 0.0f;

    // Env 3 (DADSR)
    float env3Delay = 0.0f;
    float env3Attack = 0.25f;
    float env3Decay = 0.8f;
    float env3Sustain = 0.0f;
    float env3Release = 0.5f;
    float env3Amount = 0.0f;
    ModDest env3Dest = ModDest::Off;

    // 4 LFOs
    std::array<LfoParams, 4> lfos {};

    // 4 Mod Matrix Slots
    std::array<ModSlotParams, 4> modSlots {};

    // 3-Tap Stereo Delay
    std::array<DelayTapParams, 3> delays {};
    float delayFeedback1 = 0.30f;
    float delayFeedback2 = 0.15f;

    // Tuned Feedback / Distortion / Output Hack / Master Space
    float fbFreq = 110.0f;         // 30..2000 Hz tuned comb line
    float fbLevel = 0.0f;          // 0..1
    bool fbGrunge = false;         // Inverted polarity / grunge resonance
    float distortion = 0.08f;      // 0..1
    float outputHack = 0.0f;       // 0..1 (bit + sample-rate hack)
    float masterSpace = 0.15f;     // 0..1 (Lush Guy J stereo diffusion)

    // 4x16 Sequencer
    SequencerParams seq {};
};

} // namespace evolver
