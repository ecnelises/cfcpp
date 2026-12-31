#include "front/assignment.hpp"
#include "front/calling.hpp"
#include "front/layout.hpp"
#include "front/parser.hpp"
#include "front/reference.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>
#include <tuple>

namespace cf::front {
namespace {
Ty scalar_base(Ty t) {
  while (t->array())
    t = t->elem;
  return t;
}
bool aggregate(Ty t) {
  if (t->array())
    return true;
  return t->object() && t->record->aggregate();
}

// Parenthesized aggregate construction can hide transfers behind glvalues
// and calls inside default member initializers. Inspect the initialized
// elements, not just the selected outer constructor.
bool trivial_initialization(Expr expr, Ty dest = nullptr) {
  if (!expr)
    return true;
  if (expr->kind == N::Call || expr->kind == N::Indirect ||
      expr->kind == N::New || expr->kind == N::Delete)
    return false;
  bool glvalue = expr->lvalue || expr->xvalue;
  if (glvalue && dest && dest->object() &&
      !transfer_for(dest, false, expr->xvalue, expr->type->is_const).trivial)
    return false;
  auto type = expr->type;
  if (type && type->object() && !glvalue && !destruction_of(type).trivial)
    return false;
  if (expr->kind == N::Construct) {
    if (expr->fn && !expr->fn->defaulted_first())
      return false;
    if (expr->children.empty())
      return default_construction_of(type).trivial;
    if (expr->fn || expr->text == "memberwise")
      return trivial_initialization(expr->arg(), type);
  }
  if (expr->kind == N::Init && type && type->aggregate() &&
      expr->text != "initializer_list") {
    if ((expr->text == "default" || expr->text == "value") &&
        !default_construction_of(type).trivial)
      return false;
    for (size_t i = 0; i < expr->children.size(); ++i) {
      auto element = type->array() ? type->elem
                     : expr->var   ? expr->var->type
                                   : type->record->fields.at(i)->type;
      if (!trivial_initialization(expr->arg(i), element))
        return false;
    }
    return true;
  }
  for (auto child : expr->children)
    if (!trivial_initialization(child))
      return false;
  return true;
}

// [class.prop] Test eligible special members, independently of the
// constructors and assignment templates instantiated so far. In particular,
// a user-provided converting constructor does not affect triviality.
bool trivial_record_transfers(Ty elem, bool constructors_only) {
  auto &record = *elem->record;
  if (record.polymorphic() || record.destructor.deleted ||
      !record.destructor.trivial)
    return false;
  for (auto fn : record.methods) {
    if ((constructors_only && !fn->ctor) || !transfer_member(*fn) ||
        fn->is_deleted || fn->defaulted_first() ||
        !fn->constraint_satisfied.value_or(true))
      continue;
    // A less constrained transfer does not affect triviality when a
    // more constrained member of the same kind has satisfied constraints.
    if (std::ranges::none_of(record.subsumed_transfers, [fn](const auto &pair) {
          return pair.second == fn;
        }))
      return false;
  }
  // Inspect generated and explicitly defaulted operations, including
  // deletion by a base or member. Access from outside the class does not
  // affect eligibility.
  bool eligible = false;
  for (bool assignment : {false, true}) {
    if (constructors_only && assignment)
      continue;
    for (bool move : {false, true}) {
      auto operation = transfer_for(elem->plain, assignment, move, false);
      if (!operation.deleted) {
        eligible = true;
        if (!operation.trivial)
          return false;
      }
    }
  }
  return eligible;
}
} // namespace

bool trivial_for_calls(Ty record) {
  return trivial_record_transfers(record, true);
}

bool trivially_copyable(Ty type) {
  auto elem = scalar_base(type);
  return elem->object() ? trivial_record_transfers(elem, false)
                        : elem->scalar();
}

namespace {
// [meta.unary.prop] Every bit must contribute to the value, for every
// active member of a union. The layout engine has already accounted for
// alignment, anonymous bit-fields and tail padding in the total size.
bool unique_representation(Ty type) {
  auto t = scalar_base(type);
  if (!t->object())
    return t->integral() || t->k == K::Enum || t->ptr() ||
           (t->member() && !t->member_function());
  if (!trivially_copyable(t))
    return false;
  auto &r = *t->record;
  int64_t occupied = 0, total = int64_t(r.size) * 8;
  for (auto field : r.fields) {
    if (field->is_base && empty_class(field->type))
      continue;
    if (!field->type->ref() && !unique_representation(field->type))
      return false;
    auto width =
        field->is_bit_field()
            ? field->value_bits()
            : int64_t(field->type->ref() ? 8 : field->type->size()) * 8;
    if (r.is_union) {
      if (width != total)
        return false;
      occupied = width;
    } else
      occupied += width;
  }
  return occupied == total;
}

// [compare.type] Order structural components without completing either
// operand. In particular a later definition cannot change an earlier
// comparison of pointers to incomplete types.
std::strong_ordering compare_types(Context &ctx, Ty a, Ty b) {
  if (a == b)
    return std::strong_ordering::equal;
  auto properties = [](Ty t) {
    return std::tuple(t->k, t->is_const, t->is_volatile, t->function_const,
                      t->function_volatile, t->function_ref, t->no_throw,
                      t->variadic, t->vector_call, t->count);
  };
  if (auto order = properties(a) <=> properties(b); order != 0)
    return order;
  if (a->member()) {
    auto order = compare_types(ctx, a->record->type, b->record->type);
    if (order != 0)
      return order;
  }
  if (a->k != K::Enum && a->elem && b->elem) {
    if (auto order = compare_types(ctx, a->elem, b->elem); order != 0)
      return order;
    if (a->k == K::Fn)
      return std::lexicographical_compare_three_way(
          a->params.begin(), a->params.end(), b->params.begin(),
          b->params.end(),
          [&](Ty x, Ty y) { return compare_types(ctx, x, y); });
  }
  if (a->object()) {
    auto x = ctx.instances.find(a->plain), y = ctx.instances.find(b->plain);
    bool ix = x != ctx.instances.end(), iy = y != ctx.instances.end();
    if (ix != iy)
      return ix <=> iy;
    if (ix) {
      auto &p = x->second, &q = y->second;
      if (auto order = p.name <=> q.name; order != 0)
        return order;
      auto arg = [&](const TemplateArgument &u, const TemplateArgument &v) {
        if (!u.type || !v.type)
          return bool(u.type) <=> bool(v.type);
        return compare_types(ctx, u.type, v.type);
      };
      auto order = std::lexicographical_compare_three_way(
          p.args.begin(), p.args.end(), q.args.begin(), q.args.end(), arg);
      if (order != 0)
        return order;
    }
  }
  if (auto order = a->name <=> b->name; order != 0)
    return order;
  // Distinct local declarations can have the same diagnostic spelling.
  for (auto &type : ctx.types.pool) {
    if (&type == a)
      return std::strong_ordering::less;
    if (&type == b)
      return std::strong_ordering::greater;
  }
  return std::strong_ordering::equal;
}

// The standard library implements these category tests with ordinary
// specializations. Compiler spellings query the same type model directly.
// In particular, an incomplete type must not force a class instantiation.
std::optional<bool> type_category(string_view name, Ty t) {
  if (name == "is_void")
    return t->k == K::Void;
  if (name == "is_nullptr")
    return t->k == K::Null;
  if (name == "is_array")
    return t->array();
  if (name == "is_bounded_array")
    return t->array() && t->count;
  if (name == "is_unbounded_array")
    return t->array() && !t->count;
  if (name == "is_pointer")
    return t->ptr();
  if (name == "is_reference")
    return t->ref();
  if (name == "is_lvalue_reference")
    return t->k == K::Ref;
  if (name == "is_rvalue_reference")
    return t->k == K::RRef;
  if (name == "is_member_pointer")
    return t->member();
  if (name == "is_member_function_pointer")
    return t->member_function();
  if (name == "is_member_object_pointer")
    return t->member() && !t->member_function();
  if (name == "is_const")
    return t->is_const;
  if (name == "is_volatile")
    return t->is_volatile;
  if (name == "is_function")
    return t->k == K::Fn;
  if (name == "is_object")
    return !t->ref() && t->k != K::Fn && t->k != K::Void;
  return {};
}

Ty transform_type(TypeSystem &ty, string_view name, Ty t) {
  if (name == "remove_const" || name == "remove_volatile" ||
      name == "remove_cv" || name == "remove_cvref") {
    if (name == "remove_cvref" && t->ref())
      t = t->elem;
    return ty.qualify(t->plain, name == "remove_volatile" && t->is_const,
                      name == "remove_const" && t->is_volatile,
                      t->is_unaligned);
  }
  if (name == "remove_reference_t" || name == "remove_reference")
    return t->ref() ? t->elem : t;
  if (name == "remove_pointer")
    return t->ptr() ? t->elem : t;
  if (name == "remove_extent")
    return t->array() ? t->elem : t;
  if (name == "remove_all_extents")
    return scalar_base(t);
  if (name == "add_lvalue_reference" || name == "add_rvalue_reference")
    return t->k == K::Void || t->qualified_function()
               ? t
               : ty.ref(t, name == "add_rvalue_reference");
  if (name == "add_pointer")
    return t->qualified_function() ? t : ty.ptr(t->ref() ? t->elem : t);
  if (name == "decay")
    return t->qualified_function() ? t : ty.decay(t);
  return nullptr;
}
} // namespace
// Type transformations and compiler queries used by the library. The public
// names and overload sets live in the headers, not in the name resolver.
Ty Parser::transform() {
  auto spelling = pop();
  auto loc = spelling.loc;
  need("(");
  bool intrinsic = !spelling.is("__builtin_cfcpp_type");
  string op;
  if (intrinsic)
    op = spelling.text.substr(2);
  else {
    op = identifier().text;
    need(",");
  }
  Ty t = type_id(true);
  if (op == "binding_element") {
    need(",");
    auto index = constant(ctx, expression(2));
    auto minimum = take(",") ? constant(ctx, expression(2)) : 0;
    need(")");
    // Probe auto&& [...elements] = declval<T>() in an unrelated scope.
    // A type requirement can test the binding without instantiating the
    // body of a function with a deduced return type.
    auto object = t->ref() ? t->elem : t;
    if (!object->object() && !object->array())
      diagnostic(loc, "expected a class or array type", "E.trait");
    auto source = ctx.make(N::Unresolved, loc, object);
    source->lvalue = t->k == K::Ref;
    source->xvalue = !source->lvalue;
    Parser probe(ctx, {});
    probe.template_depth = template_depth;
    probe.unevaluated = 1;
    probe.unrelated_access = true;
    Vars elements;
    try {
      probe.decompose({{Kind::Id, "...elements", loc}},
                      ty.ref(ty[K::Auto], true), {}, source, false, &elements);
    } catch (const Error &e) {
      if (!e.notes.empty() || e.code == "E.static_assert")
        throw;
      diagnostic(loc, e.what(), "E.trait");
    }
    if (elements.size() < minimum || index >= elements.size())
      diagnostic(loc, "too few structured bindings", "E.trait");
    return elements[index]->type;
  }
  need(")");
  if (intrinsic)
    if (auto result = transform_type(ty, op, t))
      return result;
  if (op == "underlying_type" && t->k == K::Enum)
    return t->elem;
  if (op == "make_signed" || op == "make_unsigned") {
    if (!(t->integral() || t->k == K::Enum) || t->k == K::Bool)
      diagnostic(loc,
                 "sign transformation requires a non-bool integer or enum");
    Ty base = t;
    if (t->k == K::Char8 || t->k == K::Char16 || t->k == K::Char32 ||
        t->k == K::WChar || t->k == K::Enum)
      base = ty[t->size() == 1               ? K::SChar
                : t->size() == 2             ? K::Short
                : t->size() == 4             ? K::Int
                : ty.target.long_size() == 8 ? K::Long
                                             : K::LLong];
    auto unsign = ty.unsigned_of(base);
    auto result =
        op == "make_unsigned" ? unsign : ty[static_cast<K>(int(unsign->k) - 1)];
    return ty.qualify(result, t->is_const, t->is_volatile);
  }
  diagnostic(
      loc, "unavailable type transformation '" + op + "' for '" + t->name + "'",
      "E.trait");
}
Expr Parser::trait() {
  auto spelling = pop();
  auto loc = spelling.loc;
  need("(");
  string op;
  bool intrinsic = !spelling.is("__builtin_cfcpp_trait");
  if (!intrinsic) {
    op = identifier().text;
    need(",");
  } else if (spelling.is("__builtin_is_implicit_lifetime"))
    op = "is_implicit_lifetime";
  else if (spelling.is("__is_convertible_to"))
    op = "is_convertible";
  else
    op = spelling.text.substr(2);
  Ty t = type_id(true);
  Types rest;
  while (take(","))
    rest.push_back(type_id(true));
  need(")");
  auto other = [&]() {
    if (rest.size() != 1)
      diagnostic(loc, "trait '" + op + "' requires two types", "E.trait");
    return rest.front();
  };
  if (intrinsic) {
    auto form = type_intrinsic(spelling.text);
    if (form == IntrinsicForm::Unary && !rest.empty())
      diagnostic(loc, "trait '" + op + "' requires one type", "E.trait");
    if (form == IntrinsicForm::Binary)
      other();
    if (spelling.is("__is_same") || spelling.is("__is_same_as"))
      return literal(loc, t == rest.front(), K::Bool);
    if (auto result = type_category(op, t))
      return literal(loc, *result, K::Bool);
  }
  if (op == "type_order") {
    auto order = compare_types(ctx, t, other());
    return literal(loc, order < 0 ? -1 : order > 0 ? 1 : 0, K::Int);
  }
  auto arg = [&](Ty u) {
    auto n = ctx.make(N::Unresolved, loc, u->ref() ? u->elem : u);
    n->lvalue = u->k == K::Ref;
    // declval<T>() yields an xvalue for an object T. The C++23
    // reference-from-temporary traits instead model a prvalue for T.
    n->xvalue = u->k == K::RRef ||
                (u->object() && op != "reference_constructs_from_temporary" &&
                 op != "reference_converts_from_temporary");
    return n;
  };
  // Type traits perform access checking from an unrelated context, even
  // if the query is written inside a member or a friend.
  auto available = [](Function *method) {
    return !method || (method->access == Access::Public && !method->is_deleted);
  };
  auto transfer = [&](Ty type, bool rvalue, bool is_const, bool implicit) {
    auto select = [&] {
      return implicit ? implicit_transfer(type, rvalue, is_const)
                      : transfer_for(type, false, rvalue, is_const);
    };
    auto plan = select();
    if (!plan.deleted && !plan.no_throw && available(plan.selected) &&
        (op == "is_nothrow_constructible" || op == "is_nothrow_convertible")) {
      // A pending parameter default and a dependent noexcept-specifier
      // can change the result. Resolve them without requiring a body.
      Parser probe(ctx, {});
      probe.unevaluated = 1;
      probe.template_depth = template_depth;
      probe.require_transfer_parts(type, false, plan, loc, nullptr);
      plan = select();
    }
    return plan;
  };
  // A standard derived-to-base conversion binds the source subobject.
  // The destination still has to be constructed, even for an aggregate.
  // Keep converting constructors in the same overload set as in construct().
  auto from_derived = [&](Ty dest, Expr source,
                          bool implicit) -> std::optional<bool> {
    if (!dest->object() || !source->type->object() ||
        source->type->plain == dest->plain)
      return {};
    complete_class(source->type, loc);
    if (source->type->record->offset_to(dest->record, false) == -1)
      return {};
    auto &record = *dest->record;
    if (record.abstract || destruction_of(dest).deleted ||
        !available(destruction_of(dest).method))
      return false;
    auto name = record.name + "::" + unqualified(record.name);
    auto declared = implicit ? converting_constructors(name, {source}, loc)
                             : functions(name, {source}, loc);
    SpecialMemberCandidates set(ty, dest, SpecialOperation::Construct,
                                std::move(declared));
    auto match = best_overload(set.all(), {source}, nullptr);
    if (!match || !available(*match))
      return false;
    bool nonthrowing =
        op == "is_nothrow_constructible" || op == "is_nothrow_convertible";
    bool trivial = op == "is_trivially_constructible";
    if (!set.implicit(*match))
      return (!trivial || (*match)->defaulted_first()) &&
             constructor_viable(record, *match, {source}, loc, nonthrowing);
    // The implicit copy or move binds its parameter to the base
    // subobject. Ranking the constructor only establishes that a base
    // exists. Check the actual binding after a better user-provided
    // constructor has had its chance to win.
    if (base_offset(source->type->record, &record) < 0)
      return false;
    auto plan =
        transfer(dest, !source->lvalue, source->type->is_const, implicit);
    return !plan.deleted && available(plan.selected) &&
           (!trivial || plan.trivial) && (!nonthrowing || plan.no_throw);
  };
  // A conversion function can produce a value, or a reference from
  // which the destination object still has to be initialized.
  auto converted_value = [&](Ty dest, Function *method, bool nonthrowing) {
    if (!available(method) || (nonthrowing && !is_noexcept(method)))
      return false;
    auto result = method->result;
    if (!result->ref() && result->plain == dest->plain)
      return true;
    auto value = arg(result);
    if (!result->ref()) {
      auto dtor = destruction_of(result);
      if (dtor.deleted || !available(dtor.method) ||
          (nonthrowing && !dtor.no_throw))
        return false;
    }
    if (auto derived = from_derived(dest, value, false))
      return *derived;
    auto plan = transfer(dest, !value->lvalue, value->type->is_const, false);
    return !plan.deleted && available(plan.selected) &&
           (!nonthrowing || plan.no_throw);
  };
  // When a reference binds to a converted temporary, the selected
  // constructor and the temporary's destructor both affect viability.
  // A direct binding to an existing object needs no destructor.
  auto reference_conversion = [&](Expr source, Ty target, Function *selected,
                                  bool nonthrowing) {
    if (!available(selected))
      return false;
    auto result = selected->ctor ? target->elem : selected->result;
    if (result->object()) {
      auto destroy = destruction_of(result);
      if (result->record->abstract || destroy.deleted ||
          !available(destroy.method) || (nonthrowing && !destroy.no_throw))
        return false;
    }
    if (selected->ctor)
      return constructor_viable(*target->elem->record, selected, {source}, loc,
                                nonthrowing);
    return !nonthrowing || is_noexcept(selected);
  };
  // [dcl.init.general] Probe the actual element initializations. Merely
  // ranking the supplied arguments misses omitted references and deleted
  // constructors, conversions and default member initializers.
  auto aggregate_initialization = [&](Ty dest, const Args &args) {
    if (!aggregate(dest))
      return false;
    Parser probe(ctx, {});
    probe.unevaluated = 1;
    probe.template_depth = template_depth;
    probe.unrelated_access = true;
    try {
      auto init = probe.initialize(
          dest, ctx.make(N::Init, loc, nullptr, args, "direct"));
      if (op == "is_trivially_constructible")
        return trivial_initialization(init, dest);
      if (op == "is_nothrow_constructible")
        return !probe.can_throw(init);
      return true;
    } catch (const Error &e) {
      if (!e.notes.empty())
        throw;
      return false;
    }
  };
  auto require_class = [&](Ty type) {
    complete_class(type, loc);
    if (intrinsic && type->object() && type->incomplete())
      diagnostic(loc, "trait '" + op + "' requires a complete class type",
                 "E.trait.incomplete");
  };
  auto test = [&]() -> bool {
    if (op == "is_from_primary") {
      // [iterator.assoc.types] Selecting an iterator_traits specialization
      // must not instantiate its definition. Its base classes can test the
      // very concepts that are asking for iter_difference_t or iter_value_t.
      auto type = t->plain;
      auto instance = ctx.instances.find(type);
      if (instance == ctx.instances.end())
        return false;
      auto pending = ctx.pending_classes.find(type);
      if (pending == ctx.pending_classes.end())
        return instance->second.from_primary;
      auto &binding = pending->second;
      Parser p(ctx, {});
      p.scopes = binding.pattern->environment;
      p.scopes.push_back(binding.scope);
      p.template_depth = template_depth + 1;
      p.ns = binding.pattern->scope;
      p.owner = binding.pattern->owner;
      return !p.select_specialization(*binding.pattern, instance->second,
                                      type->name, loc);
    }
    if (op == "is_reflection")
      return t->k == K::Info;
    if (op == "__cf_consteval_only")
      return consteval_only(t);
    if (op == "is_integral")
      return t->integral();
    if (op == "is_floating_point")
      return t->real();
    if (op == "is_enum")
      return t->k == K::Enum;
    if (op == "is_scoped_enum")
      return t->k == K::Enum && t->scoped;
    if (op == "is_union")
      return t->object() && t->record->is_union;
    if (op == "is_class")
      return t->object() && !t->record->is_union;
    if (op == "is_arithmetic")
      return t->integral() || t->real();
    if (op == "is_fundamental")
      return t->integral() || t->real() || t->k == K::Void || t->k == K::Null ||
             t->k == K::Info;
    if (op == "is_scalar")
      return t->scalar();
    if (op == "is_compound")
      return !(t->integral() || t->real() || t->k == K::Void ||
               t->k == K::Null || t->k == K::Info);
    if (op == "is_signed")
      return t->real() || (t->integral() && ir::sign(t->ir_type()));
    if (op == "is_unsigned")
      return t->integral() && !ir::sign(t->ir_type());
    if (op == "is_virtual_base_of") {
      auto derived = other();
      if (!t->object() || !derived->object() || t->record->is_union ||
          derived->record->is_union)
        return false;
      complete_class(derived, loc);
      return derived->record->virtual_base(t->record) != nullptr;
    }
    if (op == "is_base_of" || op == "is_pointer_interconvertible_base_of") {
      auto u = other();
      if (!t->object() || !u->object() || t->record->is_union ||
          u->record->is_union)
        return false;
      if (u->plain == t->plain)
        return true;
      require_class(u);
      if (op == "is_base_of")
        return u->record->offset_to(t->record, false) != -1;
      return standard_layout(u) && u->record->offset_to(t->record, false) >= 0;
    }
    // Category queries can test a forward declaration. Properties of a
    // class or the layout of an array require the corresponding definition.
    // Unknown-bound arrays are still valid operands of the construction
    // and destruction predicates.
    if (t->array() && (op == "is_literal_type" || op == "is_trivial" ||
                       op == "is_trivially_copyable" ||
                       op == "has_unique_object_representations" ||
                       op == "is_standard_layout" || spelling.is("__is_pod")))
      require_class(scalar_base(t));
    else if (op == "is_convertible" || op == "is_nothrow_convertible") {
      complete_class(t, loc);
      complete_class(other(), loc);
    } else {
      require_class(t);
      for (auto type : rest)
        require_class(type);
    }
    if (op == "is_literal_type")
      return literal_type(t, ctx.opt.dialect.year);
    if (op == "is_structural")
      return !t->array() && structural(t);
    if (op == "can_default_initialize")
      return !t->is_const ||
             const_default_constructible(t, ctx.opt.dialect.year);
    if (op == "is_trivial" || spelling.is("__is_pod")) {
      auto ctor = default_construction_of(scalar_base(t));
      return !ctor.deleted && ctor.trivial && trivially_copyable(t) &&
             (!spelling.is("__is_pod") || standard_layout(t));
    }
    if (op == "is_trivially_copyable")
      return trivially_copyable(t);
    if (op == "has_unique_object_representations")
      return unique_representation(t);
    if (op == "is_implicit_lifetime") {
      // [basic.types.general] Arrays qualify independently of the
      // element type. [class.prop] Accessibility is not eligibility.
      if (!t->object())
        return t->scalar() || t->array();
      auto &r = *t->record;
      auto &dtor = r.destructor;
      if (aggregate(t) && (!dtor.method || dtor.method->defaulted_first() ||
                           dtor.method->is_deleted))
        return true;
      if (!dtor.trivial || dtor.deleted)
        return false;
      if (r.default_ctor.trivial && !r.default_ctor.deleted)
        return true;
      for (bool move : {false, true}) {
        auto ctor = transfer_for(t->plain, false, move, false);
        if (ctor.trivial && !ctor.deleted)
          return true;
      }
      return false;
    }
    if (op == "is_destructible" || op == "is_nothrow_destructible" ||
        op == "is_trivially_destructible") {
      auto plan = destruction_of(t);
      return !plan.deleted && available(plan.method) &&
             (op != "is_nothrow_destructible" || plan.no_throw) &&
             (op != "is_trivially_destructible" || plan.trivial);
    }
    if (op == "is_polymorphic")
      return t->object() && t->record->polymorphic();
    if (op == "is_abstract")
      return t->object() && t->record->abstract;
    if (op == "is_final")
      return t->object() && t->record->is_final;
    if (op == "has_virtual_destructor")
      return t->object() && t->record->virtual_destructor;
    if (op == "is_standard_layout")
      return standard_layout(t);
    if (op == "is_layout_compatible")
      return layout_compatible(t, other(), ctx.opt.dialect);
    if (op == "is_empty")
      return empty_class(t);
    if (op == "is_aggregate")
      return aggregate(t);
    if (op == "is_convertible" || op == "is_nothrow_convertible") {
      auto dest = other();
      if (t->k == K::Void || dest->k == K::Void)
        return t->k == dest->k;
      auto expr = arg(t);
      if (dest->array() || dest->k == K::Fn || rank(expr, dest) >= 99)
        return false;
      if (dest->object() && op == "is_nothrow_convertible" &&
          !destruction_of(dest).no_throw)
        return false;
      if (auto result = from_derived(dest, expr, true))
        return *result;
      if (dest->object() && dest->plain == expr->type->plain) {
        auto plan = transfer(dest, !expr->lvalue, expr->type->is_const, true);
        return !plan.deleted && available(plan.selected) &&
               available(destruction_of(dest).method) &&
               !destruction_of(dest).deleted &&
               (op == "is_convertible" || plan.no_throw);
      }
      if (dest->ref() && rank(expr, dest, false) >= 99) {
        auto match = select_initialization(expr, dest);
        return match && reference_conversion(expr, dest, *match,
                                             op == "is_nothrow_convertible");
      }
      if (dest->object() && rank(expr, dest, false) >= 99) {
        auto match = select_initialization(expr, dest);
        if (!match || !available(*match) || dest->record->abstract ||
            destruction_of(dest).deleted ||
            !available(destruction_of(dest).method))
          return false;
        bool nonthrowing = op == "is_nothrow_convertible";
        if (!(*match)->ctor)
          return converted_value(dest, *match, nonthrowing);
        return constructor_viable(*dest->record, *match, {expr}, loc,
                                  nonthrowing);
      }
      if (auto f = conversion_function(expr, dest))
        return available(f) && (op == "is_convertible" || is_noexcept(f));
      return true;
    }
    if (op == "reference_constructs_from_temporary" ||
        op == "reference_converts_from_temporary") {
      auto source = other();
      if (!t->ref() || source->k == K::Void)
        return false;
      auto expr = arg(source);
      bool direct = op == "reference_constructs_from_temporary";
      if (rank(expr, t, false) >= 99) {
        auto match = select_initialization(expr, t, direct);
        if (!match || !reference_conversion(expr, t, *match, false))
          return false;
        source = (*match)->ctor ? t->elem : (*match)->result;
      }
      if (!source->ref())
        return source->k != K::Fn;
      auto origin = source->elem;
      auto target = t->elem;
      return !similar_types(origin, target) &&
             !function_compatible(ty, origin, target) &&
             !(origin->object() && target->object() &&
               origin->record->offset_to(target->record, true) >= 0);
    }
    if (op == "is_constructible" || op == "is_trivially_constructible" ||
        op == "is_nothrow_constructible") {
      if (t->incomplete() || (t->object() && t->record->abstract))
        return false;
      auto destruction = destruction_of(t);
      if (destruction.deleted || !available(destruction.method) ||
          (op == "is_nothrow_constructible" && !destruction.no_throw) ||
          (op == "is_trivially_constructible" && !destruction.trivial))
        return false;
      auto elem = scalar_base(t);
      if (rest.empty() && elem->object() &&
          elem->record->default_form != DefaultConstructor::Template) {
        complete_default(*elem->record);
        if (op == "is_nothrow_constructible")
          default_exceptions(*elem->record);
        auto plan = default_construction_of(t);
        return !plan.deleted && available(plan.method) &&
               (op != "is_trivially_constructible" || plan.trivial) &&
               (op != "is_nothrow_constructible" || plan.no_throw);
      }
      if (rest.size() == 1 && (t->ref() || t->scalar())) {
        auto value = arg(rest.front());
        if (t->k == K::Bool && value->type->k == K::Null)
          return true;
        if (t->ref() && rank(value, t, false) >= 99) {
          auto match = select_initialization(value, t, true);
          return match && op != "is_trivially_constructible" &&
                 reference_conversion(value, t, *match,
                                      op == "is_nothrow_constructible");
        }
        if (auto method = conversion_function(value, t, true))
          return available(method) && op != "is_trivially_constructible" &&
                 (op != "is_nothrow_constructible" || is_noexcept(method));
      }
      if (rest.size() == 1 && t->object() &&
          arg(rest.front())->type->plain == t->plain) {
        auto input = arg(rest.front());
        auto plan = transfer(t, !input->lvalue, input->type->is_const, false);
        return !plan.deleted && available(plan.selected) &&
               (op != "is_trivially_constructible" || plan.trivial) &&
               (op != "is_nothrow_constructible" || plan.no_throw);
      }
      if (rest.empty() && t->array())
        t = elem;
      if (!t->object() && !t->array())
        return rest.empty() ? !t->ref()
                            : rest.size() == 1 && rank(arg(rest[0]), t) < 99;
      if (rest.size() == 1)
        if (auto result = from_derived(t, arg(rest.front()), false))
          return *result;
      Args args;
      for (auto type : rest)
        args.push_back(arg(type));
      if (t->array())
        return aggregate_initialization(t, args);
      auto name = t->record->name + "::" + unqualified(t->record->name);
      auto set = functions(name, args, loc);
      if (auto method = direct_conversion(t, args, set))
        return op != "is_trivially_constructible" &&
               converted_value(t, method, op == "is_nothrow_constructible");
      if (!set.empty() || ctx.generic.contains(name)) {
        auto match = best_overload(set, args, nullptr);
        return match && available(*match) &&
               constructor_viable(*t->record, *match, args, loc,
                                  op == "is_nothrow_constructible") &&
               (op != "is_trivially_constructible" ||
                (*match)->defaulted_first());
      }
      return aggregate_initialization(t, args);
    }
    if (op == "is_assignable" || op == "is_nothrow_assignable" ||
        op == "is_trivially_assignable") {
      auto source = arg(other());
      auto target = arg(t);
      auto dest = target->type;
      bool trivial_only = op == "is_trivially_assignable";
      bool nonthrowing = op == "is_nothrow_assignable";
      complete_class(dest, loc);
      if (dest->incomplete() || dest->array() || source->type->k == K::Void)
        return false;
      if (!dest->object()) {
        if (!target->lvalue || dest->is_const)
          return false;
        if (auto conversion = conversion_function(source, dest))
          return available(conversion) && !trivial_only &&
                 (!nonthrowing || is_noexcept(conversion));
        return rank(source, dest, false) < 99;
      }

      // [meta.rel] tests the assignment expression itself. A user may
      // provide operator=(U) even when U cannot be converted to the class.
      auto methods = functions(dest->record->name + "::operator=", {source},
                               loc, nullptr, nullptr, target);
      if (!methods.empty() || dest->plain != source->type->plain ||
          dest->is_const) {
        SpecialMemberCandidates set(ty, dest, SpecialOperation::Assign,
                                    std::move(methods));
        auto match = best_overload(set.all(), {source}, target);
        if (match && !set.implicit(*match)) {
          if (!available(*match))
            return false;
          if (trivial_only && !(*match)->defaulted_first())
            return false;
          auto parameter = (*match)->non_object_parameters().front()->type;
          if (parameter->object() && parameter->plain == source->type->plain) {
            auto argument = implicit_transfer(parameter, !source->lvalue,
                                              source->type->is_const);
            auto destroy = destruction_of(parameter);
            if (argument.deleted || !available(argument.selected) ||
                destroy.deleted || !available(destroy.method))
              return false;
          }
          // [meta.unary.prop] Form the selected assignment, including
          // the conversion of its argument. A viable overload can still
          // require an inaccessible, ambiguous or virtual base adjustment.
          Parser probe(ctx, {});
          probe.unevaluated = 1;
          probe.unrelated_access = true;
          probe.template_depth = template_depth;
          if (nonthrowing && !probe.is_noexcept(*match))
            return false;
          try {
            auto expression = probe.form_call(*match, {source}, target, loc);
            if (nonthrowing)
              return !probe.can_throw(expression);
            return !trivial_only || probe.rank(source, parameter, false) < 99;
          } catch (const Error &e) {
            if (!e.notes.empty())
              throw;
            return false;
          }
        }
        if (!match || dest->is_const)
          return false;
        if (rank(source, dest) >= 99)
          return false;
        if (rank(source, dest, false) >= 99) {
          auto selected = select_initialization(source, dest);
          if (trivial_only || !selected || !available(*selected))
            return false;
          if (nonthrowing && !is_noexcept(*selected))
            return false;
        }
      }
      auto select = [&] {
        return transfer_for(dest, true, !source->lvalue,
                            source->type->is_const);
      };
      auto plan = select();
      if (nonthrowing && !plan.deleted && !plan.no_throw &&
          available(plan.selected)) {
        Parser probe(ctx, {});
        probe.unevaluated = 1;
        probe.template_depth = template_depth;
        probe.require_transfer_parts(dest, true, plan, loc, nullptr);
        plan = select();
      }
      if (plan.method &&
          ((plan.method->ref_qualifier == K::RRef && target->lvalue) ||
           (plan.method->ref_qualifier == K::Ref && !target->lvalue)))
        return false;
      return !plan.deleted && available(plan.selected) &&
             (!trivial_only || plan.trivial) && (!nonthrowing || plan.no_throw);
    }
    diagnostic(loc, "unknown type query '" + op + "'", "E.trait");
  };
  auto saved = unrelated_access;
  unrelated_access = true;
  bool result = test();
  unrelated_access = saved;
  return literal(loc, result, K::Bool);
}
} // namespace cf::front
