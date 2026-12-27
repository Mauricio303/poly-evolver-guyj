#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <iostream>

int main(int argc, char** argv) {
    juce::ScopedJuceInitialiser_GUI guiInit;

    juce::String outPath = (argc > 1) ? argv[1] : "poly_evolver_ui.png";

    evolver::PolyEvolverAudioProcessor proc;
    proc.prepareToPlay(48000.0, 512);
    // Load Guy J signature sequence preset 1 (so sequencer LEDs are active!)
    proc.loadPreset(0);

    std::unique_ptr<juce::AudioProcessorEditor> editor(proc.createEditor());
    editor->setBounds(0, 0, 1460, 560);
    editor->resized();

    juce::Image img(juce::Image::ARGB, 1460, 560, true, juce::SoftwareImageType());
    {
        juce::Graphics g(img);
        editor->paintEntireComponent(g, true);
    }

    juce::File outFile(outPath);
    outFile.deleteFile();
    if (auto stream = outFile.createOutputStream()) {
        juce::PNGImageFormat png;
        png.writeImageToStream(img, *stream);
        std::cout << "Saved UI snapshot to: " << outFile.getFullPathName() << "\n";
        return 0;
    }
    std::cerr << "Failed to write PNG to: " << outPath << "\n";
    return 1;
}
