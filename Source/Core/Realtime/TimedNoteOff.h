#pragma once

#include <cstdint>

namespace kleads::core {

class TimedNoteOff {
public:
    void start(std::int64_t sampleDuration) noexcept;
    [[nodiscard]] bool advanceBlock(int blockSamples, int& eventOffset) noexcept;
    [[nodiscard]] bool isActive() const noexcept;

private:
    std::int64_t samplesRemaining_ = 0;
    bool active_ = false;
};

} // namespace kleads::core
