#pragma once

#include <string_view>

namespace kleads::localization {

enum class Language { french, english };
enum class StringId {
    appName,
    generate,
    variation,
    testC4,
    saveMidi,
    dragMidiToDaw,
    tonic,
    scale,
    measures,
    density,
    seed,
    lockSeed,
    tonicC,
    tonicCSharp,
    tonicD,
    tonicDSharp,
    tonicE,
    tonicF,
    tonicFSharp,
    tonicG,
    tonicGSharp,
    tonicA,
    tonicASharp,
    tonicB,
    scaleMinor,
    scalePhrygian,
    scaleHarmonicMinor,
    scalePhrygianDominant,
    scaleDorian,
    scaleMajor
};

[[nodiscard]] std::string_view text(StringId id, Language language) noexcept;

} // namespace kleads::localization
