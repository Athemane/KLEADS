#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace kleads::core::theory {

enum class PitchClass : std::uint8_t {
    C,
    CSharp,
    D,
    DSharp,
    E,
    F,
    FSharp,
    G,
    GSharp,
    A,
    ASharp,
    B
};

enum class AccidentalSpelling : std::uint8_t { sharps, flats };

struct Tonality {
    PitchClass root = PitchClass::C;
    AccidentalSpelling spelling = AccidentalSpelling::sharps;
};

enum class Scale : std::uint8_t {
    minor,
    phrygian,
    harmonicMinor,
    phrygianDominant,
    dorian,
    major
};

inline constexpr std::size_t kScaleDegreeCount = 7;
inline constexpr std::size_t kMaximumRomanProgressionDegrees = 16;

struct ScaleDefinition {
    std::array<std::uint8_t, kScaleDegreeCount> semitoneOffsets{};
    std::uint8_t degreeCount = 0;
};

[[nodiscard]] bool isValid(Tonality tonality) noexcept;
[[nodiscard]] std::string_view displayName(PitchClass pitchClass,
                                           AccidentalSpelling spelling) noexcept;
[[nodiscard]] bool isHeptatonic(const ScaleDefinition& definition) noexcept;
[[nodiscard]] std::optional<ScaleDefinition> scaleDefinition(Scale scale) noexcept;

[[nodiscard]] std::optional<int> intervalBetweenMidiNotes(int sourcePitch,
                                                          int destinationPitch) noexcept;
[[nodiscard]] std::optional<std::uint8_t> transposeMidiNote(int pitch,
                                                            int semitoneDelta) noexcept;

enum class ChordQuality : std::uint8_t {
    majorTriad,
    minorTriad,
    diminishedTriad,
    augmentedTriad,
    majorSeventh,
    minorSeventh,
    dominantSeventh,
    halfDiminishedSeventh
};

struct MidiChord {
    std::array<std::uint8_t, 4> pitches{};
    std::uint8_t noteCount = 0;
};

[[nodiscard]] bool buildChord(int rootMidiPitch,
                              ChordQuality quality,
                              int inversion,
                              MidiChord& result) noexcept;

struct Progression {
    std::array<MidiChord, kMaximumRomanProgressionDegrees> chords{};
    std::uint8_t chordCount = 0;
};

[[nodiscard]] bool resolveRomanProgression(std::string_view romanNumerals,
                                           Tonality tonality,
                                           Scale scale,
                                           int tonicMidiPitch,
                                           Progression& result) noexcept;

} // namespace kleads::core::theory

namespace kleads::core {

// Keep the generator's existing public type name while Theory owns the enum.
using Scale = theory::Scale;

} // namespace kleads::core
