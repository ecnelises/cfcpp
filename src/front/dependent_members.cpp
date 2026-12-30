#include "front/dependent.hpp"
#include "front/immediate.hpp"
#include "front/layout.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include <algorithm>
#include <bit>

namespace cf::front {
void Parser::instantiate_members(const Template &def,
                                 const DependentClass &pattern,
                                 Record &record) {
  ClassBodies pending{{}, ctx.pending_bodies};
  record.packing = pattern.packing;
  record.end_packing = pattern.end_packing;
  record.is_class = pattern.is_class;
  record.is_union = pattern.is_union;
  record.is_final = pattern.is_final;
  struct Restore {
    Parser &parser;
    Record *owner;
    Access access;
    ~Restore() {
      parser.owner = owner;
      parser.member_access = access;
    }
  } restore{*this, owner, member_access};
  owner = &record;
  if (!pattern.bases.empty()) {
    if (record.is_union || record.complete || !record.bases.empty())
      diagnostic(record.loc, "invalid base clause", "E.class.base");
    for (auto &b : pattern.bases) {
      auto t = require_input(
          b.type.substitute(ctx, def, scopes.back(), nullptr, this));
      complete_class(t, b.loc);
      auto base = add_base(&record, t, b.loc, b.access, b.is_virtual);
      base->dependent_base = !b.type.fixed;
    }
    finish_bases(&record);
    if (record.primary_template)
      scopes.back().parameter_owner = &record;
  }

  instantiate_nested_types(def, pattern, record);
  instantiate_fields(def, pattern, record);
  complete_layout(record);
  instantiate_methods(def, pattern, record);

  for (auto &mu : pattern.member_usings) {
    auto base = require_input(
        mu.base.substitute(ctx, def, scopes.back(), nullptr, this));
    if (!base || (!base->object() && base->k != K::Enum))
      diagnostic(mu.loc, "invalid base in using-declaration");
    if (base->object()) {
      complete_class(base, mu.loc);
      auto declaring = base->record;
      auto injected = unqualified(declaring->primary_template
                                      ? declaring->primary_template->name
                                      : declaring->name);
      if (mu.kind == MemberUsingKind::Constructor ||
          (mu.kind == MemberUsingKind::Name && mu.name == injected)) {
        inherit_constructors(record, base, mu.loc);
        continue;
      }
    } else if (mu.kind != MemberUsingKind::Name) {
      diagnostic(mu.loc, "invalid using-declaration for an enumeration");
    }
    member_access = mu.access;
    auto name = "::" + base->plain->name + "::" + mu.name;
    if (!import_member(base, name, mu.loc, mu.kind == MemberUsingKind::Type)) {
      diagnostic(mu.loc, "unknown name in using declaration '" + name + "'");
    }
  }
  merge_members(record);
  observe_layout(ctx, record, "definition");
  complete_special_members(record);
  select_virtual_deallocation(record);
  pending.finish(*this);
}

void Parser::instantiate_nested_types(const Template &def,
                                      const DependentClass &pattern,
                                      Record &record) {
  for (auto &ne : pattern.nested_enums) {
    auto full = record.name + "::" + ne.name;
    if (ctx.names.contains(full))
      diagnostic(ne.loc, "conflicting nested enum '" + full + "'");
    auto base = ctx.types[ne.underlying];
    auto t = ctx.types.add({K::Enum, full, base->size(), base->align()});
    t->elem = base;
    t->scoped = ne.scoped;
    t->fixed_base = ne.fixed_base;
    ctx.names.emplace(full, t);
    ctx.type_access[full] = {&record, ne.access};
    record.declared_types.try_emplace(full, ++record.declaration_count);
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).enum_locations.try_emplace(t, ne.loc, nullptr);
    auto &members = ctx.enumerators[t];
    uint64_t next_bits = 0;
    for (auto &e : ne.enumerators) {
      uint64_t bits = next_bits;
      if (e.value) {
        Expr ev = require_input(e.value->substitute(ctx, def, scopes.back()));
        bits = constant(ctx, ev);
      }
      next_bits = bits + 1;
      auto v = ctx.variable(e.name, t, e.loc, Storage::Enumerator);
      v->constant = true;
      v->folded = ctx.literal(e.loc, t, bits);
      if (!ctx.globals.emplace(full + "::" + e.name, v).second)
        diagnostic(e.loc, "duplicate enumerator '" + e.name + "'");
      members.push_back(v);
      if (!ne.scoped) {
        auto binding = record.name + "::" + e.name;
        if (!ctx.globals.emplace(binding, v).second)
          diagnostic(e.loc, "conflicting enumerator '" + e.name + "'");
        ctx.declarations.member_enumerators.emplace(
            binding, std::pair{&record, ne.access});
      }
    }
  }
  for (auto &nc : pattern.nested_classes) {
    auto full = record.name + "::" + nc.name;
    if (ctx.names.contains(full))
      diagnostic(nc.loc, "conflicting nested class '" + full + "'");
    auto &nr = ctx.new_record(full, nc.loc);
    ctx.names[full] = nr.type;
    nr.enclosing = &record;
    nr.type->unit_local = record.type->unit_local;
    ctx.type_access[full] = {&record, nc.access};
    record.declared_types.try_emplace(full, ++record.declaration_count);
    // [temp.inst] The class name is usable in pointer and reference
    // types without instantiating its base clause or members.
    nr.is_class = nc.pattern->is_class;
    nr.is_union = nc.pattern->is_union;
    ctx.pending_member_classes.emplace(
        nr.type,
        PendingMemberClass{
            DelayedBody{
                {}, scopes, def.scope, &record, template_depth, false, &def},
            specialization,
            nc.access,
            0,
            {},
            nc.pattern.get()});
  }
}

