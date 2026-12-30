#pragma once
#include "front/token.hpp"

namespace cf::front {
// One description for __has_builtin, argument conversion and lowering.
// Counted string comparisons test both the limit and the terminator.
struct StringBuiltin {
  enum Operation { Length, Find, Compare };
  enum Unit { Byte, Char, UTF8, Wide };
  string_view name;
  Operation operation;
  Unit unit;
  bool bounded;
  bool terminated;
};

inline const StringBuiltin *string_builtin(string_view name) {
  if (!name.starts_with("__builtin_"))
    return nullptr;
  using B = StringBuiltin;
  static constexpr B entries[] = {
      {"__builtin_strlen", B::Length, B::Char, false, true},
      {"__builtin_wcslen", B::Length, B::Wide, false, true},
      {"__builtin_u8strlen", B::Length, B::UTF8, false, true},
      {"__builtin_strchr", B::Find, B::Char, false, true},
      {"__builtin_wcschr", B::Find, B::Wide, false, true},
      {"__builtin_memchr", B::Find, B::Byte, true, false},
      {"__builtin_char_memchr", B::Find, B::Char, true, false},
      {"__builtin_wmemchr", B::Find, B::Wide, true, false},
      {"__builtin_u8memchr", B::Find, B::UTF8, true, false},
      {"__builtin_memcmp", B::Compare, B::Byte, true, false},
      {"__builtin_bcmp", B::Compare, B::Byte, true, false},
      {"__builtin_wmemcmp", B::Compare, B::Wide, true, false},
      {"__builtin_strcmp", B::Compare, B::Char, false, true},
      {"__builtin_strncmp", B::Compare, B::Char, true, true},
      {"__builtin_wcscmp", B::Compare, B::Wide, false, true},
      {"__builtin_wcsncmp", B::Compare, B::Wide, true, true},
  };
  for (const auto &entry : entries)
    if (name == entry.name)
      return &entry;
  return nullptr;
}
} // namespace cf::front
