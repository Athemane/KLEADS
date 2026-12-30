#pragma once

#include <string_view>

namespace kleads::localization {

enum class Language { french, english };
enum class StringId { appName, generate, variation };

[[nodiscard]] std::string_view text(StringId id, Language language) noexcept;

} // namespace kleads::localization
