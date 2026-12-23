#pragma once
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace cf::front::unicode {
// [lex.name] The caller has already distinguished a spelling using a
// universal-character-name from a literal source character.
bool identifier(uint32_t cp, bool initial, int year);
bool normalized(std::span<const uint32_t> text);
std::optional<uint32_t> named_character(std::string_view name);
} // namespace cf::front::unicode
