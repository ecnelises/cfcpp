#pragma once
#include "front/ast.hpp"

namespace cf::front {
// [dcl.init.string] Only character arrays give a single braced string
// the same meaning as an unbraced string. A pointer array, for example,
// uses the literal as its first element initializer.
inline bool character_array(Ty type) {
  return type->array() && type->elem->k >= K::Char && type->elem->k <= K::WChar;
}
inline bool string_compatible(Ty array, Ty literal, int year) {
  if (!character_array(array))
    return false;
  auto dest = array->elem->k;
  auto source = literal->elem->k;
  return dest == source ||
         (source == K::Char && (dest == K::SChar || dest == K::UChar)) ||
         (year >= 23 && source == K::Char8 &&
          (dest == K::Char || dest == K::UChar));
}
} // namespace cf::front
