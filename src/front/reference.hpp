#pragma once
#include "front/ast.hpp"

namespace cf::front {
inline bool includes_cv(Ty target, Ty source) {
  return (!source->is_const || target->is_const) &&
         (!source->is_volatile || target->is_volatile) &&
         (!source->is_unaligned || target->is_unaligned);
}
inline bool qualification_conversion(Ty from, Ty to) {
  if (!includes_cv(to, from))
    return false;
  if (from->plain == to->plain)
    return true;
  // [conv.qual] A difference at a deeper level requires const on
  // every intervening pointer, preventing writes of a more qualified
  // pointer through an alias such as const int**.
  if ((from->ptr() && to->ptr()) ||
      (from->member() && to->member() && from->record == to->record))
    return to->is_const && qualification_conversion(from->elem, to->elem);
  if (from->array() && to->array() && (from->count == to->count || !to->count))
    return qualification_conversion(from->elem, to->elem);
  return false;
}

// [conv.qual] A value conversion starts outside the decomposition.
// Top-level cv is immaterial, but every intermediate qualification
// (including a pointer-to-member component) still has to be safe.
inline bool qualification_value(Ty from, Ty to) {
  if (from->plain == to->plain)
    return true;
  if ((from->ptr() && to->ptr()) ||
      (from->member() && to->member() && from->record == to->record))
    return qualification_conversion(from->elem, to->elem);
  return from->array() && to->array() &&
         qualification_conversion(from->plain, to->plain);
}

// [conv.fctptr] Function signatures can lose noexcept without changing
// the parameter types, result, cv-qualifiers or ref-qualifier. This is
// also the pointer conversion used for reference compatibility.
inline bool function_compatible(TypeSystem &ty, Ty from, Ty to) {
  if (from->k != K::Fn || to->k != K::Fn)
    return false;
  return from == to ||
         (from->no_throw && !to->no_throw &&
          ty.signature(from, from->function_const, from->function_volatile,
                       from->function_ref, false) == to);
}

// [conv.mem] Compare the member types independently of the relationship
// between the classes that contain the members.
inline bool compatible_member_types(TypeSystem &ty, Ty from, Ty to) {
  if (from->member_function() || to->member_function())
    return function_compatible(ty, from->elem, to->elem);
  return qualification_conversion(from->elem, to->elem);
}

// [conv.qual] Similar types have matching qualification decompositions.
// An unknown array bound can match a known one at the same level.
// Pointer-to-member components must name the same class.
// [expr.const.cast] further requires identical array components.
inline bool similar_types(Ty a, Ty b, bool match_unknown_bounds = true) {
  while (a->plain != b->plain) {
    if (a->k != b->k)
      return false;
    if (a->array()) {
      if (a->count != b->count &&
          (!match_unknown_bounds || (a->count && b->count)))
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
