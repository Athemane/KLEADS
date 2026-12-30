#include "Theory.h"

#include <array>
#include <cstdint>
#include <limits>
#include <string_view>

namespace kleads::core::theory {
namespace {

constexpr std::array<std::string_view, 12> sharpNames{
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
constexpr std::array<std::string_view, 12> flatNames{
    "C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};

struct ChordDefinition {
    std::array<std::uint8_t, 4> intervals{};
    std::uint8_t noteCount = 0;
};

struct RomanDegree {
    std::uint8_t degree = 0;
    bool lowercase = false;
};

[[nodiscard]] bool isValidMidiPitch(int pitch) noexcept { return pitch >= 0 && pitch <= 127; }

[[nodiscard]] bool chordDefinition(ChordQuality quality, ChordDefinition& definition) noexcept {
    switch (quality) {
        case ChordQuality::majorTriad: definition = {{0, 4, 7, 0}, 3}; return true;
        case ChordQuality::minorTriad: definition = {{0, 3, 7, 0}, 3}; return true;
        case ChordQuality::diminishedTriad: definition = {{0, 3, 6, 0}, 3}; return true;
        case ChordQuality::augmentedTriad: definition = {{0, 4, 8, 0}, 3}; return true;
        case ChordQuality::majorSeventh: definition = {{0, 4, 7, 11}, 4}; return true;
        case ChordQuality::minorSeventh: definition = {{0, 3, 7, 10}, 4}; return true;
        case ChordQuality::dominantSeventh: definition = {{0, 4, 7, 10}, 4}; return true;
        case ChordQuality::halfDiminishedSeventh: definition = {{0, 3, 6, 10}, 4}; return true;
    }
    return false;
}

[[nodiscard]] bool isSpace(char value) noexcept { return value == ' ' || value == '\t'; }

[[nodiscard]] bool parseRomanDegree(std::string_view token, RomanDegree& degree) noexcept {
    while (!token.empty() && isSpace(token.front()))
        token.remove_prefix(1);
    while (!token.empty() && isSpace(token.back()))
        token.remove_suffix(1);
    if (token.empty())
        return false;

    constexpr std::array<std::string_view, 7> uppercase{
        "I", "II", "III", "IV", "V", "VI", "VII"};
    constexpr std::array<std::string_view, 7> lowercase{
        "i", "ii", "iii", "iv", "v", "vi", "vii"};
    for (std::size_t index = 0; index < uppercase.size(); ++index) {
        if (token == uppercase[index]) {
            degree = {static_cast<std::uint8_t>(index + 1), false};
            return true;
        }
        if (token == lowercase[index]) {
            degree = {static_cast<std::uint8_t>(index + 1), true};
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool parseRomanProgression(
    std::string_view text,
    std::array<RomanDegree, kMaximumRomanProgressionDegrees>& degrees,
    std::uint8_t& degreeCount) noexcept {
    degreeCount = 0;
    if (text.empty())
        return false;

    std::size_t tokenStart = 0;
    while (tokenStart <= text.size()) {
        const auto separator = text.find('-', tokenStart);
        const auto tokenEnd = separator == std::string_view::npos ? text.size() : separator;
        if (degreeCount == degrees.size() ||
            !parseRomanDegree(text.substr(tokenStart, tokenEnd - tokenStart),
                              degrees[degreeCount]))
            return false;
        ++degreeCount;
        if (separator == std::string_view::npos)
            return true;
        tokenStart = separator + 1;
    }
    return false;
}

[[nodiscard]] std::uint8_t scaleOffsetAt(const ScaleDefinition& scale,
                                         std::size_t noteIndex) noexcept {
    const auto octave = noteIndex / kScaleDegreeCount;
    const auto degree = noteIndex % kScaleDegreeCount;
    return static_cast<std::uint8_t>(scale.semitoneOffsets[degree] + 12 * octave);
}

[[nodiscard]] bool diatonicTriadQuality(const ScaleDefinition& scale,
                                        std::uint8_t degree,
                                        ChordQuality& quality,
                                        bool& lowercase) noexcept {
    const auto rootIndex = static_cast<std::size_t>(degree - 1);
    const auto rootOffset = scaleOffsetAt(scale, rootIndex);
    const auto thirdInterval = scaleOffsetAt(scale, rootIndex + 2) - rootOffset;
    const auto fifthInterval = scaleOffsetAt(scale, rootIndex + 4) - rootOffset;

    if (thirdInterval == 4 && fifthInterval == 7) {
        quality = ChordQuality::majorTriad;
        lowercase = false;
        return true;
    }
    if (thirdInterval == 3 && fifthInterval == 7) {
        quality = ChordQuality::minorTriad;
        lowercase = true;
        return true;
    }
    if (thirdInterval == 3 && fifthInterval == 6) {
        quality = ChordQuality::diminishedTriad;
        lowercase = true;
        return true;
    }
    if (thirdInterval == 4 && fifthInterval == 8) {
        quality = ChordQuality::augmentedTriad;
        lowercase = false;
        return true;
    }
    return false;
}

} // namespace

bool isValid(Tonality tonality) noexcept {
    return static_cast<std::uint8_t>(tonality.root) < sharpNames.size() &&
           (tonality.spelling == AccidentalSpelling::sharps ||
            tonality.spelling == AccidentalSpelling::flats);
}

std::string_view displayName(PitchClass pitchClass, AccidentalSpelling spelling) noexcept {
    const auto pitchClassIndex = static_cast<std::uint8_t>(pitchClass);
    if (pitchClassIndex >= sharpNames.size())
        return {};
    if (spelling == AccidentalSpelling::sharps)
        return sharpNames[pitchClassIndex];
    if (spelling == AccidentalSpelling::flats)
        return flatNames[pitchClassIndex];
    return {};
}

bool isHeptatonic(const ScaleDefinition& definition) noexcept {
    if (definition.degreeCount != kScaleDegreeCount || definition.semitoneOffsets.front() != 0)
        return false;

    for (std::size_t index = 0; index < definition.semitoneOffsets.size(); ++index) {
        if (definition.semitoneOffsets[index] > 11 ||
            (index > 0 && definition.semitoneOffsets[index - 1] >=
                              definition.semitoneOffsets[index]))
            return false;
    }
    return true;
}

std::optional<ScaleDefinition> scaleDefinition(Scale scale) noexcept {
    switch (scale) {
        case Scale::minor: return ScaleDefinition{{0, 2, 3, 5, 7, 8, 10}, 7};
        case Scale::phrygian: return ScaleDefinition{{0, 1, 3, 5, 7, 8, 10}, 7};
        case Scale::harmonicMinor: return ScaleDefinition{{0, 2, 3, 5, 7, 8, 11}, 7};
        case Scale::phrygianDominant: return ScaleDefinition{{0, 1, 4, 5, 7, 8, 10}, 7};
        case Scale::dorian: return ScaleDefinition{{0, 2, 3, 5, 7, 9, 10}, 7};
        case Scale::major: return ScaleDefinition{{0, 2, 4, 5, 7, 9, 11}, 7};
    }
    return std::nullopt;
}

std::optional<int> intervalBetweenMidiNotes(int sourcePitch, int destinationPitch) noexcept {
    if (!isValidMidiPitch(sourcePitch) || !isValidMidiPitch(destinationPitch))
        return std::nullopt;
    return destinationPitch - sourcePitch;
}

std::optional<std::uint8_t> transposeMidiNote(int pitch, int semitoneDelta) noexcept {
    if (!isValidMidiPitch(pitch))
        return std::nullopt;
    const auto transposed = static_cast<std::int64_t>(pitch) + semitoneDelta;
    if (transposed < 0 || transposed > 127)
        return std::nullopt;
    return static_cast<std::uint8_t>(transposed);
}

bool buildChord(int rootMidiPitch,
                ChordQuality quality,
                int inversion,
                MidiChord& result) noexcept {
    result = {};
    if (!isValidMidiPitch(rootMidiPitch))
        return false;

    ChordDefinition definition;
    if (!chordDefinition(quality, definition) || inversion < 0 || inversion >= definition.noteCount)
        return false;

    MidiChord chord;
    for (std::uint8_t index = 0; index < definition.noteCount; ++index) {
        const auto sourceIndex = static_cast<std::uint8_t>((inversion + index) % definition.noteCount);
        auto pitch = rootMidiPitch + definition.intervals[sourceIndex];
        if (sourceIndex < inversion)
            pitch += 12;
        if (!isValidMidiPitch(pitch))
            return false;
        chord.pitches[index] = static_cast<std::uint8_t>(pitch);
    }
    chord.noteCount = definition.noteCount;
    result = chord;
    return true;
}

bool resolveRomanProgression(std::string_view romanNumerals,
                             Tonality tonality,
                             Scale scale,
                             int tonicMidiPitch,
                             Progression& result) noexcept {
    result = {};
    if (!isValid(tonality) || !isValidMidiPitch(tonicMidiPitch) ||
        tonicMidiPitch % 12 != static_cast<int>(tonality.root))
        return false;

    const auto definition = scaleDefinition(scale);
    if (!definition || !isHeptatonic(*definition))
        return false;

    std::array<RomanDegree, kMaximumRomanProgressionDegrees> degrees{};
    std::uint8_t degreeCount = 0;
    if (!parseRomanProgression(romanNumerals, degrees, degreeCount))
        return false;

    Progression progression;
    for (std::uint8_t index = 0; index < degreeCount; ++index) {
        const auto degree = degrees[index];
        ChordQuality quality{};
        bool lowercase = false;
        if (!diatonicTriadQuality(*definition, degree.degree, quality, lowercase) ||
            lowercase != degree.lowercase)
            return false;

        const auto rootMidiPitch = tonicMidiPitch +
                                   definition->semitoneOffsets[static_cast<std::size_t>(degree.degree - 1)];
        if (!buildChord(rootMidiPitch, quality, 0, progression.chords[index]))
            return false;
    }
    progression.chordCount = degreeCount;
    result = progression;
    return true;
}

} // namespace kleads::core::theory
