#pragma once

#include "Core/Realtime/TimedNoteOff.h"
#include "Core/Generation/MidiGenerator.h"

#include <juce_audio_utils/juce_audio_utils.h>

#include <atomic>

class KleadsAudioProcessor final : public juce::AudioProcessor {
public:
    KleadsAudioProcessor();

    void prepareToPlay(double sampleRate, int maximumExpectedSamplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) override;
    void requestTestC4() noexcept;
    void setPattern(kleads::core::Pattern pattern, std::uint32_t seed);
    [[nodiscard]] kleads::core::Pattern getPatternSnapshot() const;
    [[nodiscard]] std::uint32_t getSeed() const noexcept;
    [[nodiscard]] double getTempoBpm() const noexcept;

    [[nodiscard]] juce::AudioProcessorEditor* createEditor() override;
    [[nodiscard]] bool hasEditor() const override;
    [[nodiscard]] const juce::String getName() const override;
    [[nodiscard]] bool acceptsMidi() const override;
    [[nodiscard]] bool producesMidi() const override;
    [[nodiscard]] bool isMidiEffect() const override;
    [[nodiscard]] double getTailLengthSeconds() const override;
    [[nodiscard]] int getNumPrograms() override;
    [[nodiscard]] int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    [[nodiscard]] const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;
    void getStateInformation(juce::MemoryBlock& destination) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

private:
    std::atomic<bool> testC4Pending_{false};
    kleads::core::TimedNoteOff testC4NoteOff_;
    mutable juce::SpinLock patternLock_;
    kleads::core::Pattern pattern_;
    std::atomic<std::uint32_t> seed_{0};
    std::atomic<double> tempoBpm_{120.0};
    bool transportWasPlaying_ = false;
    double sampleRate_ = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KleadsAudioProcessor)
};
