#pragma once
#include "front/token.hpp"

namespace cf::front {
// Public constant builtins. The preprocessor needs the names without
// depending on the semantic type system.
struct FloatingBuiltin {
  enum Format { Float, Double, LongDouble };
  enum Value { Infinity, Quiet, Signaling };
  string_view name;
  Format format;
  Value value;
};
inline const FloatingBuiltin *floating_builtin(string_view name) {
  if (!name.starts_with("__builtin_"))
    return nullptr;
  using B = FloatingBuiltin;
  static constexpr B entries[] = {
      {"__builtin_huge_val", B::Double, B::Infinity},
      {"__builtin_huge_valf", B::Float, B::Infinity},
      {"__builtin_huge_vall", B::LongDouble, B::Infinity},
      {"__builtin_inf", B::Double, B::Infinity},
      {"__builtin_inff", B::Float, B::Infinity},
      {"__builtin_infl", B::LongDouble, B::Infinity},
      {"__builtin_nan", B::Double, B::Quiet},
      {"__builtin_nanf", B::Float, B::Quiet},
      {"__builtin_nanl", B::LongDouble, B::Quiet},
      {"__builtin_nans", B::Double, B::Signaling},
      {"__builtin_nansf", B::Float, B::Signaling},
      {"__builtin_nansl", B::LongDouble, B::Signaling},
  };
  for (const auto &entry : entries)
    if (name == entry.name)
      return &entry;
  return nullptr;
}
} // namespace cf::front
