#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

class KleadsAudioProcessor;

class KleadsAudioProcessorEditor final : public juce::AudioProcessorEditor {
public:
    explicit KleadsAudioProcessorEditor(KleadsAudioProcessor& processor);
    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KleadsAudioProcessorEditor)
};
