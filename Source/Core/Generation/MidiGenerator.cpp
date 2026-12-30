#include "MidiGenerator.h"

#include <array>
#include <cmath>
#include <random>

namespace kleads::core {
namespace {

using IntervalSet = std::array<std::uint8_t, 7>;

[[nodiscard]] bool getIntervals(Scale scale, IntervalSet& intervals) noexcept {
    switch (scale) {
        case Scale::minor: intervals = {0, 2, 3, 5, 7, 8, 10}; return true;
        case Scale::phrygian: intervals = {0, 1, 3, 5, 7, 8, 10}; return true;
        case Scale::harmonicMinor: intervals = {0, 2, 3, 5, 7, 8, 11}; return true;
        case Scale::phrygianDominant: intervals = {0, 1, 4, 5, 7, 8, 10}; return true;
        case Scale::dorian: intervals = {0, 2, 3, 5, 7, 9, 10}; return true;
        case Scale::major: intervals = {0, 2, 4, 5, 7, 9, 11}; return true;
    }
    return false;
}

[[nodiscard]] std::uint32_t boundedRandom(std::mt19937& engine,
                                          std::uint32_t minimum,
                                          std::uint32_t maximum) noexcept {
    const auto range = maximum - minimum + 1u;
    const auto threshold = static_cast<std::uint32_t>(-range) % range;
    auto value = static_cast<std::uint32_t>(engine());
    while (value < threshold)
        value = static_cast<std::uint32_t>(engine());
    return minimum + value % range;
}

[[nodiscard]] double unitRandom(std::mt19937& engine) noexcept {
    constexpr double divisor = 16777216.0;
    return static_cast<double>(static_cast<std::uint32_t>(engine()) >> 8u) / divisor;
}

[[nodiscard]] bool isStrongSixteenth(int step) noexcept { return step % 4 == 0; }

} // namespace

bool isValid(const GenerationParameters& parameters) noexcept {
    IntervalSet intervals{};
    const bool validMeasures = parameters.measures == 1 || parameters.measures == 2 ||
                               parameters.measures == 4 || parameters.measures == 8;
    return parameters.tonic <= 11 && getIntervals(parameters.scale, intervals) && validMeasures &&
           std::isfinite(parameters.density) && parameters.density >= 0.0 &&
           parameters.density <= 1.0 && parameters.minimumPitch <= parameters.maximumPitch &&
           parameters.maximumPitch <= 127;
}

Pattern generatePattern(const GenerationParameters& parameters) {
    Pattern pattern;
    if (!isValid(parameters))
        return pattern;

    pattern.measures = parameters.measures;

    IntervalSet intervals{};
    if (!getIntervals(parameters.scale, intervals))
        return pattern;

    std::array<std::uint8_t, 128> scalePitches{};
    std::size_t pitchCount = 0;
    for (int pitch = parameters.minimumPitch; pitch <= parameters.maximumPitch; ++pitch) {
        const auto relativePitchClass = static_cast<std::uint8_t>((pitch - parameters.tonic + 12) % 12);
        for (const auto interval : intervals) {
            if (relativePitchClass == interval) {
                scalePitches[pitchCount++] = static_cast<std::uint8_t>(pitch);
                break;
            }
        }
    }

    if (pitchCount == 0)
        return pattern;

    std::mt19937 engine(parameters.seed);
    auto degreeIndex = static_cast<int>(boundedRandom(engine, 0, static_cast<std::uint32_t>(pitchCount - 1)));
    constexpr std::int64_t ticksPerSixteenth = kTicksPerQuarterNote / 4;
    constexpr std::int64_t gateTicks = ticksPerSixteenth * 9 / 10;
    const int stepCount = static_cast<int>(parameters.measures) * 16;
    pattern.notes.reserve(static_cast<std::size_t>(stepCount));

    for (int step = 0; step < stepCount; ++step) {
        const double accent = isStrongSixteenth(step) ? 1.0 : 0.68;
        if (unitRandom(engine) >= parameters.density * accent)
            continue;

        if (!pattern.notes.empty()) {
            const auto walk = boundedRandom(engine, 0, 5);
            const int degreeDelta = walk == 0 ? -2 : walk <= 2 ? -1 : walk <= 4 ? 1 : 2;
            degreeIndex = degreeIndex + degreeDelta;
            if (degreeIndex < 0)
                degreeIndex = 0;
            else if (degreeIndex >= static_cast<int>(pitchCount))
                degreeIndex = static_cast<int>(pitchCount) - 1;
        }

        pattern.notes.push_back(Note{static_cast<std::int64_t>(step) * ticksPerSixteenth,
                                     gateTicks,
                                     scalePitches[static_cast<std::size_t>(degreeIndex)],
                                     static_cast<std::uint8_t>(isStrongSixteenth(step) ? 100 : 88),
                                     1});
    }

    return pattern;
}

} // namespace kleads::core
