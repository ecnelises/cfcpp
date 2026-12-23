#pragma once
#include "front/ast.hpp"

namespace cf::front {
// [conv.qual] Similar types have matching qualification decompositions.
// An unknown array bound can match a known one at the same level.
// Pointer-to-member components must name the same class.
inline bool similar_types(Ty a, Ty b) {
  while (a->plain != b->plain) {
    if (a->k != b->k)
      return false;
    if (a->array()) {
      if (a->count && b->count && a->count != b->count)
        return false;
    } else if (a->member()) {
      if (a->record != b->record)
        return false;
    } else if (!a->ptr())
      return false;
    a = a->elem;
    b = b->elem;
  }
  return true;
}
} // namespace cf::front
