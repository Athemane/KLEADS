#include "Plugin/JuceMidiFileWriter.h"

#include <juce_audio_basics/juce_audio_basics.h>

#include <cstdlib>
#include <iostream>
#include <vector>

namespace {

void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

} // namespace

int main() {
    using kleads::core::Note;
    const auto file = juce::File::getSpecialLocation(juce::File::tempDirectory)
                          .getChildFile("kleads-midi-export-test.mid");
    file.deleteFile();

    const auto initialData = kleads::core::makeMidiExportData(
        {Note{0, 216, 60, 100, 1}, Note{240, 216, 62, 90, 1}}, 120.0);
    expect(kleads::plugin::writeMidiFile(file, initialData), "valid MIDI data is written to a file");
    expect(file.existsAsFile(), "MIDI file exists after export");
    const auto initialSize = file.getSize();
    const auto data = kleads::core::makeMidiExportData({Note{0, 216, 60, 100, 1}}, 120.0);
    expect(kleads::plugin::writeMidiFile(file, data), "an existing MIDI file can be replaced");
    expect(file.getSize() < initialSize, "replacing with shorter MIDI removes stale trailing bytes");

    juce::FileInputStream input(file);
    juce::MidiFile parsed;
    expect(input.openedOk() && parsed.readFrom(input), "exported MIDI file can be read");
    expect(parsed.getTimeFormat() == 960, "MIDI file header uses 960 PPQ");
    expect(parsed.getNumTracks() == 1, "MIDI export creates one track");

    const auto* track = parsed.getTrack(0);
    bool foundTempo = false;
    bool foundExpectedTempo = false;
    bool foundTimeSignature = false;
    bool foundNoteOn = false;
    bool foundNoteOff = false;
    for (int index = 0; index < track->getNumEvents(); ++index) {
        const auto* event = track->getEventPointer(index);
        const auto& message = event->message;
        foundTempo = foundTempo || message.isTempoMetaEvent();
        foundExpectedTempo = foundExpectedTempo ||
                             (message.isTempoMetaEvent() &&
                              std::abs(message.getTempoSecondsPerQuarterNote() - 0.5) < 0.000001);
        if (message.isTimeSignatureMetaEvent()) {
            int numerator = 0;
            int denominator = 0;
            message.getTimeSignatureInfo(numerator, denominator);
            foundTimeSignature = numerator == 4 && denominator == 4;
        }
        foundNoteOn = foundNoteOn || (message.isNoteOn() && message.getNoteNumber() == 60);
        foundNoteOff = foundNoteOff || (message.isNoteOff() && message.getNoteNumber() == 60);
    }

    expect(foundTempo, "MIDI file contains a tempo event");
    expect(foundExpectedTempo, "MIDI file preserves the selected tempo");
    expect(foundTimeSignature, "MIDI file contains a 4/4 time signature");
    expect(foundNoteOn && foundNoteOff, "MIDI file contains the note-on and note-off");
    file.deleteFile();
}
