#include "PluginProcessor.h"

#include "PluginEditor.h"
#include "Core/Realtime/TransportScheduler.h"

#include <cmath>
#include <utility>

KleadsAudioProcessor::KleadsAudioProcessor()
    : juce::AudioProcessor(juce::AudioProcessor::BusesProperties().withOutput(
          "Output", juce::AudioChannelSet::stereo(), true)) {}

void KleadsAudioProcessor::prepareToPlay(double sampleRate, int) { sampleRate_ = sampleRate; }
void KleadsAudioProcessor::releaseResources() {}

void KleadsAudioProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    audio.clear();
    midi.clear();

    if (testC4Pending_.exchange(false, std::memory_order_acq_rel)) {
        midi.addEvent(juce::MidiMessage::noteOn(1, 60, static_cast<juce::uint8>(100)), 0);
        const auto durationSamples = static_cast<std::int64_t>(std::llround(sampleRate_ * 0.25));
        testC4NoteOff_.start(durationSamples);
    }

    int noteOffOffset = 0;
    if (testC4NoteOff_.advanceBlock(audio.getNumSamples(), noteOffOffset))
        midi.addEvent(juce::MidiMessage::noteOff(1, 60), noteOffOffset);

    bool hostPlaying = false;
    auto hostTempo = tempoBpm_.load(std::memory_order_relaxed);
    double hostPpq = 0.0;
    if (auto* playHead = getPlayHead()) {
        if (const auto position = playHead->getPosition()) {
            if (const auto bpm = position->getBpm(); bpm && std::isfinite(*bpm) && *bpm > 0.0) {
                hostTempo = *bpm;
                tempoBpm_.store(hostTempo, std::memory_order_relaxed);
            }
            if (const auto ppq = position->getPpqPosition(); ppq && std::isfinite(*ppq)) {
                hostPpq = *ppq;
                hostPlaying = position->getIsPlaying() && std::isfinite(hostTempo) && hostTempo > 0.0;
            }
        }
    }

    kleads::core::TransportSchedule schedule;
    if (hostPlaying) {
        const juce::SpinLock::ScopedTryLockType lock(patternLock_);
        if (lock.isLocked()) {
            schedule = kleads::core::schedulePatternBlock(pattern_, hostTempo, hostPpq, sampleRate_,
                                                          audio.getNumSamples(), true,
                                                          transportWasPlaying_);
        } else {
            schedule.sendAllNotesOff = true;
        }
    } else {
        schedule.sendAllNotesOff = transportWasPlaying_;
    }

    if (schedule.sendAllNotesOff)
        midi.addEvent(juce::MidiMessage::allNotesOff(1), 0);
    for (std::size_t index = 0; index < schedule.eventCount; ++index) {
        const auto& event = schedule.events[index];
        const auto message = event.isNoteOn
                                 ? juce::MidiMessage::noteOn(static_cast<int>(event.channel),
                                                             static_cast<int>(event.pitch),
                                                             static_cast<juce::uint8>(event.velocity))
                                 : juce::MidiMessage::noteOff(static_cast<int>(event.channel),
                                                              static_cast<int>(event.pitch));
        midi.addEvent(message, event.sampleOffset);
    }
    transportWasPlaying_ = hostPlaying;
}

void KleadsAudioProcessor::requestTestC4() noexcept {
    testC4Pending_.store(true, std::memory_order_release);
}

void KleadsAudioProcessor::setPattern(kleads::core::Pattern pattern, std::uint32_t seed) {
    const juce::SpinLock::ScopedLockType lock(patternLock_);
    pattern_ = std::move(pattern);
    seed_.store(seed, std::memory_order_relaxed);
}

kleads::core::Pattern KleadsAudioProcessor::getPatternSnapshot() const {
    const juce::SpinLock::ScopedLockType lock(patternLock_);
    return pattern_;
}
std::uint32_t KleadsAudioProcessor::getSeed() const noexcept {
    return seed_.load(std::memory_order_relaxed);
}
double KleadsAudioProcessor::getTempoBpm() const noexcept {
    return tempoBpm_.load(std::memory_order_relaxed);
}

juce::AudioProcessorEditor* KleadsAudioProcessor::createEditor() {
    return new KleadsAudioProcessorEditor(*this);
}

bool KleadsAudioProcessor::hasEditor() const { return true; }
const juce::String KleadsAudioProcessor::getName() const { return JucePlugin_Name; }
bool KleadsAudioProcessor::acceptsMidi() const { return false; }
bool KleadsAudioProcessor::producesMidi() const { return true; }
bool KleadsAudioProcessor::isMidiEffect() const { return false; }
double KleadsAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int KleadsAudioProcessor::getNumPrograms() { return 1; }
int KleadsAudioProcessor::getCurrentProgram() { return 0; }
void KleadsAudioProcessor::setCurrentProgram(int) {}
const juce::String KleadsAudioProcessor::getProgramName(int) { return {}; }
void KleadsAudioProcessor::changeProgramName(int, const juce::String&) {}
void KleadsAudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void KleadsAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new KleadsAudioProcessor(); }
