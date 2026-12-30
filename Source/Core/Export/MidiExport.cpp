#include "MidiExport.h"

#include <cmath>

namespace kleads::core {

MidiExportData makeMidiExportData(const std::vector<Note>& notes, double tempoBpm) {
    MidiExportData data;
    data.tempoBpm = tempoBpm;
    data.notes = notes;
    return data;
}

bool isValid(const MidiExportData& data) noexcept {
    if (data.ticksPerQuarterNote != kTicksPerQuarterNote || !std::isfinite(data.tempoBpm) ||
        data.timeSignatureNumerator != 4 || data.timeSignatureDenominator != 4)
        return false;

    const auto microsecondsPerQuarter = 60000000.0 / data.tempoBpm;
    if (data.tempoBpm <= 0.0 || microsecondsPerQuarter < 1.0 || microsecondsPerQuarter > 0xFFFFFF)
        return false;

    for (const auto& note : data.notes)
        if (!isValid(note))
            return false;

    return true;
}

} // namespace kleads::core
