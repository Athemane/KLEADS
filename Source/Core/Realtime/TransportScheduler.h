#pragma once

#include "Core/Generation/MidiGenerator.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace kleads::core {

// 200 three-byte MIDI events fit inside JUCE's 2048-byte VST3 buffer with room
// for the C4 test and the transport-stop message.
inline constexpr std::size_t kMaxTransportEventsPerBlock = 200;

struct TransportEvent {
    int sampleOffset = 0;
    std::uint8_t channel = 1;
    std::uint8_t pitch = 60;
    std::uint8_t velocity = 0;
    bool isNoteOn = false;
};

struct TransportSchedule {
    std::array<TransportEvent, kMaxTransportEventsPerBlock> events{};
    std::size_t eventCount = 0;
    bool sendAllNotesOff = false;
    bool overflow = false;
};

[[nodiscard]] TransportSchedule schedulePatternBlock(const Pattern& pattern,
                                                      double tempoBpm,
                                                      double ppqPosition,
                                                      double sampleRate,
                                                      int blockSamples,
                                                      bool isPlaying,
                                                      bool wasPlaying) noexcept;

} // namespace kleads::core
