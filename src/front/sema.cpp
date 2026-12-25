#include "front/assignment.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/reference.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
bool includes_cv(Ty target, Ty source) {
  return (!source->is_const || target->is_const) &&
         (!source->is_volatile || target->is_volatile);
}
bool qualification_conversion(Ty from, Ty to) {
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
bool compatible_ptr(Ty a, Ty b) {
  if (!a->ptr() || !b->ptr())
    return false;
  return (b->elem->k == K::Void && a->elem->k != K::Fn &&
          includes_cv(b->elem, a->elem)) ||
         qualification_conversion(a->elem, b->elem);
}
Ty combined_type(TypeSystem &ty, Ty a, Ty b, bool outer) {
  bool c = a->is_const || b->is_const;
  bool v = a->is_volatile || b->is_volatile;
  if (a->plain == b->plain)
    return ty.qualify(a, c, v);
  if (a->ptr() && b->ptr()) {
    if (auto inner = combined_type(ty, a->elem, b->elem, false))
      return ty.qualify(ty.ptr(inner), true, v);
  }
  if (a->array() && b->array() && (!a->count || !b->count) &&
      a->elem->plain == b->elem->plain)
    return ty.qualify(a->count ? b : a, c, v);
  if (!outer)
    return nullptr;
  if (a->k == K::Fn || b->k == K::Fn) {
    if (a->k != b->k || a->no_throw == b->no_throw)
      return nullptr;
    if (b->no_throw)
      std::swap(a, b);
    if (ty.signature(a, a->function_const, a->function_volatile,
                     a->function_ref, false) == b)
      return b;
    return nullptr;
  }
  if (a->k == K::Void || b->k == K::Void)
    return ty.qualify(ty[K::Void], c, v);
  if (a->object() && b->object()) {
    if (a->record->offset_to(b->record, false) >= 0)
      return ty.qualify(b, c, v);
    if (b->record->offset_to(a->record, false) >= 0)
      return ty.qualify(a, c, v);
  }
  return nullptr;
}

// [expr.type] Form the composite pointer type first. Converting each
// operand subsequently performs access checks and base adjustments.
Ty composite_pointer(TypeSystem &ty, Expr left, Expr right) {
  Ty a = left->type, b = right->type;
  if (left->null_constant() && right->null_constant())
    return ty[K::Null];
  if (left->null_constant() && (b->ptr() || b->member()))
    return b->plain;
  if (right->null_constant() && (a->ptr() || a->member()))
    return a->plain;
  if (a->ptr() && b->ptr()) {
    if (auto t = combined_type(ty, a->elem, b->elem, true))
      return ty.ptr(t);
  }
  if (a->member() && b->member() &&
      (a->elem->plain == b->elem->plain ||
       (a->member_function() && b->member_function()))) {
    auto elem = combined_type(ty, a->elem, b->elem, true);
    if (elem && a->record->offset_to(b->record, false) >= 0)
      return ty.member(a->record, elem);
    if (elem && b->record->offset_to(a->record, false) >= 0)
      return ty.member(b->record, elem);
  }
  return nullptr;
}
bool invalid_enum_conversion(Ty a, Ty b) {
  if (b->k == K::Enum)
    std::swap(a, b);
  return a->k == K::Enum &&
         (b->real() || (b->k == K::Enum && a->plain != b->plain));
}
bool arithmetic(string_view s) {
  return s == "+" || s == "-" || s == "*" || s == "/";
}
bool comparison(string_view s) {
  return s == "==" || s == "!=" || s == "<" || s == ">" || s == "<=" ||
         s == ">=";
}
} // namespace
Expr Parser::decay(Expr e) {
  if (e->kind == N::MemberAccess && e->type->k == K::Fn)
    diagnostic(e->loc, "bound member function must be called", "E.member.call");
  if (e->kind == N::Function && e->fn) {
    if (e->fn->explicit_object())
      diagnostic(e->loc,
                 "use '&' and a qualified-id to form an explicit object "
                 "function pointer",
                 "E.object.address");
    if (e->bits != 2)
      require_access(*e->fn, e->loc);
    if (!unevaluated)
      require_body(e->fn, e->loc);
  }
  if (!e->type)
    diagnostic(e->loc, "expression has no deduced type");
  if (e->type->array() || e->type->k == K::Fn)
    return ctx.make(N::Address, e->loc, ty.decay(e->type), {e}, "decay");
  return e;
}
Expr Parser::address(Expr e, Loc loc) {
  if (e->bit_field())
    diagnostic(loc, "cannot take the address of a bit-field",
               "E.bitfield.address");
  if (e->kind == N::Function && e->fn) {
    if (e->bits != 2)
      require_access(*e->fn, loc, e->access_through);
    if (!unevaluated)
      require_body(e->fn, loc);
  }
  if (!e->lvalue && e->kind != N::Function && !e->xvalue)
    diagnostic(loc, "address-of requires an lvalue");
  return ctx.make(N::Address, loc, ty.ptr(e->type), {e}, "&");
}
Expr Parser::deref(Expr e, Loc loc) {
  e = decay(e);
  if (!e->type->ptr() || e->type->elem->k == K::Void)
    diagnostic(loc, "indirection requires a pointer to an object or function");
  auto result = ctx.make(N::Deref, loc, e->type->elem, {e}, "*");
  result->lvalue = true;
  return result;
}
// Test the final standard conversion independently of the implicit
// object. In particular, operator T&() can bind a reference without
// creating a temporary, even when the wrapper itself is a prvalue.
Function *Parser::conversion_function(Expr object, Ty target,
                                      bool explicit_cast,
                                      IntegralContext integral) {
  auto from = object->type;
  if (!from->object())
    return nullptr;
  auto dest = target && target->ref() ? target->elem : target;
  if (dest && from->plain == dest->plain)
    return nullptr;
  complete_class(from, object->loc);
  if (dest && dest->object() &&
      from->record->offset_to(dest->record, false) >= 0)
    return nullptr;
  // [class.conv.fct] A derived conversion hides a base conversion
  // only for the same conversion-type-id. Keep hiding local to the
  // inheritance path, and let invoke() perform the base adjustment.
  Overloads methods;
  auto collect = [&](auto &&visit, Record *r, vector<Ty> hidden) -> void {
    auto first = methods.size();
    for (auto method : r->methods)
      if (method->method() && method->non_object_parameters().empty() &&
          !method->ctor && !method->dtor &&
          method->name.contains("::operator ") &&
          method->name.ends_with("::operator " + method->result->name) &&
          (!method->pattern || method->pattern->conversion_type.empty()) &&
          std::ranges::find(hidden, method->result) == hidden.end())
        methods.push_back(method);
    // A specialization deduced for a different destination must not
    // participate as a non-template on a later call.
    auto conversions = r->name + "::operator";
    if (target && ctx.generic.contains(conversions)) {
      auto pattern = ctx.make(N::Unresolved, object->loc, target);
      for (auto method : specialize(conversions, {}, {pattern}, object->loc,
                                    nullptr, object, nullptr, !explicit_cast))
        if (std::ranges::find(hidden, method->result) == hidden.end())
          methods.push_back(method);
    }
    if (r->bases.empty())
      return;
    for (auto i = first; i < methods.size(); ++i)
      hidden.push_back(methods[i]->result);
    for (auto base : r->bases)
      visit(visit, base->type->record, hidden);
  };
  collect(collect, from->record, {});
  Overloads choices;
  Ty integer_type = nullptr;
  for (auto method : methods) {
    if (method->explicit_ctor && !explicit_cast)
      continue;
    auto result = method->result;
    auto type = result->ref() ? result->elem : result;
    if (method->explicit_ctor && type->plain != dest->plain)
      continue;
    // [over.match.ref] changed the set of permitted explicit results.
    // N4861 requires a reference result. N4950 admits a prvalue for an
    // rvalue reference. N5050 uses the conversion's value category.
    if (method->explicit_ctor && target->ref() && dest->k != K::Fn) {
      if (ctx.opt.dialect.year == 20 && !result->ref())
        continue;
      if (ctx.opt.dialect.year < 26 &&
          ((target->k == K::Ref) != (result->k == K::Ref)))
        continue;
    }
    if (!target && !type->scalar())
      continue;
    if (integral != IntegralContext::None) {
      // [conv.general] The permitted non-explicit conversion functions
      // must identify one target type before choosing an overload.
      bool alignment = integral == IntegralContext::Alignment;
      if ((!type->integral() &&
           !(type->k == K::Enum && (!type->scoped || !alignment))) ||
          !eligible(method))
        continue;
      if (integer_type && integer_type != type->plain)
        diagnostic(object->loc,
                   alignment ? "ambiguous conversion of alignment"
                             : "ambiguous conversion of switch condition",
                   alignment ? "E.align.operand" : "E.condition.switch");
      integer_type = type->plain;
    }
    choices.push_back(method);
  }
  if (choices.empty())
    return nullptr;
  return best_overload(choices, {}, object, false, nullptr, target)
      .value_or(nullptr);
}
bool Parser::better_standard_conversion(Expr arg, Ty first, Ty second) const {
  if (!arg->type && arg->kind == N::Init && arg->children.size() == 1)
    arg = arg->arg();
  if (arg->type && better_real_conversion(arg->type, first, second))
    return true;
  // Converting a null pointer constant does not add a qualification
  // conversion, so nullptr cannot break the tie between T* and const T*.
  if (!first->ptr() || !second->ptr() || !arg->type ||
      (!arg->type->ptr() && !arg->type->array()))
    return false;
  auto a = first->elem, b = second->elem;
  if (a == b)
    return false;
  if (qualification_conversion(a, b))
    return true;
  if (arg->type->elem->object() && a->object())
    return b->k == K::Void || (b->object() && a->plain != b->plain &&
                               a->record->offset_to(b->record, false) >= 0);
  return false;
}

