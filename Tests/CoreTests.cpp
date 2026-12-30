#include "Core/Model/Note.h"
#include "Shared/Localization/Strings.h"

#include <cstdlib>
#include <iostream>

namespace {

void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

} // namespace

int main() {
    using namespace kleads;
    using core::Note;

    expect(core::kTicksPerQuarterNote == 960, "PPQ is 960 ticks per quarter note");
    expect(core::isValid(Note{0, 960, 60, 100, 1}), "valid note is accepted");
    expect(!core::isValid(Note{-1, 960, 60, 100, 1}), "negative start is rejected");
    expect(!core::isValid(Note{0, 0, 60, 100, 1}), "zero duration is rejected");
    expect(!core::isValid(Note{0, 960, 128, 100, 1}), "pitch above MIDI range is rejected");
    expect(!core::isValid(Note{0, 960, 60, 0, 1}), "zero velocity is rejected");
    expect(!core::isValid(Note{0, 960, 60, 100, 17}), "channel above MIDI range is rejected");
    expect(localization::text(localization::StringId::generate, localization::Language::french) ==
               "Générer",
           "French string exists");
    expect(localization::text(localization::StringId::generate, localization::Language::english) ==
               "Generate",
           "English string exists");
}
