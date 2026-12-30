#include "PluginEditor.h"

#include "PluginProcessor.h"

KleadsAudioProcessorEditor::KleadsAudioProcessorEditor(KleadsAudioProcessor& processor)
    : juce::AudioProcessorEditor(processor) {
    setSize(480, 320);
}

void KleadsAudioProcessorEditor::paint(juce::Graphics& graphics) {
    graphics.fillAll(juce::Colour(0xffc0c0c0));
    graphics.setColour(juce::Colours::black);
    graphics.setFont(juce::Font(24.0f, juce::Font::bold));
    graphics.drawFittedText("KLEADS", getLocalBounds(), juce::Justification::centred, 1);
}

void KleadsAudioProcessorEditor::resized() {}