void Parser::instantiate_fields(const Template &def,
                                const DependentClass &pattern, Record &record) {
  ValueSubstitution members{ctx, def, scopes.back(), nullptr, &record};
  // Type aliases and class constants share a declaration sequence.
  // In particular a later alias may contain a bound that needs an
  // earlier constant, itself declared using a preceding alias.
  size_t next_alias = 0;
  auto declare_aliases = [&](size_t count) {
    while (next_alias < pattern.aliases.size() &&
           pattern.aliases[next_alias].statics_before <= count) {
      auto &a = pattern.aliases[next_alias++];
      auto type = require_input(
          a.type.substitute(ctx, def, scopes.back(), record.type, this));
      member_access = a.access;
      alias(a.name, type, a.loc);
      if (!def.params.empty())
        ctx.declarations.member_patterns[&record].push_back(
            {a.name, a.type.canonical_tokens(def)});
    }
  };
  Ty replacement = nullptr;
  size_t count = 0;
  for (auto &s : pattern.statics) {
    declare_aliases(count++);
    if (!s.shared_auto)
      replacement = nullptr;
    auto expr = s.type.deduced() ? members.initializer(*s.value) : nullptr;
    auto type = constant_type(def, s.type, expr, s.value->direct_init,
                              replacement, s.loc);
    auto id = record.name + "::" + s.name;
    if (ctx.globals.contains(id))
      diagnostic(s.loc, "redefinition of '" + id + "'", "E.decl.redefinition");
    auto v = ctx.variable(id, type, s.loc, Storage::Global);
    v->owner = &record;
    v->access = s.access;
    v->declared_at = ++record.declaration_count;
    v->constant = true;
    v->inline_storage = !record.type->unit_local;
    v->is_static = record.type->unit_local;
    v->symbol = v->object_symbol(ctx);
    ctx.globals.emplace(id, v);
    if (!def.params.empty())
      ctx.declarations.member_patterns[&record].push_back(
          {s.name, s.type.canonical_tokens(def), v,
           s.value->canonical_tokens(def)});
    if (expr) {
      initialize_constant(*v, expr, false);
    } else {
      v->external = true;
      ctx.static_definitions.emplace(
          v, StaticDefinition{members.defer(s.value, template_depth), true});
    }
  }
  declare_aliases(count);
  for (auto &sa : pattern.static_asserts) {
    auto expr = members.expression(*sa.condition);
    if (!constant(ctx, boolean(expr)))
      diagnostic(sa.loc,
                 sa.message.empty() ? "static assertion failed"
                                    : "static assertion failed: " + sa.message,
                 "E.static_assert");
  }
  for (auto &ue : pattern.using_enums) {
    for (auto *member : ctx.enumerators.at(ue.type))
      import_enumerator(member, ue.loc);
    record.using_enums.push_back({ue.type, ue.loc, ue.access});
  }
  for (auto &field : pattern.fields) {
    auto type = require_input(field.type.substitute_field(
        ctx, def, scopes.back(), record.type, *this));
    auto &loc = field.loc;
    if (field.mutable_field)
      check_mutable(type, loc);
    if (type->k == K::Void)
      diagnostic(loc, "object cannot have type void");
    complete_class(type, loc);
    if (type->object() && type->record->abstract)
      diagnostic(loc, "object of abstract class type '" + type->name + "'",
                 "E.class.abstract");
    if (type->incomplete() && (field.default_value || !flexible_member(type)))
      diagnostic(loc, "incomplete object type '" + type->name + "'");
    auto v = ctx.variable(field.name, type, loc, Storage::Field);
    v->owner = &record;
    v->declared_at = ++record.declaration_count;
    v->mutable_field = field.mutable_field;
    v->access = field.access;
    v->no_unique_address = field.no_unique_address;
    v->packing = field.packing;
    if (field.alignment_expr) {
      auto expr = require_input(field.alignment_expr->substitute(members));
      auto a = constant(ctx, expr);
      if (a && (a > 4096 || !std::has_single_bit(a) ||
                int(a) < field_alignment(type, v->packing)))
        diagnostic(loc, "invalid alignment specifier", "E.attr.alignas");
      v->declared_alignment.requested = v->alignment = int(a);
    }
    if (field.bit_width) {
      auto expr = require_input(field.bit_width->substitute(members));
      set_bit_field_width(*v, expr);
    }
    if (field.default_value)
      save_default(v, members.defer(field.default_value, template_depth));
    add_field(record, *v);
  }
}

