#pragma once

#include "Core/Model/Note.h"

#include <cstdint>
#include <vector>

namespace kleads::core {

struct MidiExportData {
    std::int32_t ticksPerQuarterNote = static_cast<std::int32_t>(kTicksPerQuarterNote);
    double tempoBpm = 120.0;
    std::uint8_t timeSignatureNumerator = 4;
    std::uint8_t timeSignatureDenominator = 4;
    std::vector<Note> notes;
};

[[nodiscard]] MidiExportData makeMidiExportData(const std::vector<Note>& notes, double tempoBpm);
[[nodiscard]] bool isValid(const MidiExportData& data) noexcept;

} // namespace kleads::core
