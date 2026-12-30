#include "Note.h"

namespace kleads::core {

bool isValid(const Note& note) noexcept {
    return note.startTick >= 0 && note.durationTicks > 0 && note.pitch <= 127 &&
           note.velocity >= 1 && note.velocity <= 127 && note.channel >= 1 && note.channel <= 16;
}

} // namespace kleads::core
