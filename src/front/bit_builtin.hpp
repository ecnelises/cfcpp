#pragma once
#include "front/token.hpp"

namespace cf::front {
// The public GNU forms impose a parameter type before counting bits.
// In particular, l and ll can have different widths on the target.
struct BitBuiltin {
  enum Operation { Leading, Trailing, Population, Parity, First, Redundant };
  enum Width { Int, Long, LongLong };
  string_view name;
  Operation operation;
  Width width;
};

inline const BitBuiltin *bit_builtin(string_view name) {
  if (!name.starts_with("__builtin_"))
    return nullptr;
  using B = BitBuiltin;
  static constexpr B entries[] = {
      {"__builtin_clz", B::Leading, B::Int},
      {"__builtin_clzl", B::Leading, B::Long},
      {"__builtin_clzll", B::Leading, B::LongLong},
      {"__builtin_ctz", B::Trailing, B::Int},
      {"__builtin_ctzl", B::Trailing, B::Long},
      {"__builtin_ctzll", B::Trailing, B::LongLong},
      {"__builtin_popcount", B::Population, B::Int},
      {"__builtin_popcountl", B::Population, B::Long},
      {"__builtin_popcountll", B::Population, B::LongLong},
      {"__builtin_parity", B::Parity, B::Int},
      {"__builtin_parityl", B::Parity, B::Long},
      {"__builtin_parityll", B::Parity, B::LongLong},
      {"__builtin_ffs", B::First, B::Int},
      {"__builtin_ffsl", B::First, B::Long},
      {"__builtin_ffsll", B::First, B::LongLong},
      {"__builtin_clrsb", B::Redundant, B::Int},
      {"__builtin_clrsbl", B::Redundant, B::Long},
      {"__builtin_clrsbll", B::Redundant, B::LongLong},
  };
  for (const auto &entry : entries)
    if (name == entry.name)
      return &entry;
  return nullptr;
}
} // namespace cf::front
