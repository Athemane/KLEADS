#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

#include <memory>

#include "Shared/Localization/Strings.h"

class KleadsAudioProcessor;

class KleadsAudioProcessorEditor final : public juce::AudioProcessorEditor {
public:
    explicit KleadsAudioProcessorEditor(KleadsAudioProcessor& processorIn);
    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    KleadsAudioProcessor& processor_;
    kleads::localization::Language language_;
    juce::Label tonicLabel_;
    juce::Label scaleLabel_;
    juce::Label measuresLabel_;
    juce::Label densityLabel_;
    juce::Label seedLabel_;
    juce::ComboBox tonicCombo_;
    juce::ComboBox scaleCombo_;
    juce::ComboBox measuresCombo_;
    juce::Slider densitySlider_;
    juce::TextEditor seedEditor_;
    juce::ToggleButton lockSeedToggle_;
    juce::TextButton generateButton_;
    juce::TextButton testC4Button_;
    juce::TextButton saveMidiButton_;
    juce::TextButton dragMidiButton_;
    std::unique_ptr<juce::FileChooser> fileChooser_;
    juce::File dragTempFile_;

    void saveMidiAs();
    void startMidiDrag();
    void generatePattern();
    [[nodiscard]] juce::String localized(kleads::localization::StringId id) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KleadsAudioProcessorEditor)
};
