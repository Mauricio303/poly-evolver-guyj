#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <atomic>
#include <vector>

#include "Parameters/ParameterIDs.h"
#include "Parameters/ParameterLayout.h"
#include "DSP/EvolverSynth.h"
#include "Presets/GuyJPresets.h"

namespace evolver {

class PolyEvolverAudioProcessor : public juce::AudioProcessor {
public:
    PolyEvolverAudioProcessor();
    ~PolyEvolverAudioProcessor() override = default;

    // AudioProcessor overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Poly Evolver"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    // Program / Preset API
    int getNumPrograms() override { return static_cast<int>(presets_.size()); }
    int getCurrentProgram() override { return currentPresetIndex_.load(std::memory_order_relaxed); }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    // State persistence (DAW project save/load + user preset XML)
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Sequencer step access (thread-safe between GUI and audio thread)
    int getSeqStep(int track, int step) const noexcept;
    void setSeqStep(int track, int step, int value) noexcept;

    // Preset helpers
    const std::vector<EvolverPreset>& getPresets() const noexcept { return presets_; }
    void loadPreset(int index);
    bool savePresetToFile(const juce::File& file);
    bool loadPresetFromFile(const juce::File& file);

    // Real-time telemetry for GUI
    int getActiveVoiceCount() const noexcept { return synth_.getActiveVoiceCount(); }
    int getCurrentSeqStep() const noexcept { return synth_.getCurrentSeqStep(); }
    float getPeakMeter() const noexcept { return synth_.getPeakMeter(); }
    bool consumeMidiActivity() noexcept { return midiActivity_.exchange(false, std::memory_order_relaxed); }
    void copyScopeData(std::array<float, EvolverSynth::kScopeSize>& dstL,
                       std::array<float, EvolverSynth::kScopeSize>& dstR) const noexcept {
        synth_.copyScopeData(dstL, dstR);
    }

    // Live UI wheel setters (for on-screen pitch/mod wheels)
    void setUiModWheel(float v) noexcept { uiModWheel_.store(std::clamp(v, 0.0f, 1.0f), std::memory_order_relaxed); }
    void setUiPitchBend(float v) noexcept { uiPitchBend_.store(std::clamp(v, -1.0f, 1.0f), std::memory_order_relaxed); }

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

private:
    void pullParametersToSnapshot(EvolverParams& dst) const noexcept;
    void pushParamsToAPVTS(const EvolverParams& src);

    EvolverSynth synth_;
    EvolverParams activeParams_ {};
    std::vector<EvolverPreset> presets_;
    std::atomic<int> currentPresetIndex_ { 0 };
    std::atomic<bool> midiActivity_ { false };
    std::atomic<float> uiModWheel_ { 0.0f };
    std::atomic<float> uiPitchBend_ { 0.0f };
    float lastUiModWheel_ = 0.0f;
    float lastUiPitchBend_ = 0.0f;

    // Lock-free 4x16 sequencer step grid
    std::array<std::array<std::atomic<int>, 16>, 4> seqSteps_ {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PolyEvolverAudioProcessor)
};

} // namespace evolver
