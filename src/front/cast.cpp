#include "front/parser.hpp"
#include "front/reference.hpp"

namespace cf::front {
namespace {
// Compare the cv components of the common part of both qualification
// decompositions. Changing a nested component requires const at each
// intervening pointer level, even when the ultimate types differ.
bool preserves_qualification(Ty from, Ty to) {
  bool intervening_const = true;
  for (;;) {
    if ((from->is_const && !to->is_const) ||
        (from->is_volatile && !to->is_volatile))
      return false;
    if (!intervening_const && (from->is_const != to->is_const ||
                               from->is_volatile != to->is_volatile))
      return false;
    if (!(from->ptr() || from->member() || from->array()) ||
        !(to->ptr() || to->member() || to->array()))
      return true;
    intervening_const &= to->is_const || to->array();
    from = from->elem;
    to = to->elem;
  }
}
bool reinterpret_value(Ty from, Ty to, bool ms_extensions) {
  if (from->ptr() && to->ptr())
    return preserves_qualification(from->elem, to->elem);
  if (from->member() && to->member())
    return from->member_function() == to->member_function() &&
           preserves_qualification(from->elem, to->elem);
  if ((from->ptr() || from->k == K::Null) && to->integral())
    // Microsoft permits explicit pointer truncation (e.g. in BaseTsd.h).
    // Keep the standard width check in the default language mode.
    return to->size() >= from->size() || (ms_extensions && to->k != K::Bool);
  if (from->integral() || from->k == K::Enum)
    return to->ptr() || from->plain == to->plain;
  return false;
}
} // namespace

// [expr.static.cast] Additional reference cases after ordinary binding
// and direct conversion functions have been tried. A cast can change
// value category or reverse a base conversion, but cannot drop cv.
bool Parser::static_reference(Expr value, Ty target) {
  auto from = value->type;
  auto to = target->elem;
  if (!includes_cv(to, from) || (target->k == K::Ref && !value->lvalue))
    return false;
  if (similar_types(from, to))
    return target->k == K::RRef && value->lvalue &&
           qualification_conversion(from, to);
  if (!from->object() || !to->object())
    return false;
  complete_class(to, value->loc);
  if (base_offset(to->record, from->record) >= 0)
    return true; // The adjustment rejects a virtual base.
  return target->k == K::RRef && value->lvalue &&
         base_offset(from->record, to->record) >= 0;
}

Expr Parser::named_cast(const Token &op, Expr value, Ty target) {
  auto loc = op.loc;
  if (op.is("static_cast")) {
    // An unresolved overload set acquires its type in convert().
    if (value->type &&
        ((target->ptr() && value->type->integral() &&
          !value->null_constant()) ||
         (target->integral() && target->k != K::Bool && value->type->ptr())))
      diagnostic(loc, "invalid static_cast involving a pointer");
    require_destructor(target, loc);
    // [expr.static.cast] A cast to a class value performs direct
    // initialization, including when the source is a glvalue of that
    // same class. Preserving its category can leak a dangling reference
    // through a decltype(auto) return.
    if (target->object())
      return construct(target, {value}, loc);
    return convert(value, target, Conversion::StaticCast);
  }

  bool qualify = op.is("const_cast");
  bool reference = target->ref();
  if (!reference)
    value = decay(value);
  Ty from = value->type;
  Ty to = reference ? target->elem : target->plain;
  bool valid = false;
  if (reference && from && !value->bit_field()) {
    if (qualify) {
      valid = from->k != K::Fn && similar_types(from, to, false) &&
              (value->lvalue ||
               (target->k == K::RRef && (value->xvalue || from->aggregate())));
      if (valid && !value->lvalue && !value->xvalue) {
        require_destructor(from, loc);
        value = ctx.make(N::Construct, loc, from, {value}, "temporary");
        value->xvalue = true;
      }
    } else {
      valid =
          (value->lvalue || value->xvalue) && preserves_qualification(from, to);
    }
  } else if (!reference && from) {
    if (qualify)
      valid = ((from->ptr() && from->elem->k != K::Fn) ||
               (from->member() && !from->member_function())) &&
              similar_types(from, to, false);
    else
      valid = reinterpret_value(from, to, ctx.opt.ms_extensions);
    // [expr.reinterpret.cast] requires a round trip. The Microsoft
    // single-inheritance representation cannot retain an adjustment
    // or a virtual slot. Diagnose both directions as cl does, before
    // lowering a copy that would truncate the value or overrun it.
    if (valid && !qualify && from->member() &&
        (from->size() != to->size() || from->ms_member != to->ms_member))
      diagnostic(loc,
                 "cannot reinterpret member pointers with "
                 "different representations on Microsoft x64",
                 "E.cast.reinterpret");
  }
  if (!valid)
    diagnostic(loc,
               "invalid " + op.text + " from '" +
                   (from ? from->name : "<overload>") + "' to '" +
                   target->name + "'",
               qualify ? "E.cast.const" : "E.cast.reinterpret");

  // Neither operation invokes a user conversion or adjusts to a base.
  // A reference result denotes the original storage at the same address.
  auto cast =
      ctx.make(N::Cast, loc, to, {value}, qualify ? "const" : "reinterpret");
  cast->lvalue = reference && (target->k == K::Ref || to->k == K::Fn);
  cast->xvalue = reference && !cast->lvalue;
  return cast;
}
} // namespace cf::front
