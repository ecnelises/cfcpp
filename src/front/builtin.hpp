#pragma once
#include "front/bit_builtin.hpp"
#include "front/floating_builtin.hpp"
#include "front/predefined.hpp"
#include "front/string_builtin.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
inline bool padding_builtin(string_view name) {
  return name == "__builtin_zero_non_value_bits" ||
         name == "__builtin_clear_padding";
}
inline bool windows_va_start(string_view name, Target target) {
  return name == "__va_start" && target.windows_x64();
}

// Share the public expression spellings between __has_builtin, template
// definition lookup and parsing a call with an explicit global qualifier.
inline bool builtin_expression(string_view name, Target target) {
  if (windows_va_start(name, target))
    return true;
  if (name == "__builtin_ia32_rdtsc" || name == "__builtin_ia32_rdtscp" ||
      name == "__builtin_readcyclecounter")
    return target.arch == Target::X64;
  constexpr string_view names[] = {"__builtin_addressof",
                                   "__builtin_is_constant_evaluated",
                                   "__builtin_bit_cast",
                                   "__is_pointer_interconvertible_with_class",
                                   "__is_corresponding_member",
                                   "__builtin_frame_address",
                                   "__builtin_launder",
                                   "__builtin_offsetof",
                                   "__builtin_trap",
                                   "__builtin_unreachable"};
  return padding_builtin(name) || bit_builtin(name) || string_builtin(name) ||
         floating_builtin(name) || sync_builtin(name) || type_predicate(name) ||
         std::ranges::find(names, name) != std::end(names);
}
} // namespace cf::front
