#include "Strings.h"

namespace kleads::localization {

std::string_view text(StringId id, Language language) noexcept {
    const bool french = language == Language::french;
    switch (id) {
        case StringId::appName: return "KLEADS";
        case StringId::generate: return french ? "Générer" : "Generate";
        case StringId::variation: return french ? "Variation" : "Variation";
    }
    return {};
}

} // namespace kleads::localization
