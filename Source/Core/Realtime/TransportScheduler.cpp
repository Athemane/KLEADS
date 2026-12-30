#include "TransportScheduler.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace kleads::core {
namespace {

void addLoopedEvents(TransportSchedule& schedule,
                     const Note& note,
                     double noteQuarter,
                     double loopQuarter,
                     double ppqPosition,
                     double ppqEnd,
                     double samplesPerQuarter,
                     int blockSamples,
                     bool isNoteOn) noexcept {
    auto eventPpq = noteQuarter + std::ceil((ppqPosition - noteQuarter) / loopQuarter) * loopQuarter;
    while (eventPpq < ppqPosition)
        eventPpq += loopQuarter;

    for (; eventPpq < ppqEnd && !schedule.overflow; eventPpq += loopQuarter) {
        if (schedule.eventCount == schedule.events.size()) {
            schedule.overflow = true;
            return;
        }

        const auto relativeSamples = (eventPpq - ppqPosition) * samplesPerQuarter;
        const auto sampleOffset = std::clamp(static_cast<int>(std::llround(relativeSamples)),
                                             0,
                                             blockSamples - 1);
        schedule.events[schedule.eventCount++] = TransportEvent{
            sampleOffset, note.channel, note.pitch,
            static_cast<std::uint8_t>(isNoteOn ? note.velocity : 0), isNoteOn};
    }
}

} // namespace

TransportSchedule schedulePatternBlock(const Pattern& pattern,
                                       double tempoBpm,
                                       double ppqPosition,
                                       double sampleRate,
                                       int blockSamples,
                                       bool isPlaying,
                                       bool wasPlaying) noexcept {
    TransportSchedule schedule;
    schedule.sendAllNotesOff = wasPlaying && !isPlaying;
    if (!isPlaying || blockSamples <= 0 || !std::isfinite(tempoBpm) || tempoBpm <= 0.0 ||
        !std::isfinite(ppqPosition) || !std::isfinite(sampleRate) || sampleRate <= 0.0 ||
        (pattern.measures != 1 && pattern.measures != 2 && pattern.measures != 4 &&
         pattern.measures != 8))
        return schedule;

    const auto loopQuarter = static_cast<double>(pattern.measures) * 4.0;
    const auto samplesPerQuarter = 60.0 * sampleRate / tempoBpm;
    const auto ppqEnd = ppqPosition + static_cast<double>(blockSamples) / samplesPerQuarter;
    if (!std::isfinite(ppqEnd) || ppqEnd <= ppqPosition)
        return schedule;

    for (const auto& note : pattern.notes) {
        if (!isValid(note) || note.startTick > std::numeric_limits<std::int64_t>::max() - note.lengthTicks)
            continue;

        const auto noteOnQuarter = static_cast<double>(note.startTick) /
                                   static_cast<double>(kTicksPerQuarterNote);
        const auto noteOffQuarter = static_cast<double>(note.startTick + note.lengthTicks) /
                                    static_cast<double>(kTicksPerQuarterNote);
        addLoopedEvents(schedule, note, noteOnQuarter, loopQuarter, ppqPosition, ppqEnd,
                        samplesPerQuarter, blockSamples, true);
        addLoopedEvents(schedule, note, noteOffQuarter, loopQuarter, ppqPosition, ppqEnd,
                        samplesPerQuarter, blockSamples, false);
        if (schedule.overflow)
            break;
    }

    if (schedule.overflow) {
        schedule.eventCount = 0;
        schedule.sendAllNotesOff = true;
        return schedule;
    }

    std::sort(schedule.events.begin(), schedule.events.begin() +
                                            static_cast<std::ptrdiff_t>(schedule.eventCount),
              [](const TransportEvent& left, const TransportEvent& right) {
                  if (left.sampleOffset != right.sampleOffset)
                      return left.sampleOffset < right.sampleOffset;
                  if (left.isNoteOn != right.isNoteOn)
                      return !left.isNoteOn;
                  return left.pitch < right.pitch;
              });
    return schedule;
}

} // namespace kleads::core
