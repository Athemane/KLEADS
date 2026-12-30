#pragma once

#include "Core/Export/MidiExport.h"

#include <juce_core/juce_core.h>

namespace kleads::plugin {

[[nodiscard]] bool writeMidiFile(const juce::File& destination,
                                 const core::MidiExportData& data);

} // namespace kleads::plugin