int Parser::rank(Expr e, Ty to, bool user_conversion) {
  if (!e->type) {
    if (e->kind == N::Function || e->kind == N::Address ||
        e->kind == N::MemberAddress) {
      auto selected = select_address(e, to);
      if (!selected)
        return 99;
      if (!selected->implicit_object())
        return 0;
      auto actual = member_address_type(*selected);
      auto target = to->ref() ? to->elem : to;
      return actual == target->plain        ? 0
             : member_delta(actual, target) ? 1
                                            : 99;
    }
    if (e->kind != N::Init)
      return 99;
    auto target = to->ref() ? to->elem : to;
    complete_class(target, e->loc);
    if (target->array() && e->children.size() == 1) {
      auto item = e->children.front();
      if (item->type && item->type->array() &&
          target->elem->plain == item->type->elem->plain)
        return rank(item, to, user_conversion);
    }
    if (to->k == K::Ref && target->array() && !target->elem->is_const)
      return 99;
    if (target->object() &&
        target->plain->name.starts_with("std::initializer_list<") &&
        !target->record->fields.empty() &&
        target->record->fields[0]->type->ptr()) {
      // [over.ics.list] A temporary list cannot bind to a non-const
      // lvalue reference. A braced list object may bind directly.
      if (to->k == K::Ref && (!target->is_const || target->is_volatile)) {
        if (e->children.size() != 1 || !e->arg()->type ||
            e->arg()->type->plain != target->plain)
          return 99;
        return rank(e->arg(), to, user_conversion);
      }
      auto elem = target->record->fields[0]->type->elem;
      int worst = 0;
      for (auto arg : e->children)
        worst = std::max(worst, rank(arg, elem, user_conversion));
      return worst;
    }
    // [over.ics.list] The list has no type of its own. A scalar
    // parameter uses its single element's conversion, or the identity
    // sequence for an empty list. A class may require a constructor.
    const auto &items = e->children;
    if (to->k == K::Ref && !target->array() &&
        (!target->is_const || target->is_volatile)) {
      if (items.size() != 1 || !items.front()->type)
        return 99;
      return rank(items.front(), to, user_conversion);
    }
    if (target->array()) {
      if ((!target->count && items.empty()) ||
          (target->count && items.size() > size_t(target->count)))
        return 99;
      int worst = 0;
      for (auto item : items)
        worst = std::max(worst, rank(item, target->elem, user_conversion));
      if (items.size() < size_t(target->count)) {
        Node empty{N::Init, e->loc};
        worst = std::max(worst, rank(&empty, target->elem, user_conversion));
      }
      return worst;
    }
    if (!target->object()) {
      if (items.empty())
        return 0;
      if (items.size() != 1 ||
          (items.front()->kind == N::Init && !items.front()->type))
        return 99;
      return rank(items.front(), to, user_conversion);
    }
    Depth guard(*this);
    auto &record = *target->record;
    auto single = items.size() == 1 ? items.front() : nullptr;
    auto related = [&] {
      if (!single || !single->type || !single->type->object())
        return false;
      complete_class(single->type, e->loc);
      return single->type->plain == target->plain ||
             base_offset(single->type->record, &record) >= 0;
    };
    if (record.aggregate()) {
      if (related())
        return rank(single, to, user_conversion);
      return aggregate_viable(record, e) ? 4 : 99;
    }
    if (e->text == "designated")
      return 99;
    auto name = record.name + "::" + unqualified(record.name);
    if (candidates(name).empty() && !ctx.generic.contains(name) &&
        record.inherited_bases.empty()) {
      if (related())
        return rank(single, to, user_conversion);
      return items.empty() ? 4 : 99;
    }
    // [over.ics.list] An initializer-list constructor is preferred even
    // for a single element of the same class. In phase two the implicit
    // copy and move operations participate for a related source.
    if (!initializer_list_candidates(name, e).empty())
      return 4;
    if (related())
      return rank(single, to, user_conversion);
    auto set = functions(name, items, e->loc);
    auto best = best_overload(set, items, nullptr);
    // An ambiguous conversion sequence or a deleted constructor stays
    // in the outer set. Diagnose it only if that candidate wins.
    return !best && best.error().kind == OverloadFailure::NoMatch ? 99 : 4;
  }
  Ty from = e->type;
  bool reference = to->ref();
  if (user_conversion && reference && from->object() &&
      conversion_function(e, to))
    return 4;
  if (to->ref()) {
    auto t = to->elem;
    bool same = similar_types(from, t);
    bool derived = from->object() && t->object() &&
                   base_offset(from->record, t->record) >= 0;
    bool mutable_ref = to->k == K::Ref && (!t->is_const || t->is_volatile);
    if (same || derived) {
      if (to->k == K::RRef && e->lvalue && from->k != K::Fn)
        return 99;
      if (mutable_ref && !e->lvalue && from->k != K::Fn)
        return 99;
      if (!includes_cv(t, from) || (same && !qualification_conversion(from, t)))
        return 99;
      return same ? int(from != t) : 2;
    }
    // A conversion to an unrelated type can materialize a new object.
    // Only an rvalue reference or a non-volatile const lvalue reference
    // can bind to it.
    if (mutable_ref)
      return 99;
    to = t;
  }
  if (from->plain == to->plain)
    return 0;
  from = ty.decay(from);
  if (from->plain == to->plain)
    return 0;
  if (to->k == K::Bool && (from->ptr() || from->member() || from->k == K::Null))
    return 3;
  if (to->member() && from->member() && member_delta(from, to))
    return 2;
  if ((to->ptr() || to->member() || to->k == K::Null) && e->null_constant())
    return 2;
  if (to->ptr() && to->elem->k == K::Fn && from->object() &&
      from->record->captureless) {
    if (auto it = ctx.generic.find(from->record->name + "::operator()");
        it != ctx.generic.end())
      return std::ranges::any_of(it->second,
                                 [](auto def) { return !def->explicit_object; })
                 ? 4
                 : 99;
    for (auto f : from->record->methods)
      if (!f->explicit_object() &&
          (f->type(ty) == to->elem ||
           (f->no_throw && ty.signature(f->type(ty), false, false, K::Void,
                                        false) == to->elem)))
        return 4;
    return 99;
  }
  if (to->object() && from->object())
    complete_class(from, e->loc);
  if (from->ptr() && to->ptr() && from->elem->object() && to->elem->object() &&
      from->elem->plain != to->elem->plain)
    complete_class(from->elem, e->loc);
  if (to->object() && from->object() &&
      base_offset(from->record, to->record) >= 0)
    return 2;
  if (from->ptr() && to->ptr() && from->elem->object() && to->elem->object() &&
      (!from->elem->is_const || to->elem->is_const) &&
      (!from->elem->is_volatile || to->elem->is_volatile) &&
      base_offset(from->elem->record, to->elem->record) >= 0)
    return 2;
  if (from->ptr() && to->ptr() && from->elem->k == K::Fn &&
      from->elem->no_throw &&
      ty.signature(from->elem, false, false, K::Void, false) == to->elem)
    return 1;
  if (compatible_ptr(from, to))
    return to->elem->k == K::Void ? 2 : 1;
  if (from->number() && to->number() && to->k != K::Enum) {
    // [conv.double] Only two standard floating-point types permit
    // implicit conversion to a lower rank. A static_cast can still
    // request the narrowing conversion explicitly.
    if (from->real() && to->real() &&
        (from->extended_real() || to->extended_real()) &&
        from->rank() > to->rank())
      return 99;
    if (ty.promote(e) == to->plain ||
        (from->k == K::Float && to->k == K::Double))
      return 1;
    return 2;
  }
  if (!user_conversion)
    return 99;
  // The reference candidate set was already tested with its actual
  // binding category. Retrying after stripping the reference would let
  // operator T&() bind to T&& via an invented copy ([dcl.init.ref]).
  if (!reference && from->object() && conversion_function(e, to))
    return 4;
  complete_class(to, e->loc);
  if (to->object() && !to->incomplete()) {
    const auto &record = to->record->name;
    auto set = converting_constructors(record + "::" + unqualified(record), {e},
                                       e->loc);
    if (best_overload(set, {e}, nullptr, false))
      return 4;
  }
  return 99;
}
Expr Parser::convert(Expr e, Ty to, bool explicit_cast) {
  Depth guard(*this);
  if (!e || !to)
    error("missing operand or type");
  if (e->kind == N::Init && !e->type) {
    auto init = initialize(to, e, true);
    if (!explicit_cast && init->kind == N::Construct && init->fn &&
        init->fn->explicit_ctor)
      diagnostic(e->loc, "explicit constructor in copy-list-initialization",
                 "E.init.explicit");
    return init;
  }
  if (!e->type && (e->kind == N::Function || e->kind == N::Address ||
                   e->kind == N::MemberAddress)) {
    auto f = select_address(e, to);
    if (!f) {
      if (e->kind == N::MemberAddress && !(to->ref() ? to->elem : to)->ptr())
        diagnostic(e->loc, "cannot select an overloaded member function",
                   "E.member.address");
      diagnostic(e->loc, "target type does not select a unique function",
                 "E.overload.address");
    }
    e = resolved_address(e, f);
  }
  if (!e->type)
    diagnostic(e->loc, "cannot convert an unresolved expression");
  auto loc = e->loc;
  if (to->k == K::Void && explicit_cast)
    return ctx.make(N::Cast, loc, to, {e});
  if (e->type->object())
    if (auto f = conversion_function(e, to, explicit_cast))
      return convert(invoke(f, {}, e, loc), to);
  if (to->ref()) {
    Ty t = to->elem;
    if (rank(e, to) >= 99 && !explicit_cast)
      diagnostic(loc,
                 "cannot bind '" + to->name + "' to '" + e->type->name + "'",
                 "E.type.reference");
    if (e->bit_field()) {
      if (to->k == K::Ref && (!t->is_const || t->is_volatile))
        diagnostic(loc, "cannot bind a mutable reference to a bit-field",
                   "E.bitfield.reference");
      // A const reference observes a temporary copy of the field.
      e = ctx.make(N::Cast, loc, e->type->plain, {e}, "value");
    }
    // C++20 allows a known-bound array to bind to a reference to an
    // unknown-bound array. Keep the bound for temporary materialization.
    if (t->array() && !t->count && e->type->array())
      t = ty.array(t->elem, e->type->count, loc);
    // A qualification adjustment can bind to the original pointer
    // object. Materializing a pointer copy would lose later writes.
    if ((e->lvalue || e->xvalue) && e->type->plain != t->plain &&
        similar_types(e->type, t) && qualification_conversion(e->type, t)) {
      auto qualified = ctx.make(N::Cast, loc, t, {e}, "reference");
      qualified->lvalue = e->lvalue;
      qualified->xvalue = e->xvalue;
      e = qualified;
    } else if (e->type->plain != t->plain)
      e = convert(e, t, explicit_cast);
    if (!e->lvalue && !e->xvalue) {
      // [conv.rval] The conversion may itself produce the prvalue.
      require_destructor(t, loc);
      e = ctx.make(N::Construct, loc, t, {e}, "temporary");
      e->xvalue = true;
    }
    if (explicit_cast) {
      auto n = ctx.make(N::Cast, loc, t, {e}, "reference");
      n->lvalue = to->k == K::Ref;
      n->xvalue = !n->lvalue;
      return n;
    }
    return e;
  }
  // Constructor overload resolution can bind a reference to the source
  // array or function. Parameter conversion performs decay when needed.
  if (!to->object())
    e = decay(e);
  Ty from = e->type;
  bool pointer_pair = to->ptr() && from->ptr();
  Ty src = pointer_pair ? from->elem : from;
  Ty dst = pointer_pair ? to->elem : to;
  if (src->object() && dst->object() && src->plain != dst->plain) {
    // Determine the subobject displacement before falling back to
    // conversion ranking. A later viable conversion alone would lose it.
    complete_class(src, loc);
    if (explicit_cast)
      complete_class(dst, loc);
    int delta = base_offset(src->record, dst->record);
    if (delta >= 0 && (!pointer_pair || !src->is_const || dst->is_const))
      return base_cast(e, to, delta);
    if (explicit_cast) {
      int down = base_offset(dst->record, src->record);
      if (down >= 0 && dst->record->virtual_at(down))
        diagnostic(loc, "static downcast through a virtual base",
                   "E.cast.virtual-base");
      if (down >= 0)
        return base_cast(e, to, -down);
    }
    if (delta < -1)
      diagnostic(loc, "ambiguous or inaccessible base '" + dst->name + "'",
                 "E.class.conversion");
  }
  if (to->object() && from->plain == to->plain)
    return e;
  if (from->object() && from->record->captureless && to->ptr() &&
      to->elem->k == K::Fn)
    return lambda_pointer(e, to);
  if (to->object())
    return construct(to, {e}, loc, !explicit_cast);
  if (from->member() || to->member())
    return convert_member(e, to, explicit_cast);
  if (rank(e, to) >= 99 &&
      !(explicit_cast && from->scalar() && to->scalar() && from->k != K::Info &&
        to->k != K::Info &&
        !((from->real() && to->ptr()) || (from->ptr() && to->real()))))
    diagnostic(loc, "cannot convert '" + from->name + "' to '" + to->name + "'",
               "E.type.conversion");
  if (from == to && !explicit_cast)
    return e;
  if (e->kind == N::Literal &&
      !ir::floating_effect(ir::Cast, from->ir_type(), to->ir_type())) {
    auto n = ir::evaluate(ir::Cast, from->ir_type(), to->ir_type(), e->bits);
    if (n)
      return ctx.literal(loc, to->plain, *n);
  }
  return ctx.make(N::Cast, loc, to->plain, {e},
                  explicit_cast ? "explicit" : "implicit");
}
void Parser::modifiable(Expr value, Loc loc) {
  if (!value->type || !value->lvalue || value->type->array() ||
      value->type->is_const || value->type->k == K::Fn)
    diagnostic(loc, "expression is not a modifiable lvalue", "E.type.modify");
}
Expr Parser::unary(string op, Expr e, Loc loc, bool post) {
  if (!e->type && op == "&" && e->kind == N::Function)
    return ctx.make(N::Address, loc, nullptr, {e}, op);
  if (!e->type)
    diagnostic(loc, "unresolved unary operand");
  if (e->type->object() || e->type->k == K::Enum)
    if (auto result =
            overload_operator(op, e, post ? literal(loc, 0) : nullptr, loc))
      return result;
  if (op == "+" && e->type->object() && e->type->record->captureless &&
      !ctx.generic.contains(e->type->record->name + "::operator()") &&
      e->type->record->methods.size() == 1)
    return lambda_pointer(e,
                          ty.ptr(e->type->record->methods.front()->type(ty)));
  if (op == "&")
    return address(e, loc);
  if (op == "*")
    return deref(e, loc);
  if (op == "++" || op == "--") {
    if (e->type->ptr())
      complete_class(e->type->elem, loc);
    modifiable(e, loc);
    if ((!e->type->number() && !e->type->ptr()) || e->type->k == K::Bool ||
        (e->type->ptr() && e->type->elem->incomplete()))
      diagnostic(loc, "invalid increment or decrement");
    auto n = ctx.make(N::Update, loc, e->type, {e}, op);
    n->bits = post;
    n->lvalue = !post;
    return n;
  }
  e = decay(e);
  if (op == "!")
    return ctx.make(N::Unary, loc, ty[K::Bool], {boolean(e)}, op);
  if (op == "+" && e->type->ptr())
    return e;
  if (!e->type->number() || (op == "~" && e->type->real()))
    diagnostic(loc, "invalid operand to '" + op + "'");
  auto t = ty.promote(e);
  return ctx.make(N::Unary, loc, t, {convert(e, t)}, op);
}
Expr Parser::binary(string op, Expr a, Expr b, Loc loc) {
  Depth guard(*this);
  // [over.over] An operand naming an overload set may acquire a
  // function type from the corresponding parameter of an operator.
  // Let overload resolution try those targets before requiring two
  // concrete types for a built-in operation.
  if (!a->type || !b->type) {
    auto class_or_enum = [](Ty t) {
      return t && (t->object() || t->k == K::Enum);
    };
    if (op != ".*" && (class_or_enum(a->type) || class_or_enum(b->type)))
      if (auto result = overload_operator(op, a, b, loc))
        return result;
    diagnostic(loc, "unresolved operand to '" + op + "'");
  }
  if (op == ".*" || op == "->*") {
    if (op == "->*" && (a->type->object() || b->type->object()))
      if (auto result = overload_operator(op, a, b, loc))
        return result;
    return bind_member(a, b, op == "->*", loc);
  }
  if (a->type->object() || b->type->object() || a->type->k == K::Enum ||
      b->type->k == K::Enum) {
    if (auto result = overload_operator(op, a, b, loc))
      return result;
  }
  if (op == ",") {
    auto e = ctx.make(N::Binary, loc, b->type, {a, b}, op);
    e->lvalue = b->lvalue;
    e->xvalue = b->xvalue;
    return e;
  }
  if (op == "&&" || op == "||")
    return ctx.make(N::Binary, loc, ty[K::Bool], {boolean(a), boolean(b)}, op);
  if (a->type->object())
    if (auto f = conversion_function(a, nullptr))
      a = invoke(f, {}, a, loc);
  if (b->type->object())
    if (auto f = conversion_function(b, nullptr))
      b = invoke(f, {}, b, loc);
  if (op == "<=>" && a->type->array() && b->type->array())
    diagnostic(loc, "three-way comparison of two arrays", "E.compare.operands");
  a = decay(a);
  b = decay(b);
  // [expr.add] Both pointer offsets and built-in subscripts accept an
  // unscoped enumeration. User-defined operators have already been tried.
  auto offset = [](Ty t) {
    return t->integral() || (t->k == K::Enum && !t->scoped);
  };
  if (op == "+" && b->type->ptr() && offset(a->type))
    std::swap(a, b);
  Ty x = a->type, y = b->type;
  if ((op == "==" || op == "!=") && x->k == K::Info && y->k == K::Info)
    return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
  if (op == "<=>") {
    if (x->k == K::Enum && x->plain == y->plain)
      return binary(op, convert(a, x->elem, true), convert(b, y->elem, true),
                    loc);
    if ((x->k == K::Bool) != (y->k == K::Bool))
      diagnostic(loc, "three-way comparison mixes bool and another type",
                 "E.compare.operands");
    if (x->ptr() && y->ptr() && x->elem->k != K::Fn && y->elem->k != K::Fn) {
      auto composite = composite_pointer(ty, a, b);
      if (!composite)
        diagnostic(loc, "incompatible pointer operands to <=>",
                   "E.compare.operands");
      a = convert(a, composite);
      b = convert(b, composite);
    } else if (x->number() && y->number() && !invalid_enum_conversion(x, y)) {
      auto common = ty.common(x, y);
      // [expr.spaceship] permits the integral-to-floating case even
      // when list-initialization would call that conversion narrowing.
      a = initialize(common, a, !common->real());
      b = initialize(common, b, !common->real());
    } else
      diagnostic(loc, "invalid operands to three-way comparison",
                 "E.compare.operands");
    auto category =
        a->type->real() ? "std::partial_ordering" : "std::strong_ordering";
    if (!ctx.names.contains(category) || ctx.names.at(category)->incomplete())
      diagnostic(loc, string("include <compare> before using ") + category,
                 "E.compare.header");
    auto code = ctx.make(N::Binary, loc, ty[K::Int], {a, b}, op);
    auto tag = ctx.names.find("std::__cf::Order");
    if (tag == ctx.names.end() || !tag->second->object() ||
        tag->second->record->fields.size() != 1 ||
        tag->second->record->fields[0]->type != ty[K::Int])
      diagnostic(loc, "invalid comparison category declaration",
                 "E.compare.header");
    auto value = ctx.make(N::Init, loc, tag->second, {code});
    return construct(ctx.names.at(category), {value}, loc);
  }
  if ((op == "+" || op == "-") && x->ptr())
    complete_class(x->elem, loc);
  if ((op == "+" || op == "-") && x->ptr() && !x->elem->incomplete()) {
    if (offset(y))
      return ctx.make(N::Binary, loc, x->plain, {a, convert(b, ty.diff_type())},
                      op);
    if (op == "-" && y->ptr() && x->elem->plain == y->elem->plain)
      return ctx.make(N::Binary, loc, ty.diff_type(), {a, b}, op);
  }
  if ((op == "==" || op == "!=") && (x->member() || y->member())) {
    auto composite = composite_pointer(ty, a, b);
    if (!composite)
      diagnostic(loc, "incompatible member pointer comparison",
                 "E.member.compare");
    a = convert(a, composite);
    b = convert(b, composite);
    return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
  }
  if (comparison(op) &&
      (x->ptr() || y->ptr() || x->k == K::Null || y->k == K::Null)) {
    auto composite = composite_pointer(ty, a, b);
    if (!composite || ((!x->ptr() || !y->ptr()) && op != "==" && op != "!="))
      diagnostic(loc, "comparison between incompatible pointer types");
    a = convert(a, composite);
    b = convert(b, composite);
    return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
  }
  if (comparison(op) && x->k == K::Enum && x->plain == y->plain)
    return ctx.make(N::Binary, loc, ty[K::Bool], {a, b}, op);
  if (!x->number() || !y->number() ||
      ((x->real() || y->real()) && !arithmetic(op) && !comparison(op)))
    diagnostic(loc,
               "invalid operands '" + x->name + "' and '" + y->name + "' to '" +
                   op + "'",
               "E.type.binary");
  if (op != "<<" && op != ">>" && ctx.opt.dialect.year >= 26 &&
      invalid_enum_conversion(x, y))
    diagnostic(
        loc,
        "invalid enumeration operands to usual arithmetic conversions in C++26",
        "E.type.enum.arithmetic");
  auto t = op == "<<" || op == ">>" ? ty.promote(a)
                                    : ty.common(ty.promote(a), ty.promote(b));
  return ctx.make(N::Binary, loc, comparison(op) ? ty[K::Bool] : t,
                  {convert(a, t), convert(b, t)}, op);
}
Expr Parser::assign(string op, Expr a, Expr b, Loc loc) {
  if (op != "=" && a->type &&
      (a->type->object() || a->type->k == K::Enum ||
       (b->type && (b->type->object() || b->type->k == K::Enum)))) {
    if (auto result = overload_operator(op, a, b, loc))
      return result;
  }
  if (op == "=" && a->type && a->type->object()) {
    complete_class(a->type, loc);
    auto methods = functions(a->type->plain->name + "::operator" + op, {b}, loc,
                             nullptr, nullptr, a);
    if (!methods.empty()) {
      AssignmentCandidates set(ty, a->type, std::move(methods));
      auto selected = resolve(set.all(), {b}, a, loc, op);
      if (!set.implicit(selected)) {
        // A defaulted trivial assignment has the same lifetime effects
        // as an implicit one, including on a union member in the lhs.
        if (!selected->defaulted || !transfer_member(*selected) || !b->type)
          return invoke(selected, {b}, a, loc);
        auto plan = transfer_for(a->type, true, !b->lvalue, b->type->is_const);
        if (!plan.trivial || plan.selected != selected)
          return invoke(selected, {b}, a, loc);
        require_access(*selected, loc, a->type->record);
      }
    }
  }
  // An unqualified implicit assignment operator also accepts an rvalue
  // object. Built-in assignment still requires a modifiable lvalue.
  if (op != "=" || !a->type || !a->type->object() || a->type->is_const)
    modifiable(a, loc);
  if (op != "=")
    b = binary(op.substr(0, op.size() - 1), a, b, loc);
  auto rhs = convert(b, a->type);
  auto e = ctx.make(N::Assign, loc, a->type, {a, rhs}, op);
  if (a->type->object())
    prepare_transfer(a->type, true, !rhs->lvalue, rhs->type->is_const, loc, e);
  e->lvalue = true;
  return e;
}
Expr Parser::conditional(Expr cond, Expr yes, Expr no, Loc loc) {
  if (!yes->type || !no->type)
    diagnostic(loc, "untyped operand to conditional");
  if (yes->kind == N::Throw || no->kind == N::Throw) {
    auto other = yes->kind == N::Throw ? no : yes;
    auto result =
        ctx.make(N::Conditional, loc, other->type, {boolean(cond), yes, no});
    result->lvalue = other->lvalue;
    result->xvalue = other->xvalue;
    return result;
  }
  auto a = yes->type, b = no->type;
  if ((a->k == K::Void) != (b->k == K::Void))
    diagnostic(loc, "only one conditional operand has type void",
               "E.type.conditional");
  bool glvalues = (yes->lvalue && no->lvalue) || (yes->xvalue && no->xvalue);
  bool classes = a->object() || b->object();
  bool value_conversion = false;
  if (a != b && (classes || (glvalues && a->plain == b->plain))) {
    // [expr.cond] Try the two directions before performing either
    // conversion. A reference target must bind directly.
    auto target = [&](Expr from, Expr to) -> Ty {
      auto x = from->type, y = to->type;
      if (to->lvalue || to->xvalue) {
        Ty ref = ty.ref(y, to->xvalue);
        auto compatible = [&](Ty t) {
          return includes_cv(y, t) &&
                 (t->plain == y->plain ||
                  (t->object() && y->object() &&
                   t->record->offset_to(y->record, false) != -1));
        };
        if (compatible(x) && (to->lvalue ? from->lvalue : !from->lvalue))
          return ref;
        if (auto f = conversion_function(from, ref))
          if (f->result->k == ref->k && compatible(f->result->elem))
            return ref;
      }
      if (!classes)
        return nullptr;
      if (x->plain == y->plain)
        return includes_cv(y, x) ? y : nullptr;
      if (x->object() && y->object() &&
          x->record->offset_to(y->record, false) != -1)
        return ty.qualify(y->plain, x->is_const, x->is_volatile);
      auto value = ty.decay(y);
      return rank(from, value) < 99 ? value : nullptr;
    };
    auto to_b = target(yes, no), to_a = target(no, yes);
    if (to_a && to_b)
      diagnostic(loc, "both conditional operands convert to each other",
                 "E.type.conditional");
    if (auto dest = to_a ? to_a : to_b) {
      auto &arm = to_a ? no : yes;
      arm = convert(arm, dest);
      value_conversion = !dest->ref();
      if (dest->ref() && arm->type != dest->elem) {
        arm = ctx.make(N::Cast, arm->loc, dest->elem, {arm}, "reference");
        arm->lvalue = dest->k == K::Ref;
        arm->xvalue = !arm->lvalue;
      }
    }
  }
  Ty t = yes->type;
  bool same = !value_conversion && t == no->type;
  bool lvalue = same && yes->lvalue && no->lvalue;
  bool xvalue = same && yes->xvalue && no->xvalue;
  if (!lvalue && !xvalue) {
    if (yes->type != no->type && classes) {
      for (auto arm : {&yes, &no})
        if (auto f = conversion_function(*arm, nullptr))
          *arm = invoke(f, {}, *arm, (*arm)->loc);
    }
    yes = decay(yes);
    no = decay(no);
    t = yes->type;
    auto u = no->type;
    if (t->plain == u->plain)
      t = t->object() ? ty.qualify(t, u->is_const, u->is_volatile) : t->plain;
    else if (t->number() && u->number()) {
      if (ctx.opt.dialect.year >= 26 && invalid_enum_conversion(t, u))
        diagnostic(loc, "invalid enumeration operands to conditional in C++26",
                   "E.type.enum.arithmetic");
      t = ty.common(t, u);
    } else if (auto composite = composite_pointer(ty, yes, no))
      t = composite;
    else
      diagnostic(loc, "incompatible conditional operands",
                 "E.type.conditional");
    if (t->object()) {
      // [expr.cond] Both operands must be able to initialize the result
      // object. Select and check a transfer from each glvalue here so its
      // constructor body is available when the chosen arm is lowered.
      yes = initialize(t, yes);
      no = initialize(t, no);
    } else if (t->k != K::Void) {
      yes = convert(yes, t);
      no = convert(no, t);
    }
  }
  auto e = ctx.make(N::Conditional, loc, t, {boolean(cond), yes, no});
  e->lvalue = lvalue;
  e->xvalue = xvalue;
  return e;
}
} // namespace cf::front
