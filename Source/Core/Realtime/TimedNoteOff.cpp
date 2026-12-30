#include "TimedNoteOff.h"

namespace kleads::core {

void TimedNoteOff::start(std::int64_t sampleDuration) noexcept {
    samplesRemaining_ = sampleDuration > 0 ? sampleDuration : 0;
    active_ = sampleDuration > 0;
}

bool TimedNoteOff::advanceBlock(int blockSamples, int& eventOffset) noexcept {
    if (!active_ || blockSamples <= 0)
        return false;

    if (samplesRemaining_ < blockSamples) {
        eventOffset = static_cast<int>(samplesRemaining_);
        samplesRemaining_ = 0;
        active_ = false;
        return true;
    }

    samplesRemaining_ -= blockSamples;
    return false;
}

bool TimedNoteOff::isActive() const noexcept { return active_; }

} // namespace kleads::core
