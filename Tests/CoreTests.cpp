#include "Core/Model/Note.h"
#include "Core/Realtime/TimedNoteOff.h"
#include "Core/Realtime/TransportScheduler.h"
#include "Core/Generation/MidiGenerator.h"
#include "Core/Export/MidiExport.h"
#include "Shared/Localization/Strings.h"

#include <array>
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
    using namespace kleads;
    using core::Note;

    expect(core::kTicksPerQuarterNote == 960, "PPQ is 960 ticks per quarter note");
    expect(core::isValid(Note{0, 960, 60, 100, 1}), "valid note is accepted");
    Note namedFields;
    namedFields.startTick = 960;
    namedFields.lengthTicks = 240;
    namedFields.pitch = 64;
    namedFields.velocity = 90;
    namedFields.channel = 2;
    expect(core::isValid(namedFields), "note model exposes the requested PPQ fields");
    expect(!core::isValid(Note{-1, 960, 60, 100, 1}), "negative start is rejected");
    expect(!core::isValid(Note{0, 0, 60, 100, 1}), "zero duration is rejected");
    expect(!core::isValid(Note{0, 960, 128, 100, 1}), "pitch above MIDI range is rejected");
    expect(!core::isValid(Note{0, 960, 60, 0, 1}), "zero velocity is rejected");
    expect(!core::isValid(Note{0, 960, 60, 100, 17}), "channel above MIDI range is rejected");
    expect(localization::text(localization::StringId::generate, localization::Language::french) ==
               "Générer",
           "French string exists");
    expect(localization::text(localization::StringId::generate, localization::Language::english) ==
               "Generate",
           "English string exists");
    constexpr std::array localizedIds{
        localization::StringId::appName,
        localization::StringId::generate,
        localization::StringId::variation,
        localization::StringId::testC4,
        localization::StringId::saveMidi,
        localization::StringId::dragMidiToDaw,
        localization::StringId::tonic,
        localization::StringId::scale,
        localization::StringId::measures,
        localization::StringId::density,
        localization::StringId::seed,
        localization::StringId::lockSeed,
        localization::StringId::tonicC,
        localization::StringId::tonicCSharp,
        localization::StringId::tonicD,
        localization::StringId::tonicDSharp,
        localization::StringId::tonicE,
        localization::StringId::tonicF,
        localization::StringId::tonicFSharp,
        localization::StringId::tonicG,
        localization::StringId::tonicGSharp,
        localization::StringId::tonicA,
        localization::StringId::tonicASharp,
        localization::StringId::tonicB,
        localization::StringId::scaleMinor,
        localization::StringId::scalePhrygian,
        localization::StringId::scaleHarmonicMinor,
        localization::StringId::scalePhrygianDominant,
        localization::StringId::scaleDorian,
        localization::StringId::scaleMajor};
    for (const auto id : localizedIds) {
        expect(!localization::text(id, localization::Language::french).empty(),
               "every interface label has French text");
        expect(!localization::text(id, localization::Language::english).empty(),
               "every interface label has English text");
    }

    core::TimedNoteOff noteOff;
    noteOff.start(12000);
    int noteOffOffset = -1;
    for (int block = 0; block < 46; ++block)
        expect(!noteOff.advanceBlock(256, noteOffOffset),
               "250 ms note-off remains pending through earlier blocks");
    expect(noteOff.advanceBlock(256, noteOffOffset), "note-off occurs in the block crossing 250 ms");
    expect(noteOffOffset == 224, "note-off is placed at the exact sample offset");
    expect(!noteOff.isActive(), "note-off becomes inactive after emission");

    core::GenerationParameters parameters;
    parameters.tonic = 0;
    parameters.scale = core::Scale::minor;
    parameters.measures = 4;
    parameters.density = 0.72;
    parameters.minimumPitch = 48;
    parameters.maximumPitch = 72;
    parameters.seed = 0x12345678u;
    auto invalidParameters = parameters;
    invalidParameters.maximumPitch = 128;
    expect(!core::isValid(invalidParameters), "generator rejects pitches outside the MIDI range");
    const auto firstPattern = core::generatePattern(parameters);
    const auto secondPattern = core::generatePattern(parameters);
    expect(!firstPattern.notes.empty(), "generator produces notes for valid parameters");
    constexpr std::array<std::int64_t, 34> baselineTicks{
        0, 960, 1440, 1920, 2400, 2640, 3360, 3600, 3840, 4080, 4320, 4560, 4800, 5040,
        5760, 6240, 6480, 6720, 6960, 7680, 8640, 8880, 9360, 10080, 10320, 10560, 11280,
        11520, 12000, 12720, 13440, 14400, 14640, 14880};
    constexpr std::array<std::uint8_t, 34> baselinePitches{
        62, 63, 60, 63, 67, 65, 68, 67, 70, 72, 68, 70, 72, 68, 70, 72, 70,
        67, 70, 72, 72, 72, 70, 68, 65, 68, 67, 68, 65, 63, 65, 63, 65, 62};
    expect(firstPattern.notes.size() == baselineTicks.size(),
           "refactor preserves the characterized seeded note count");
    for (std::size_t index = 0; index < baselineTicks.size(); ++index) {
        const auto& note = firstPattern.notes[index];
        expect(note.startTick == baselineTicks[index] && note.pitch == baselinePitches[index] &&
                   note.lengthTicks == 216 && note.channel == 1 &&
                   note.velocity == (baselineTicks[index] % 960 == 0 ? 100 : 88),
               "refactor preserves the characterized seeded note sequence");
    }
    expect(firstPattern.notes.size() == secondPattern.notes.size(),
           "same seed produces same note count");
    for (std::size_t index = 0; index < firstPattern.notes.size(); ++index) {
        const auto& first = firstPattern.notes[index];
        const auto& second = secondPattern.notes[index];
        expect(first.startTick == second.startTick && first.lengthTicks == second.lengthTicks &&
                   first.pitch == second.pitch && first.velocity == second.velocity &&
                   first.channel == second.channel,
               "same seed produces identical notes");
        expect(first.pitch >= parameters.minimumPitch && first.pitch <= parameters.maximumPitch,
               "generated pitch stays in the requested register");
        expect(first.startTick % 240 == 0 && first.lengthTicks == 216,
               "notes use the sixteenth grid with a short gate");
        expect(first.lengthTicks > 0, "generated note length is positive");
        if (index > 0)
            expect(firstPattern.notes[index - 1].startTick +
                           firstPattern.notes[index - 1].lengthTicks <=
                       first.startTick,
                   "generated notes do not overlap");
    }

    constexpr std::array<core::Scale, 6> scales{
        core::Scale::minor, core::Scale::phrygian, core::Scale::harmonicMinor,
        core::Scale::phrygianDominant, core::Scale::dorian, core::Scale::major};
    constexpr std::array<std::array<int, 7>, 6> scaleIntervals{{
        {{0, 2, 3, 5, 7, 8, 10}}, {{0, 1, 3, 5, 7, 8, 10}},
        {{0, 2, 3, 5, 7, 8, 11}}, {{0, 1, 4, 5, 7, 8, 10}},
        {{0, 2, 3, 5, 7, 9, 10}}, {{0, 2, 4, 5, 7, 9, 11}}}};
    for (std::size_t scaleIndex = 0; scaleIndex < scales.size(); ++scaleIndex) {
        parameters.scale = scales[scaleIndex];
        const auto pattern = core::generatePattern(parameters);
        expect(!pattern.notes.empty(), "every supported scale can generate notes");
        for (const auto& note : pattern.notes) {
            const int pitchClass = (static_cast<int>(note.pitch) - parameters.tonic + 12) % 12;
            bool belongsToScale = false;
            for (const int interval : scaleIntervals[scaleIndex])
                belongsToScale = belongsToScale || pitchClass == interval;
            expect(belongsToScale, "generated note belongs to its selected scale");
        }
    }

    const std::vector<core::Note> exportNotes{{0, 216, 60, 100, 1}, {240, 216, 62, 88, 1}};
    const auto exportData = core::makeMidiExportData(exportNotes, 132.0);
    expect(core::isValid(exportData), "valid MIDI export data is accepted");
    expect(exportData.ticksPerQuarterNote == 960, "MIDI export data uses 960 PPQ");
    expect(exportData.tempoBpm == 132.0 && exportData.notes.size() == 2,
           "MIDI export data preserves tempo and notes");
    auto invalidExport = exportData;
    invalidExport.tempoBpm = 0.0;
    expect(!core::isValid(invalidExport), "zero tempo is rejected for MIDI export");

    core::Pattern transportPattern;
    transportPattern.measures = 1;
    transportPattern.notes = {Note{0, 216, 60, 100, 1}, Note{240, 216, 62, 90, 1}};
    const auto firstTransportBlock = core::schedulePatternBlock(
        transportPattern, 120.0, 0.0, 48000.0, 12000, true, false);
    expect(firstTransportBlock.eventCount == 4, "transport schedules all note events in the block");
    expect(firstTransportBlock.events[0].sampleOffset == 0 && firstTransportBlock.events[0].isNoteOn,
           "first note starts at the start of the transport block");
    expect(firstTransportBlock.events[1].sampleOffset == 5400 && !firstTransportBlock.events[1].isNoteOn,
           "note-off sample offset follows PPQ and host tempo");
    const auto secondTransportBlock = core::schedulePatternBlock(
        transportPattern, 120.0, 0.125, 48000.0, 18000, true, true);
    expect(secondTransportBlock.eventCount == 3 && secondTransportBlock.events[0].sampleOffset == 2400 &&
               !secondTransportBlock.events[0].isNoteOn &&
               secondTransportBlock.events[1].sampleOffset == 3000 &&
               secondTransportBlock.events[1].isNoteOn &&
               secondTransportBlock.events[2].sampleOffset == 8400 &&
               !secondTransportBlock.events[2].isNoteOn,
           "transport schedules later pattern notes at their host-sample offset");
    const auto loopTransportBlock = core::schedulePatternBlock(
        transportPattern, 120.0, 3.9, 48000.0, 4800, true, true);
    expect(loopTransportBlock.eventCount == 1 && loopTransportBlock.events[0].sampleOffset == 2400,
           "transport loops pattern notes at the measure boundary");
    const auto stoppedTransportBlock = core::schedulePatternBlock(
        transportPattern, 120.0, 0.0, 48000.0, 512, false, true);
    expect(stoppedTransportBlock.sendAllNotesOff, "transport stop requests all-notes-off");
    core::Pattern crowdedPattern;
    crowdedPattern.measures = 8;
    crowdedPattern.notes.reserve(128);
    for (int step = 0; step < 128; ++step)
        crowdedPattern.notes.push_back(Note{step * 240, 216, 60, 100, 1});
    const auto crowdedTransportBlock = core::schedulePatternBlock(
        crowdedPattern, 120.0, 0.0, 48000.0, 1000000, true, true);
    expect(crowdedTransportBlock.overflow && crowdedTransportBlock.eventCount == 0 &&
               crowdedTransportBlock.sendAllNotesOff,
           "overfull realtime schedule flushes notes without allocating more events");
}
