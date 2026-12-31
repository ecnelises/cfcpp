#include "front/assignment.hpp"
#include "front/parser.hpp"
#include "front/partial.hpp"
#include "front/reference.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
namespace {
bool compatible_ptr(Ty a, Ty b) {
  if (!a->ptr() || !b->ptr())
    return false;
  // Microsoft __unaligned describes accesses through a typed pointer.
  // Converting to void* imposes no alignment, but still preserves cv.
  if (b->elem->k == K::Void)
    return a->elem->k != K::Fn && (!a->elem->is_const || b->elem->is_const) &&
           (!a->elem->is_volatile || b->elem->is_volatile);
  return qualification_value(a, b);
}
// [temp.deduct.conv, over.ics.user] After substituting defaults and
// non-deduced operands the result still has to match the destination.
// Only exact matches, including qualification and function pointer
// conversions, can follow a conversion function template.
bool conversion_template_result(TypeSystem &ty, Ty from, Ty to) {
  if (from->ref())
    from = from->elem;
  if (to->ref())
    to = to->elem;
  else
    from = ty.decay(from);
  if (qualification_value(from, to))
    return true;
  if (!(from->ptr() && to->ptr()) &&
      !(from->member() && to->member() && from->record == to->record))
    return false;
  return function_compatible(ty, from->elem, to->elem);
}

Ty combined_type(TypeSystem &ty, Ty a, Ty b, bool outer) {
  bool c = a->is_const || b->is_const;
  bool v = a->is_volatile || b->is_volatile;
  bool u = a->is_unaligned || b->is_unaligned;
  if (a->plain == b->plain)
    return ty.qualify(a, c, v, u);
  if (a->ptr() && b->ptr()) {
    if (auto inner = combined_type(ty, a->elem, b->elem, false))
      return ty.qualify(ty.ptr(inner), true, v, u);
  }
  if (a->array() && b->array() && (!a->count || !b->count) &&
      a->elem->plain == b->elem->plain)
    return ty.qualify(a->count ? b : a, c, v, u);
  if (!outer)
    return nullptr;
  if (a->k == K::Fn || b->k == K::Fn) {
    if (function_compatible(ty, a, b))
      return b;
    return function_compatible(ty, b, a) ? a : nullptr;
  }
  if (a->k == K::Void || b->k == K::Void)
    return ty.qualify(ty[K::Void], c, v, u);
  if (a->object() && b->object()) {
    if (a->record->offset_to(b->record, false) >= 0)
      return ty.qualify(b, c, v, u);
    if (b->record->offset_to(a->record, false) >= 0)
      return ty.qualify(a, c, v, u);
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
// A reference can bind the selected function directly, without either
// taking its address explicitly or performing function-to-pointer decay.
void Parser::use_function(Expr e, const Loc &loc, bool address_of) {
  if (e->kind != N::Function || !e->fn)
    return;
  if (!address_of && e->fn->explicit_object())
    diagnostic(loc,
               "use '&' and a qualified-id to form an explicit object "
               "function pointer",
               "E.object.address");
  if (e->bits != 2)
    require_access(*e->fn, loc, e->access_through);
  if (!unevaluated)
    require_body(e->fn, loc);
}
Expr Parser::decay(Expr e) {
  if (e->kind == N::MemberAccess && e->type->k == K::Fn)
    diagnostic(e->loc, "bound member function must be called", "E.member.call");
  use_function(e, e->loc);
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
  use_function(e, loc, true);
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
  return select_conversion(object, target, explicit_cast, integral)
      .value_or(nullptr);
}
Parser::Selection Parser::select_conversion(Expr object, Ty target,
                                            bool explicit_cast,
                                            IntegralContext integral) {
  auto choices = conversion_candidates(object, target, explicit_cast, integral);
  return best_overload(choices, {}, object, false, nullptr, target);
}

// [over.match.copy] Copy-initialization of an unrelated class compares
// the first constructor parameter and the conversion function's object
// parameter against the same initializer. Neither may use another
// user-defined conversion, even when there is only one candidate.
Parser::Selection Parser::select_initialization(Expr source, Ty target,
                                                bool direct,
                                                bool *has_constructors) {
  auto dest = target->ref() ? target->elem : target;
  auto methods =
      conversion_candidates(source, target, direct, IntegralContext::None);
  if (target->ref()) {
    auto related = [&](Ty type) {
      if (similar_types(type, dest))
        return true;
      if (!type->object() || !dest->object())
        return false;
      complete_class(type, source->loc);
      return type->record->offset_to(dest->record, false) != -1;
    };
    if (related(source->type))
      return std::unexpected(Rejection{OverloadFailure::NoMatch});
    // [dcl.init.ref] Direct binding to a compatible lvalue precedes
    // constructing a temporary. An lvalue of an unrelated scalar type
    // would still require a converted temporary.
    if (target->k == K::Ref) {
      Overloads lvalues;
      for (auto f : methods)
        if (f->result->k == K::Ref &&
            (related(f->result->elem) ||
             function_compatible(ty, f->result->elem, dest)))
          lvalues.push_back(f);
      auto match = best_overload(lvalues, {}, source, false, nullptr, target);
      if (match || match.error().kind != OverloadFailure::NoMatch ||
          !dest->is_const || dest->is_volatile)
        return match;
    }
    auto binding = best_overload(methods, {}, source, false, nullptr, target);
    if (!binding && binding.error().kind == OverloadFailure::NoMatch &&
        source->type->object() && !dest->array() && dest->k != K::Fn) {
      // [dcl.init.ref] Indirect binding considers non-reference
      // copy-initialization. Deduce again with that destination: a
      // reference can retain cv and bounds that value deduction drops.
      // An explicit conversion is not a candidate for this step.
      auto copy = select_initialization(source, dest);
      if (!copy || (*copy)->ctor)
        return copy;
      auto result = (*copy)->result;
      if (dest->object() && result->ref()) {
        // The hypothetical initialization must be well-formed even
        // though the reference can ultimately bind to the glvalue.
        auto transfer = transfer_for(dest, false, result->k == K::RRef,
                                     result->elem->is_const);
        auto destroy = destruction_of(dest);
        auto available = [&](Function *f) {
          return !f || (!f->is_deleted && accessible(f->owner, f->access));
        };
        if (dest->record->abstract || transfer.deleted || transfer.no_match ||
            transfer.ambiguous || !available(transfer.selected) ||
            destroy.deleted || !available(destroy.method))
          return std::unexpected(Rejection{OverloadFailure::NoMatch});
      }
      // Bind directly to the actual result without a second user-defined
      // conversion or a synthetic copy of the referred-to object.
      return best_overload({*copy}, {}, source, false, nullptr, target);
    }
    if (!dest->object() || (binding && (*binding)->result->k == K::RRef))
      return binding;
    // For an indirectly bound class temporary, enumerate non-explicit
    // constructors even when direct reference initialization also admits
    // explicit conversion functions.
  }
  complete_class(dest, source->loc);
  if (!dest->object() || dest->incomplete())
    return best_overload(methods, {}, source, false, nullptr, target);
  auto &name = dest->record->name;
  auto choices = converting_constructors(name + "::" + unqualified(name),
                                         {source}, source->loc);
  if (has_constructors)
    *has_constructors = !choices.empty();
  if (methods.empty())
    return best_overload(choices, {source}, nullptr, false);
  choices.insert(choices.end(), methods.begin(), methods.end());
  return best_overload(choices, {}, source, false, nullptr, target);
}

Overloads Parser::conversion_candidates(Expr object, Ty target,
                                        bool explicit_cast,
                                        IntegralContext integral) {
  auto from = object->type;
  if (!from || !from->object())
    return {};
  auto dest = target && target->ref() ? target->elem : target;
  if (dest && from->plain == dest->plain)
    return {};
  complete_class(from, object->loc);
  if (dest && dest->object() &&
      from->record->offset_to(dest->record, false) >= 0)
    return {};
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
        if (std::ranges::find(hidden, method->result) == hidden.end() &&
            conversion_template_result(ty, method->result, target))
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
    // [over.match.conv, over.match.ref] Only qualification conversions
    // may follow an explicit conversion function in direct initialization.
    if (method->explicit_ctor && !qualification_value(type, dest))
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
    // Array and function references can supply a pointer operand after
    // the standard conversions performed by a built-in operator.
    if (!target && !ty.decay(type)->scalar())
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
  return choices;
}
bool Parser::better_standard_conversion(Expr arg, Ty first, Ty second) const {
  if (!arg->type && arg->kind == N::Init && arg->children.size() == 1)
    arg = arg->arg();
  if (arg->type && better_real_conversion(arg->type, first, second))
    return true;
  // [over.ics.rank] Prefer the nearer base when slicing or binding
  // a reference. A pointer-to-member converts in the opposite direction.
  if (arg->type && arg->type->object()) {
    auto a = first->ref() ? first->elem : first;
    auto b = second->ref() ? second->elem : second;
    if (a->object() && b->object() && a->plain != b->plain &&
        arg->type->record->offset_to(a->record, false) >= 0)
      return a->record->offset_to(b->record, false) >= 0;
  }
  if (arg->type && arg->type->member() && first->member() && second->member()) {
    if (first->record != second->record)
      return second->record->offset_to(first->record, false) >= 0;
    return first->elem != second->elem &&
           qualification_conversion(first->elem, second->elem);
  }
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

int Parser::rank(Expr e, Ty to, bool user_conversion, RankUse use,
                 bool *explicit_copy) {
  // [over.best.ics] Keep ambiguous and deleted conversions in the outer
  // candidate set. Type traits still need a usable conversion.
  auto viable = [&](const Selection &s) {
    return s || (use != RankUse::Conversion &&
                 s.error().kind != OverloadFailure::NoMatch);
  };
  // [over.best.ics, class.access] Rank the relationship before
  // checking access and subobject identity. The selected conversion
  // still needs an accessible, unambiguous base. A viability query
  // outside overload resolution needs that check immediately.
  auto base_conversion = [&](Record *derived, Record *base) {
    return use == RankUse::Conversion ? base_offset(derived, base) >= 0
                                      : derived->offset_to(base, false) != -1;
  };
  if (!e->type) {
    if (e->kind == N::Function || e->kind == N::Address ||
        e->kind == N::MemberAddress) {
      // [over.over, over.match.copy] Each converting constructor supplies
      // its own target signature for the overload set. A constructor's
      // argument cannot itself use another user-defined conversion.
      auto dest = to->ref() ? to->elem : to;
      if (dest->object()) {
        if (!user_conversion ||
            (to->k == K::Ref && (!dest->is_const || dest->is_volatile)))
          return 99;
        return viable(select_initialization(e, dest)) ? 4 : 99;
      }
      auto selected = select_address(e, to);
      if (!selected)
        return 99;
      // [over.over] Selecting a function establishes the source of the
      // conversion. Rank the chosen signature without odr-using it or
      // checking deletion and access until the outer call wins.
      Node value{N::Unresolved, e->loc};
      if (selected->implicit_object())
        value.type = member_address_type(*selected);
      else {
        value.lvalue = e->kind == N::Function;
        auto signature = selected->type(ty);
        value.type = value.lvalue ? signature : ty.ptr(signature);
      }
      return rank(&value, to, false, use);
    }
    if (e->kind != N::Init)
      return 99;
    auto target = to->ref() ? to->elem : to;
    complete_class(target, e->loc);
    if (target->array() && e->children.size() == 1) {
      auto item = e->children.front();
      if (item->type && item->type->array() &&
          target->elem->plain == item->type->elem->plain)
        return rank(item, to, user_conversion, use);
    }
    if (to->k == K::Ref && target->array() && !target->elem->is_const)
      return 99;
    if (auto elem = initializer_list_element(target)) {
      // [over.ics.list] A temporary list cannot bind to a non-const
      // lvalue reference. A braced list object may bind directly.
      if (to->k == K::Ref && (!target->is_const || target->is_volatile)) {
        if (e->children.size() != 1 || !e->arg()->type ||
            e->arg()->type->plain != target->plain)
          return 99;
        return rank(e->arg(), to, user_conversion, use);
      }
      int worst = 0;
      for (auto arg : e->children)
        worst = std::max(worst, rank(arg, elem, user_conversion, use));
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
      return rank(items.front(), to, user_conversion, use);
    }
    if (target->array()) {
      if ((!target->count && items.empty()) ||
          (target->count && items.size() > size_t(target->count)))
        return 99;
      int worst = 0;
      for (auto item : items)
        worst = std::max(worst, rank(item, target->elem, user_conversion, use));
      if (items.size() < size_t(target->count)) {
        Node empty{N::Init, e->loc};
        worst =
            std::max(worst, rank(&empty, target->elem, user_conversion, use));
      }
      return worst;
    }
    if (!target->object()) {
      if (items.empty())
        return 0;
      if (items.size() != 1 ||
          (items.front()->kind == N::Init && !items.front()->type))
        return 99;
      return rank(items.front(), to, user_conversion, use);
    }
    Depth guard(*this);
    auto &record = *target->record;
    auto single = items.size() == 1 ? items.front() : nullptr;
    auto related = [&] {
      if (!single || !single->type || !single->type->object())
        return false;
      complete_class(single->type, e->loc);
      return single->type->plain == target->plain ||
             base_conversion(single->type->record, &record);
    };
    if (record.aggregate()) {
      if (related())
        return rank(single, to, user_conversion, use);
      return aggregate_viable(record, e) ? 4 : 99;
    }
    if (e->text == "designated")
      return 99;
    // [over.match.list] An empty list uses an implicit default constructor
    // before any inherited initializer-list constructor. Deletion is checked
    // after the outer overload wins.
    if (items.empty() && record.default_form == DefaultConstructor::Implicit)
      return 4;
    auto name = record.name + "::" + unqualified(record.name);
    if (candidates(name).empty() && !ctx.generic.contains(name) &&
        record.inherited_bases.empty()) {
      if (related())
        return rank(single, to, user_conversion, use);
      return items.empty() ? 4 : 99;
    }
    // [over.ics.list] An initializer-list constructor is preferred even
    // for a single element of the same class. In phase two the implicit
    // copy and move operations participate for a related source.
    auto sequence = [&](const Overloads &set, const Args &args) {
      auto best = best_overload(set, args, nullptr);
      // An ambiguous conversion sequence or a deleted constructor stays
      // in the outer set. Diagnose it only if that candidate wins.
      if (!best && best.error().kind == OverloadFailure::NoMatch)
        return 99;
      // [over.match.list] A braced argument in parentheses can also
      // name the source of a copy or move. An explicit constructor can
      // initialize the destination directly, but cannot supply that
      // copy-list-initialized temporary. Check the selected constructor,
      // including a deleted one, without instantiating its body.
      auto selected = best ? *best : best.error().deleted;
      if (explicit_copy && selected && selected->explicit_ctor) {
        *explicit_copy = true;
        return 99;
      }
      return 4;
    };
    if (!items.empty() || record.default_form == DefaultConstructor::None) {
      auto set = initializer_list_candidates(name, e);
      if (!set.empty())
        return explicit_copy ? sequence(set, {e}) : 4;
    }
    if (related())
      return rank(single, to, user_conversion, use);
    auto set = functions(name, items, e->loc);
    restrict_nested_list(target, items, set);
    return sequence(set, items);
  }
  Ty from = e->type;
  bool reference = to->ref();
  if (user_conversion && reference && from->object()) {
    auto match = select_initialization(e, to);
    if (viable(match))
      return 4;
    if (match.error().kind != OverloadFailure::NoMatch)
      return 99;
  }
  if (to->ref()) {
    auto t = to->elem;
    // [over.ics.ref, CWG 2815] Losing noexcept is a function pointer
    // conversion, including when the argument binds to a reference.
    if (function_compatible(ty, from, t))
      return int(from != t);
    bool same = similar_types(from, t);
    bool derived = from->object() && t->object() &&
                   base_conversion(from->record, t->record);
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
  // [conv.bool] The nullptr_t case is confined to direct-initialization.
  // It cannot make an overload viable or initialize a return value.
  if (use == RankUse::ContextualBool && from->k == K::Null)
    return 3;
  if (to->k == K::Bool && (from->ptr() || from->member()))
    return 3;
  if (to->member() && from->member()) {
    // [conv.mem] The class conversion runs in the opposite direction.
    // A virtual, ambiguous or inaccessible base makes the selected
    // conversion ill-formed even when an ellipsis overload also exists.
    if (use == RankUse::Conversion
            ? member_delta(from, to).has_value()
            : compatible_member_types(ty, from, to) &&
                  base_conversion(to->record, from->record))
      return from->record == to->record ? 1 : 2;
  }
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
          function_compatible(ty, f->type(ty), to->elem))
        return 4;
    return 99;
  }
  if (to->object() && from->object())
    complete_class(from, e->loc);
  if (from->ptr() && to->ptr() && from->elem->object() && to->elem->object() &&
      from->elem->plain != to->elem->plain)
    complete_class(from->elem, e->loc);
  if (to->object() && from->object() &&
      base_conversion(from->record, to->record))
    return 2;
  if (from->ptr() && to->ptr() && from->elem->object() && to->elem->object() &&
      includes_cv(to->elem, from->elem) &&
      base_conversion(from->elem->record, to->elem->record))
    return 2;
  if (from->ptr() && to->ptr() && function_compatible(ty, from->elem, to->elem))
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
  if (!reference && to->k == K::Bool && lambda_pointer_type(from))
    return 4;
  complete_class(to, e->loc);
  if (to->object() && !to->incomplete()) {
    if (reference && from->object())
      return 99;
    return viable(select_initialization(e, to)) ? 4 : 99;
  } else if (!reference && from->object() &&
             viable(select_conversion(e, to, use == RankUse::ContextualBool)))
    return 4;
  return 99;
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
  return builtin_unary(op, e, loc, post);
}

Expr Parser::builtin_unary(const string &op, Expr e, Loc loc, bool post) {
  if (op == "+" || op == "*")
    if (auto pointer = lambda_pointer_type(e->type))
      e = lambda_pointer(e, pointer);
  if (op == "&")
    return address(e, loc);
  if (op == "*")
    return deref(e, loc);
  if (op == "++" || op == "--") {
    if (e->type->ptr())
      complete_class(e->type->elem, loc);
    modifiable(e, loc);
    if ((!e->type->number() && !e->type->ptr()) || e->type->k == K::Bool ||
        e->type->k == K::Enum ||
        (e->type->ptr() && e->type->elem->incomplete()))
      diagnostic(loc, "invalid increment or decrement");
    auto n = ctx.make(N::Update, loc, post ? e->type->plain : e->type, {e}, op);
    n->bits = post;
    n->lvalue = !post;
    return n;
  }
  e = decay(e);
  if (op == "!")
    return ctx.make(N::Unary, loc, ty[K::Bool], {boolean(e)}, op);
  if (op == "+" && e->type->ptr())
    return ctx.make(N::Cast, loc, e->type->plain, {e}, "value");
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
  return builtin_binary(op, a, b, loc);
}
Expr Parser::builtin_binary(const string &op, Expr a, Expr b, Loc loc) {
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
      return binary(op, convert(a, x->elem, Conversion::Explicit),
                    convert(b, y->elem, Conversion::Explicit), loc);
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
    // [expr.spaceship] The named constants determine the category's
    // representation. In particular, unordered need not have the same
    // encoding in different standard libraries. Index the constants with
    // the single comparison result, never the original operands again.
    auto type = ctx.names.at(category);
    auto result = [&](string_view name) {
      auto it = ctx.globals.find(type->name + "::" + string(name));
      if (it == ctx.globals.end() || it->second->type->plain != type ||
          !it->second->type->is_const)
        diagnostic(loc,
                   "invalid comparison category constant '" + type->name +
                       "::" + string(name) + "'",
                   "E.compare.header");
      return ctx.use(require_static(it->second, loc), loc);
    };
    bool partial = a->type->real();
    Args choices{result("less"), result(partial ? "equivalent" : "equal"),
                 result("greater")};
    if (partial)
      choices.push_back(result("unordered"));
    auto list_type = ty.array(type, int(choices.size()), loc);
    auto list = ctx.make(N::Init, loc, list_type, std::move(choices));
    auto code = ctx.make(N::Binary, loc, ty[K::Int], {a, b}, op);
    auto index = binary("+", code, literal(loc, 1), loc);
    auto pointer = binary("+", list, index, loc);
    return construct(type, {deref(pointer, loc)}, loc);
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
    if (a->type->object() || (b->type && b->type->object()))
      diagnostic(loc, "no viable overload for 'operator" + op + "'",
                 "E.overload.none");
  }
  if (op == "=" && a->type && a->type->object()) {
    complete_class(a->type, loc);
    auto methods = functions(a->type->plain->name + "::operator" + op, {b}, loc,
                             nullptr, nullptr, a);
    if (!methods.empty()) {
      SpecialMemberCandidates set(ty, a->type, SpecialOperation::Assign,
                                  std::move(methods));
      auto selected = resolve(set.all(), {b}, a, loc, op);
      if (!set.implicit(selected)) {
        // A defaulted trivial assignment has the same lifetime effects
        // as an implicit one, including on a union member in the lhs.
        auto call = [&] {
          auto result = invoke(selected, {b}, a, loc);
          if (result->kind == N::Call)
            result->assignment_syntax = true;
          return result;
        };
        if (!selected->defaulted || !transfer_member(*selected) || !b->type)
          return call();
        auto plan = transfer_for(a->type, true, !b->lvalue, b->type->is_const);
        if (!plan.trivial || plan.selected != selected)
          return call();
        require_access(*selected, loc, a->type->record);
      }
    }
  }
  return builtin_assign(op, a, b, loc);
}
Expr Parser::builtin_assign(const string &op, Expr a, Expr b, Loc loc) {
  // An unqualified implicit assignment operator also accepts an rvalue
  // object. Built-in assignment still requires a modifiable lvalue.
  if (op != "=" || !a->type || !a->type->object() || a->type->is_const)
    modifiable(a, loc);
  if (op != "=") {
    if (!b->type)
      diagnostic(loc, "unresolved operand to '" + op + "'");
    // [expr.ass] The built-in compound operation shares its left
    // operand with the store. Do not look up a separate operator+ etc.
    b = builtin_binary(op.substr(0, op.size() - 1), a, b, loc);
  }
  auto rhs = convert(b, a->type);
  // A compound assignment keeps the promoted binary operation. Lowering
  // needs both operands separately, then performs the checked scalar
  // conversion to the destination type at the store.
  auto e = ctx.make(N::Assign, loc, a->type, {a, op == "=" ? rhs : b}, op);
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
        return ty.qualify(y->plain, x->is_const, x->is_volatile,
                          x->is_unaligned);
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
    // A class value conversion can select a cv-qualified result while
    // convert() retains the source expression for copy initialization.
    // [expr.cond] Only try built-in operator candidates when the arms
    // still have different types after that conversion.
    if (yes->type != no->type && classes && !value_conversion) {
      for (auto arm : {&yes, &no})
        if (auto f = conversion_function(*arm, nullptr))
          *arm = invoke(f, {}, *arm, (*arm)->loc);
    }
    yes = decay(yes);
    no = decay(no);
    t = yes->type;
    auto u = no->type;
    if (t->plain == u->plain)
      t = t->object()
              ? ty.qualify(t, u->is_const, u->is_volatile, u->is_unaligned)
              : t->plain;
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
