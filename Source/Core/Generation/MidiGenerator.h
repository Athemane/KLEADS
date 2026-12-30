#pragma once

#include "Core/Model/Note.h"

#include <cstdint>
#include <vector>

namespace kleads::core {

enum class Scale : std::uint8_t {
    minor,
    phrygian,
    harmonicMinor,
    phrygianDominant,
    dorian,
    major
};

struct GenerationParameters {
    std::uint8_t tonic = 0;
    Scale scale = Scale::minor;
    std::uint8_t measures = 1;
    double density = 0.5;
    std::uint8_t minimumPitch = 48;
    std::uint8_t maximumPitch = 84;
    std::uint32_t seed = 0;
};

struct Pattern {
    std::uint8_t measures = 1;
    std::vector<Note> notes;
};

[[nodiscard]] bool isValid(const GenerationParameters& parameters) noexcept;
[[nodiscard]] Pattern generatePattern(const GenerationParameters& parameters);

} // namespace kleads::core
