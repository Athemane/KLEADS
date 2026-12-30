#include "JuceMidiFileWriter.h"

#include <juce_audio_basics/juce_audio_basics.h>

#include <cmath>

namespace kleads::plugin {

bool writeMidiFile(const juce::File& destination, const core::MidiExportData& data) {
    if (!core::isValid(data) || destination == juce::File{})
        return false;

    juce::MidiMessageSequence track;
    const auto microsecondsPerQuarter = static_cast<int>(std::llround(60000000.0 / data.tempoBpm));
    track.addEvent(juce::MidiMessage::tempoMetaEvent(microsecondsPerQuarter), 0.0);
    track.addEvent(juce::MidiMessage::timeSignatureMetaEvent(4, 4), 0.0);
    for (const auto& note : data.notes) {
        track.addEvent(juce::MidiMessage::noteOn(static_cast<int>(note.channel),
                                                 static_cast<int>(note.pitch),
                                                 static_cast<juce::uint8>(note.velocity)),
                       static_cast<double>(note.startTick));
        track.addEvent(juce::MidiMessage::noteOff(static_cast<int>(note.channel),
                                                  static_cast<int>(note.pitch)),
                       static_cast<double>(note.startTick + note.lengthTicks));
    }
    track.updateMatchedPairs();

    juce::MidiFile midiFile;
    midiFile.setTicksPerQuarterNote(data.ticksPerQuarterNote);
    midiFile.addTrack(track);

    juce::FileOutputStream stream(destination);
    if (!stream.openedOk())
        return false;
    stream.setPosition(0);
    stream.truncate();
    const bool written = midiFile.writeTo(stream, 1);
    stream.flush();
    return written && stream.getStatus().wasOk();
}

} // namespace kleads::plugin