void Parser::instantiate_methods(const Template &def,
                                 const DependentClass &pattern,
                                 Record &record) {
  ValueSubstitution members{ctx, def, scopes.back(), nullptr, &record};
  auto member = [&](const auto &decl) {
    Function f;
    f.owner = &record;
    f.loc = decl.loc;
    f.access = decl.access;
    f.declared_at = ++record.declaration_count;
    f.constant = decl.is_constexpr;
    f.is_deleted = decl.is_deleted;
    f.deletion_message = decl.deletion_message;
    f.inline_decl = !decl.is_deleted;
    f.defined = true;
    return f;
  };
  auto explicit_specifier = [&](const auto &decl) {
    return decl.explicit_expr
               ? constant_condition(members.expression(*decl.explicit_expr))
               : decl.is_explicit;
  };
  // Use the same specialization and constraint identity as an out-of-class
  // definition. Keep the canonical tokens for ordering and the bound
  // expression for substitution when overload resolution requests it.
  auto introduce = [&](Function &f, const ValuePattern &constraint,
                       std::optional<bool> satisfied = std::nullopt) {
    f.set_linkage(false);
    f.weak = !f.local;
    f.instantiated = !specialization.empty();
    check_immediate_signature(ctx, f);
    // A member of a class specialization need not itself be a function
    // template. Its enclosing pattern lives with the delayed definition.
    f.constrained = bool(constraint);
    f.symbol =
        ctx.mangle(f, f.owner ? string_view(specialization) : string_view{});
    Tokens clause;
    if (constraint) {
      clause = constraint->canonical_tokens(def);
      f.symbol += "$Q" + hex_bytes(render(clause, true));
    }
    auto *entry = ctx.introduce_function(std::move(f));
    if (constraint) {
      entry->constraint_satisfied = satisfied;
      auto saved = members.defer(constraint, template_depth);
      saved.tokens = std::move(clause);
      ctx.member_constraints.emplace(
          entry, MemberConstraint{std::move(saved), entry->self});
    }
    return entry;
  };
  // Destructors and defaulted comparisons need their exception
  // specifications during class completion.
  auto selected = [&](Function &f, const auto &decl) {
    f.explicit_noexcept = decl.is_noexcept || bool(decl.noexcept_expr);
    f.no_throw = decl.is_noexcept;
    if (decl.noexcept_expr) {
      FunctionBindings args(ctx, f, def, scopes.back());
      auto env = members;
      env.self = f.self;
      env.parameters = &args.parameters;
      env.arguments = &args;
      f.no_throw = constant_condition(env.expression(*decl.noexcept_expr));
    }
    return introduce(f, decl.constraint_expr, true);
  };
  auto constrained_overload = [&](Function &f, const auto &decl) {
    f.no_throw = decl.is_noexcept && !decl.noexcept_expr;
    f.explicit_noexcept = decl.is_noexcept || bool(decl.noexcept_expr);
    auto *entry = introduce(f, decl.constraint_expr);
    if (decl.noexcept_expr)
      ctx.exception_conditions.emplace(
          entry,
          ExceptionCondition{members.defer(decl.noexcept_expr, template_depth),
                             entry->self, nullptr});
    return entry;
  };
  auto overload = [&](Function &f, const auto &decl) {
    f.immediate = decl.is_consteval;
    f.constant |= f.immediate;
    instantiate_parameters(f, def, decl.params);
    return constrained_overload(f, decl);
  };
  for (auto &eq : pattern.defaulted_eqs) {
    if (eq.constraint_expr &&
        !satisfies_pattern(def, *eq.constraint_expr, &record))
      continue;
    Function f;
    f.loc = eq.loc;
    if (eq.is_spaceship) {
      if (eq.ordering.empty()) {
        f.result = ty[K::Auto];
      } else {
        auto it = ctx.names.find("std::" + eq.ordering);
        if (it == ctx.names.end())
          diagnostic(eq.loc, "defaulted three-way comparison needs <compare>",
                     "E.compare.header");
        f.result = it->second;
      }
    } else {
      f.result = ty[K::Bool];
    }
    f.constant = true;
    f.defaulted = true;
    f.inline_decl = true;
    f.defined = true;
    string opname = eq.is_spaceship ? "operator<=>" : "operator==";
    if (!eq.is_friend) {
      f.owner = &record;
      f.name = record.name + "::" + opname;
      f.access = eq.access;
      f.declared_at = ++record.declaration_count;
      f.is_const = true;
      Ty param_ty = ty.ref(ty.qualify(record.type, true));
      f.params.push_back(
          ctx.variable("", param_ty, eq.loc, Storage::Parameter));
      f.self = ctx.variable("this", ty.ptr(ty.qualify(record.type, true)),
                            eq.loc, Storage::Parameter);
    } else {
      f.name = (def.scope.empty() ? "" : def.scope + "::") + opname;
      Ty param_ty =
          eq.by_value ? record.type : ty.ref(ty.qualify(record.type, true));
      f.params.push_back(
          ctx.variable("", param_ty, eq.loc, Storage::Parameter));
      f.params.push_back(
          ctx.variable("", param_ty, eq.loc, Storage::Parameter));
      f.hidden_in.push_back(&record);
    }
    auto *entry = selected(f, eq);
    if (eq.is_friend)
      record.friend_functions.insert(entry);
    record.comparisons.push_back(entry);
  }
  if (!record.comparisons.empty())
    define_comparisons(record);
  for (auto &tc : pattern.ctors) {
    auto f = member(tc);
    f.name = record.name + "::" + unqualified(record.name);
    f.ctor = true;
    f.result = ty[K::Void];
    f.explicit_ctor = explicit_specifier(tc);
    f.defaulted = tc.is_defaulted;
    if (tc.is_copy || tc.is_move) {
      auto type = tc.is_move ? ty.ref(record.type, true)
                             : ty.ref(ty.qualify(record.type, true));
      f.params.push_back(ctx.variable("", type, tc.loc, Storage::Parameter));
      if (tc.is_defaulted)
        f.body = ctx.make(N::Block, tc.loc);
    }
    auto *entry = overload(f, tc);
    if (!entry->is_deleted && !entry->body) {
      auto saved = members.defer(tc.body, template_depth);
      saved.semantic_initializers = tc.inits;
      ctx.delayed.emplace(entry, std::move(saved));
    }
  }
  for (auto &mt : pattern.member_templates) {
    auto &t = ctx.templates.emplace_back();
    t.name = record.name + "::" + mt.name;
    t.scope = def.scope;
    t.loc = mt.loc;
    t.owner = &record;
    t.access = mt.access;
    t.declared_at = ++record.declaration_count;
    t.first_declaration = ++ctx.declarations.epoch;
    t.params = mt.template_params;
    t.environment = {scopes.back()};
    auto fp = std::make_shared<DependentFunction>();
    fp->loc = mt.loc;
    fp->result = mt.result;
    fp->deduced_result = mt.deduced_result;
    fp->params = mt.params;
    fp->return_expr = mt.return_expr;
    fp->is_static = mt.is_static;
    fp->is_const = mt.is_const;
    fp->ref_qualifier = mt.ref_qualifier;
    fp->is_constexpr = mt.is_constexpr;
    fp->is_consteval = mt.is_consteval;
    fp->is_inline = true;
    fp->is_noexcept = mt.is_noexcept;
    fp->noexcept_expr = mt.noexcept_expr;
    Template combined = t;
    combined.params = def.params;
    combined.params.insert(combined.params.end(), t.params.begin(),
                           t.params.end());
    t.body = fp->canonical_signature(combined);
    expand_member_parameters(t);
    if (mt.constraint_expr)
      t.constraint = mt.constraint_expr->canonical_tokens(combined);
    fp->member_context = std::make_shared<Template>(std::move(combined));
    t.func_pattern = std::move(fp);
    ctx.generic[t.name].push_back(&t);
  }
  for (auto &ta : pattern.assigns) {
    auto f = member(ta);
    f.name = record.name + "::operator=";
    f.result = ty.ref(record.type);
    f.defaulted = ta.is_defaulted;
    Ty ptype = ta.is_move ? ty.ref(record.type, true)
                          : ty.ref(ty.qualify(record.type, true));
    f.params.push_back(ctx.variable("", ptype, ta.loc, Storage::Parameter));
    f.self =
        ctx.variable("this", ty.ptr(record.type), ta.loc, Storage::Parameter);
    if (ta.is_defaulted)
      f.body = ctx.make(N::Block, ta.loc, nullptr, {});
    constrained_overload(f, ta);
  }
  for (auto &td : pattern.dtors) {
    if (td.constraint_expr &&
        !satisfies_pattern(def, *td.constraint_expr, &record))
      continue;
    auto f = member(td);
    f.name = record.name + "::~" + unqualified(record.name);
    f.dtor = true;
    f.result = ty[K::Void];
    f.defaulted = td.is_defaulted;
    f.self =
        ctx.variable("this", ty.ptr(record.type), td.loc, Storage::Parameter);
    if (td.is_defaulted)
      f.body = ctx.make(N::Block, td.loc, nullptr, {});
    auto *entry = selected(f, td);
    if (td.body)
      ctx.delayed.emplace(entry, members.defer(td.body, template_depth));
  }
  for (auto &tm : pattern.methods) {
    Ty res = nullptr;
    if (tm.deduced_result != DeducedType::None) {
      res = tm.deduced_result == DeducedType::DecltypeAuto ? ty.decltype_auto
                                                           : ty[K::Auto];
    } else {
      res = require_input(
          tm.result.substitute(ctx, def, scopes.back(), record.type, this));
      if (!res || res->is_volatile || res->array() || res->k == K::Fn ||
          (tm.is_conversion && res->k == K::Void))
        diagnostic(tm.loc, "invalid return type in template member function");
    }
    auto f = member(tm);
    f.name = tm.is_conversion ? record.name + "::operator " + res->name
                              : record.name + "::" + tm.name;
    f.explicit_ctor = tm.is_conversion && explicit_specifier(tm);
    f.result = res;
    if (tm.deduced_result != DeducedType::None)
      f.return_pattern = res;
    f.is_static = tm.is_static;
    f.is_const = tm.is_const;
    f.ref_qualifier = tm.ref_qualifier;
    auto *mf = overload(f, tm);
    if (!tm.is_deleted)
      ctx.delayed.emplace(mf, members.defer(tm.return_expr, template_depth));
  }
}
} // namespace cf::front
