#pragma once

#include <cstdint>

namespace kleads::core {

inline constexpr std::int64_t kTicksPerQuarterNote = 960;

struct Note {
    std::int64_t startTick = 0;
    std::int64_t durationTicks = 0;
    std::uint8_t pitch = 60;
    std::uint8_t velocity = 100;
    std::uint8_t channel = 1;
};

[[nodiscard]] bool isValid(const Note& note) noexcept;

} // namespace kleads::core
