#include "PluginProcessor.h"

#include "PluginEditor.h"

KleadsAudioProcessor::KleadsAudioProcessor()
    : juce::AudioProcessor(juce::AudioProcessor::BusesProperties().withOutput(
          "Output", juce::AudioChannelSet::stereo(), true)) {}

void KleadsAudioProcessor::prepareToPlay(double, int) {}
void KleadsAudioProcessor::releaseResources() {}

void KleadsAudioProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    audio.clear();
    midi.clear();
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
