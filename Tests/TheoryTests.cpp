#include "Core/Theory/Theory.h"

#include <array>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {

void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void expectChord(const kleads::core::theory::MidiChord& chord,
                 const std::array<std::uint8_t, 4>& expected,
                 std::uint8_t count,
                 const char* message) {
    expect(chord.noteCount == count, message);
    for (std::size_t index = 0; index < count; ++index)
        expect(chord.pitches[index] == expected[index], message);
}

} // namespace

int main() {
    using namespace kleads::core::theory;

    expect(isValid(Tonality{PitchClass::C, AccidentalSpelling::sharps}),
           "C sharp-spelled tonality is valid");
    expect(displayName(PitchClass::CSharp, AccidentalSpelling::sharps) == "C#",
           "sharp spelling returns C#");
    expect(displayName(PitchClass::CSharp, AccidentalSpelling::flats) == "Db",
           "flat spelling returns Db");
    expect(displayName(PitchClass::ASharp, AccidentalSpelling::flats) == "Bb",
           "flat spelling returns Bb");
    constexpr std::array<std::string_view, 12> sharpNames{
        "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    constexpr std::array<std::string_view, 12> flatNames{
        "C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};
    for (std::size_t index = 0; index < sharpNames.size(); ++index) {
        expect(displayName(static_cast<PitchClass>(index), AccidentalSpelling::sharps) ==
                   sharpNames[index],
               "all pitch classes have a sharp-spelled display name");
        expect(displayName(static_cast<PitchClass>(index), AccidentalSpelling::flats) ==
                   flatNames[index],
               "all pitch classes have a flat-spelled display name");
    }
    expect(displayName(static_cast<PitchClass>(12), AccidentalSpelling::sharps).empty(),
           "invalid pitch class has no display name");
    expect(displayName(PitchClass::C, static_cast<AccidentalSpelling>(255)).empty(),
           "invalid accidental spelling has no display name");
    expect(!isValid(Tonality{static_cast<PitchClass>(12), AccidentalSpelling::sharps}),
           "invalid pitch class is rejected in a tonality");

    constexpr std::array scales{
        Scale::minor, Scale::phrygian, Scale::harmonicMinor,
        Scale::phrygianDominant, Scale::dorian, Scale::major};
    constexpr std::array<std::array<std::uint8_t, 7>, 6> expectedScales{{
        {{0, 2, 3, 5, 7, 8, 10}}, {{0, 1, 3, 5, 7, 8, 10}},
        {{0, 2, 3, 5, 7, 8, 11}}, {{0, 1, 4, 5, 7, 8, 10}},
        {{0, 2, 3, 5, 7, 9, 10}}, {{0, 2, 4, 5, 7, 9, 11}}}};
    for (std::size_t index = 0; index < scales.size(); ++index) {
        const auto definition = scaleDefinition(scales[index]);
        expect(definition.has_value(), "each existing scale has one theory definition");
        expect(isHeptatonic(*definition), "each existing scale is heptatonic");
        expect(definition->semitoneOffsets == expectedScales[index],
               "theory scale offsets match the generator's previous definitions");
    }
    expect(!scaleDefinition(static_cast<Scale>(255)).has_value(), "unknown scale is rejected");
    const ScaleDefinition nonHeptatonic{{0, 2, 4, 5, 7, 9, 0}, 6};
    expect(!isHeptatonic(nonHeptatonic), "six-degree scale definition is rejected");
    const ScaleDefinition duplicateDegree{{0, 2, 4, 5, 7, 9, 9}, 7};
    expect(!isHeptatonic(duplicateDegree), "duplicate scale degree is rejected");
    const ScaleDefinition outOfOctave{{0, 2, 4, 5, 7, 9, 12}, 7};
    expect(!isHeptatonic(outOfOctave), "scale offset outside the octave is rejected");

    expect(intervalBetweenMidiNotes(60, 67) == 7, "ascending MIDI interval is seven semitones");
    expect(intervalBetweenMidiNotes(67, 60) == -7, "descending MIDI interval is signed");
    expect(!intervalBetweenMidiNotes(-1, 60).has_value(), "negative MIDI pitch is rejected");
    expect(!intervalBetweenMidiNotes(60, 128).has_value(), "MIDI pitch above 127 is rejected");
    expect(transposeMidiNote(60, 5) == 65, "MIDI pitch transposes by semitones");
    expect(transposeMidiNote(0, 0) == 0, "zero transposition preserves the lower MIDI bound");
    expect(!transposeMidiNote(0, -1).has_value(), "transposition below MIDI zero is rejected");
    expect(!transposeMidiNote(127, 1).has_value(), "transposition above MIDI 127 is rejected");
    expect(!transposeMidiNote(-1, 1).has_value(), "invalid source pitch cannot be transposed");

    struct ExpectedChord {
        ChordQuality quality;
        std::array<std::uint8_t, 4> pitches;
        std::uint8_t count;
    };
    constexpr std::array chordCases{
        ExpectedChord{ChordQuality::majorTriad, {60, 64, 67, 0}, 3},
        ExpectedChord{ChordQuality::minorTriad, {60, 63, 67, 0}, 3},
        ExpectedChord{ChordQuality::diminishedTriad, {60, 63, 66, 0}, 3},
        ExpectedChord{ChordQuality::augmentedTriad, {60, 64, 68, 0}, 3},
        ExpectedChord{ChordQuality::majorSeventh, {60, 64, 67, 71}, 4},
        ExpectedChord{ChordQuality::minorSeventh, {60, 63, 67, 70}, 4},
        ExpectedChord{ChordQuality::dominantSeventh, {60, 64, 67, 70}, 4},
        ExpectedChord{ChordQuality::halfDiminishedSeventh, {60, 63, 66, 70}, 4}};
    for (const auto& testCase : chordCases) {
        MidiChord chord;
        expect(buildChord(60, testCase.quality, 0, chord), "all requested chord qualities build");
        expectChord(chord, testCase.pitches, testCase.count, "chord quality has expected intervals");
        for (std::uint8_t inversion = 1; inversion < testCase.count; ++inversion) {
            expect(buildChord(60, testCase.quality, inversion, chord),
                   "every supported chord inversion builds");
            std::array<std::uint8_t, 4> expectedInversion{};
            for (std::uint8_t index = 1; index < chord.noteCount; ++index)
                expect(chord.pitches[index - 1] < chord.pitches[index],
                       "inverted chord pitches remain strictly ascending");
            for (std::uint8_t index = 0; index < testCase.count; ++index) {
                const auto sourceIndex = static_cast<std::uint8_t>((inversion + index) % testCase.count);
                expectedInversion[index] = static_cast<std::uint8_t>(
                    testCase.pitches[sourceIndex] + (sourceIndex < inversion ? 12 : 0));
            }
            expectChord(chord, expectedInversion, testCase.count,
                        "each chord inversion raises its wrapped tones by an octave");
        }
        expect(!buildChord(60, testCase.quality, testCase.count, chord),
               "inversion equal to chord size is rejected");
        expect(chord.noteCount == 0, "failed chord construction clears its result");
    }
    MidiChord firstInversion;
    expect(buildChord(60, ChordQuality::majorTriad, 1, firstInversion),
           "major triad first inversion builds");
    expectChord(firstInversion, {64, 67, 72, 0}, 3, "major triad first inversion raises root by octave");
    expect(!buildChord(-1, ChordQuality::majorTriad, 0, firstInversion),
           "invalid chord root is rejected");
    expect(!buildChord(124, ChordQuality::majorTriad, 0, firstInversion),
           "chord outside MIDI range is rejected");
    expect(!buildChord(60, static_cast<ChordQuality>(255), 0, firstInversion),
           "unknown chord quality is rejected");

    const Tonality cMajor{PitchClass::C, AccidentalSpelling::sharps};
    Progression progression;
    expect(resolveRomanProgression("I-V-vi-IV", cMajor, Scale::major, 60, progression),
           "I-V-vi-IV resolves in C major");
    expect(progression.chordCount == 4, "progression has four resolved chords");
    expectChord(progression.chords[0], {60, 64, 67, 0}, 3, "I resolves to C major");
    expectChord(progression.chords[1], {67, 71, 74, 0}, 3, "V resolves to G major");
    expectChord(progression.chords[2], {69, 72, 76, 0}, 3, "vi resolves to A minor");
    expectChord(progression.chords[3], {65, 69, 72, 0}, 3, "IV resolves to F major");
    expect(resolveRomanProgression("I - V - vi - IV", cMajor, Scale::major, 60, progression),
           "spaces around progression degrees are ignored");
    expect(!resolveRomanProgression("", cMajor, Scale::major, 60, progression),
           "empty progression is rejected");
    expect(progression.chordCount == 0, "failed progression resolution clears its result");
    expect(!resolveRomanProgression("I-VIII", cMajor, Scale::major, 60, progression),
           "degree VIII is rejected");
    expect(!resolveRomanProgression("I--V", cMajor, Scale::major, 60, progression),
           "empty degree between separators is rejected");
    expect(!resolveRomanProgression("i", cMajor, Scale::major, 60, progression),
           "roman case inconsistent with diatonic chord quality is rejected");
    expect(!resolveRomanProgression("I", cMajor, Scale::major, 61, progression),
           "tonic MIDI pitch must match the tonality root");
    expect(!resolveRomanProgression("I", cMajor, static_cast<Scale>(255), 60, progression),
           "progression with unknown scale is rejected");
    expect(!resolveRomanProgression("IV", cMajor, Scale::major, 120, progression),
           "progression with a chord above MIDI 127 is rejected");
    std::string tooLongProgression;
    for (int degree = 0; degree <= static_cast<int>(kMaximumRomanProgressionDegrees); ++degree) {
        if (!tooLongProgression.empty())
            tooLongProgression += '-';
        tooLongProgression += 'I';
    }
    expect(!resolveRomanProgression(tooLongProgression, cMajor, Scale::major, 60, progression),
           "progression longer than the fixed result capacity is rejected");
    const Tonality dFlatMajor{PitchClass::CSharp, AccidentalSpelling::flats};
    expect(resolveRomanProgression("I", dFlatMajor, Scale::major, 61, progression),
           "enharmonic flat-spelled tonality resolves from its MIDI pitch class");
    expectChord(progression.chords[0], {61, 65, 68, 0}, 3,
                "flat-spelled tonic resolves to its concrete MIDI triad");
}
