#include "front/constraints.hpp"
#include "front/function_pattern.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
Ty element_type(Ty t) {
  while (t->array())
    t = t->elem;
  return t;
}
void finish(SpecialMember &operation) {
  // Preserve the result for a possible later '= default'. A merely
  // declared user-provided operation can supply a different body.
  operation.deleted_if_defaulted = operation.deleted;
  auto f = operation.method;
  if (!f)
    return;
  if (f->defaulted) {
    f->is_deleted |= operation.deleted;
    if (!f->explicit_noexcept)
      f->no_throw = operation.no_throw;
    if (f->is_deleted)
      f->body = nullptr;
    else
      f->constant = true;
  } else {
    operation.trivial = false;
    if (f->dtor && !f->explicit_noexcept)
      f->no_throw = operation.no_throw;
  }
  operation.deleted = f->is_deleted;
  operation.no_throw = f->no_throw;
}
} // namespace

SpecialMember destruction_of(Ty type) {
  if (type->ref())
    return {};
  if (type->incomplete())
    return {.deleted = true};
  auto elem = element_type(type);
  return elem->object() ? elem->record->destructor : SpecialMember{};
}
SpecialMember default_construction_of(Ty type) {
  if (type->ref() || type->incomplete())
    return {.deleted = true};
  auto elem = element_type(type);
  return elem->object() ? elem->record->default_ctor : SpecialMember{};
}

namespace {
// [class.default.ctor] This is a question about the declaration. Deduction,
// constraints, access, and deletion matter only when a call is considered.
bool declares_default_template(Context &ctx, const Record &r) {
  if (!r.has_constructor_template)
    return false;
  auto it = ctx.generic.find(r.name + "::" + unqualified(r.name));
  if (it == ctx.generic.end())
    return false;
  for (auto def : it->second) {
    if (!def->constructor)
      continue;
    auto forms = parameter_forms(*def);
    if (forms && std::ranges::all_of(*forms, [](Tokens &form) {
          return (form.size() == 1 && form[0].is("void")) ||
                 expands_parameter(form) ||
                 parameter_default(form) != form.end();
        }))
      return true;
  }
  return false;
}

DefaultConstructor default_form(Context &ctx, const Record &r, bool declared,
                                bool ordinary_default) {
  if ((r.lambda && !r.captureless) || r.anonymous_union)
    return DefaultConstructor::None;
  if (ordinary_default) {
    if (!r.default_ctor.method && declares_default_template(ctx, r))
      return DefaultConstructor::Template;
    return DefaultConstructor::Declared;
  }
  if (!declared && !r.has_constructor_template)
    return DefaultConstructor::Implicit;

  // An inherited non-template default constructor provides an implicit
  // derived default even alongside a derived constructor template. A
  // derived template can hide an inherited template of the same form.
  bool inherited_template = false;
  for (auto edge : r.inherited_bases) {
    auto kind = edge->type->record->default_form;
    if (kind == DefaultConstructor::Template)
      inherited_template = true;
    else if (kind != DefaultConstructor::None)
      return DefaultConstructor::Implicit;
  }
  if (declares_default_template(ctx, r))
    return DefaultConstructor::Template;
  return inherited_template ? DefaultConstructor::Implicit
                            : DefaultConstructor::None;
}
} // namespace

// A base or member can require deduction of a constructor template. Wait
// for a use of the containing default constructor before substituting its
// signature. A mere class definition must not instantiate a template
// default argument or the selected constructor body.
void Parser::complete_default(Record &r) {
  if (!r.pending_default)
    return;
  auto &ctor = r.default_ctor;
  if (r.default_form == DefaultConstructor::Template) {
    Parser probe(ctx, {});
    probe.template_depth = template_depth;
    probe.unevaluated = 1;
    auto name = r.name + "::" + unqualified(r.name);
    auto set = probe.functions(name, {}, r.loc);
    auto chosen = probe.best_overload(set, {}, nullptr);
    ctor.method = chosen ? *chosen : nullptr;
    ctor.deleted = !chosen;
    ctor.no_throw = chosen && (*chosen)->no_throw;
  } else if (!ctor.deleted) {
    for (auto field : r.fields) {
      if (field->has_initializer() || (r.abstract && field->is_virtual_base))
        continue;
      auto elem = element_type(field->type);
      if (!elem->object())
        continue;
      complete_default(*elem->record);
      auto &sub = elem->record->default_ctor;
      auto method = sub.method;
      ctor.deleted |=
          sub.deleted || (method && !method->owner->permits(
                                        method->access, &r, ctor.method,
                                        field->is_base ? &r : method->owner));
      ctor.no_throw &= sub.no_throw;
    }
    finish(ctor);
  }
  r.pending_default = false;
}

bool const_default_constructible(Ty type, int year) {
  auto elem = element_type(type);
  if (elem->k == K::Null)
    return year >= 26;
  return elem->object() && elem->record->const_default;
}

void Parser::require_destructor(Ty type, const Loc &loc, bool check_access) {
  if (type->incomplete())
    return;
  auto dtor = destruction_of(type);
  if (check_access && dtor.method) {
    auto declaring = dtor.method->owner;
    require_access(*dtor.method, loc,
                   declaring == initializing_base ? owner : declaring);
  }
  if (!dtor.no_throw && !unevaluated)
    ctx.exceptions = true;
  if (dtor.deleted)
    diagnostic(loc, "use of deleted destructor for '" + type->name + "'",
               "E.dtor.deleted");
  if (!dtor.trivial)
    request_destruction(*element_type(type)->record, loc, true);
}

// [class.base.init], [temp.inst] A non-delegating constructor can need
// cleanup even if the complete object is never destroyed. The check of
// access to members and bases belongs to the enclosing class, not to a
// caller which merely causes the definitions to be instantiated.
void Parser::request_destruction(Record &r, const Loc &loc, bool include_self) {
  if (unevaluated)
    return;
  // Virtual dispatch can require the final overrider independently of
  // the call that first requested it. Its subobject cleanups belong to
  // that definition, even if the initiating statement is discarded.
  struct Restore {
    bool &uses;
    bool saved = uses;
    ~Restore() { uses = saved; }
  } restore{discarded_use};
  if (include_self && r.virtual_destructor)
    discarded_use = false;
  if (include_self) {
    if (auto method = r.destructor.method) {
      if (!method->defaulted_first() || method->contracts)
        require_body(method, loc);
      // [class.dtor] A user-provided destructor names its subobject
      // destructors in the definition. Its declaration may be all that
      // is present in this translation unit (e.g. an opaque handle).
      if (!method->defaulted_first())
        return;
    }
  }
  if (r.is_union)
    return;
  for (auto field : r.fields) {
    if (r.abstract && field->is_virtual_base)
      continue;
    auto part = element_type(field->type);
    if (part->object() && !part->record->destructor.trivial)
      request_destruction(*part->record, loc, true);
  }
}

// An MSVC client calls non-trivial constructors and destructors of
// exported classes and can take the address of an implicit assignment.
// Materialize these entries without adding declarations to class lookup
// or changing the special member properties of an aggregate.
void Parser::export_special_members(Record &r) {
  auto make = [&](bool ctor, bool dtor, bool no_throw, Ty param = nullptr) {
    auto &f = ctx.functions.emplace_back();
    f.name = r.name + "::" + (dtor ? "~" : "") + unqualified(r.name);
    f.loc = r.loc;
    f.owner = &r;
    f.result = ty[K::Void];
    f.ctor = ctor;
    f.dtor = dtor;
    f.defined = f.weak = f.inline_decl = f.defaulted = true;
    f.no_throw = no_throw;
    f.self = ctx.variable("this", ty.ptr(r.type), r.loc, Storage::Parameter);
    if (param)
      f.params.push_back(ctx.variable("", param, r.loc, Storage::Parameter));
    f.symbol = ctx.mangle(f);
    return &f;
  };
  auto emit = [&](Function *f) {
    require_body(f, f->loc);
    ctx.dll_linkage(f->symbol, r.dll, f->loc, true, f->local);
  };
  if (!r.polymorphic() && r.virtual_bases.empty()) {
    for (bool ctor : {true, false}) {
      auto &op = ctor ? r.default_ctor : r.destructor;
      if (op.deleted || op.trivial)
        continue;
      auto f = op.method;
      if (f && !f->defaulted_first())
        continue;
      if (!f) {
        if (ctor && r.default_form == DefaultConstructor::Template)
          continue;
        f = make(ctor, !ctor, op.no_throw);
        Parser body(ctx, {});
        body.owner = &r;
        body.ns = scope_of(r.name);
        body.fn = f;
        body.self = f->self;
        f->body = ctx.make(N::Block, r.loc, nullptr,
                           body.member_prelude(f, {}, nullptr, {}));
      }
      emit(f);
    }
  }
  // Share the callable identities used for explicit assignment calls and
  // pointers to members. A second synthesized definition would duplicate
  // the export when the same unit also names the operator.
  Overloads implicit;
  ctx.include_assignments(&r, implicit);
  for (auto f : implicit)
    if (!f->is_deleted)
      emit(f);
  for (bool assign : {false, true}) {
    for (bool move : {false, true}) {
      auto plan = transfer_for(r.type, assign, move, false);
      if (plan.deleted || plan.move != move || (!assign && plan.trivial))
        continue;
      auto f = plan.selected;
      if ((!f && assign) || (f && !f->defaulted_first()))
        continue;
      if (!f) {
        auto src = ty.ref(ty.qualify(r.type, plan.const_source), move);
        f = make(true, false, plan.no_throw, src);
      }
      emit(f);
    }
  }
}

// [class.default.ctor], [class.dtor], [except.spec]. A body which contains a
// throw does not by itself make a destructor potentially throwing. The
// implicit specification depends on the bases and non-static data members.
void Parser::complete_special_members(Record &r) {
  complete_copy_parameters(r);
  {
    // Resolve transfer constraints once, with the complete class in
    // scope. Declaration and implicit-member rules still see every
    // declaration. Overload ranking only considers satisfied ones.
    Overloads transfers;
    bool constrained = false;
    for (auto *method : r.methods) {
      if (!transfer_member(*method) || !eligible(method))
        continue;
      constrained |= method->constrained;
      transfers.push_back(method);
    }
    r.subsumed_transfers.clear();
    if (constrained && transfers.size() > 1) {
      auto pattern = [&](Function *f) {
        return member_constraint_pattern(f->loc, ctx.member_constraints.at(f));
      };
      for (auto *a : transfers) {
        if (!a->constrained || !ctx.member_constraints.contains(a))
          continue;
        for (auto *b : transfers) {
          // [special] Compare members of the same kind, including the
          // cv- and ref-qualifiers of an assignment operator.
          if (a == b || a->ctor != b->ctor ||
              a->non_object_parameters().front()->type !=
                  b->non_object_parameters().front()->type ||
              a->is_const != b->is_const || a->is_volatile != b->is_volatile ||
              a->ref_qualifier != b->ref_qualifier)
            continue;
          if (!b->constrained || (ctx.member_constraints.contains(b) &&
                                  more_constrained(pattern(a), pattern(b)) &&
                                  !more_constrained(pattern(b), pattern(a))))
            r.subsumed_transfers.push_back({a, b});
        }
      }
    }
  }
  auto &ctor = r.default_ctor;
  auto &dtor = r.destructor;
  bool virtual_dtor = false;
  bool declared_ctor = false;
  bool provided_ctor = r.has_provided_constructor_template;
  Overloads defaults;
  Overloads dtors;
  bool dynamic = !r.virtual_bases.empty();
  for (auto f : r.methods) {
    dynamic |= f->is_virtual;
    if (f->dtor)
      dtors.push_back(f);
    if (f->ctor && !f->function_template) {
      declared_ctor = true;
      provided_ctor |= !f->defaulted && !f->is_deleted;
      if (f->params.empty() || f->params.front()->has_initializer())
        defaults.push_back(f);
    }
  }
  if (!defaults.empty()) {
    auto chosen = best_overload(defaults, {}, nullptr);
    if (chosen)
      ctor.method = *chosen;
    else if (chosen.error().kind == OverloadFailure::Deleted)
      ctor.method = chosen.error().deleted;
  }
  if (!dtors.empty()) {
    if (dtors.size() == 1) {
      dtor.method = dtors.front();
    } else {
      Node obj{N::Empty, {}, r.type};
      obj.lvalue = true;
      auto chosen = best_overload(dtors, {}, &obj);
      if (chosen)
        dtor.method = *chosen;
      else if (chosen.error().kind == OverloadFailure::Deleted)
        dtor.method = chosen.error().deleted;
      else
        diagnostic(dtors.back()->loc,
                   "ambiguous destructor for '" + r.name + "'",
                   "E.dtor.ambiguous");
    }
    virtual_dtor |= dtor.method && dtor.method->is_virtual;
  }
  for (auto base : r.bases) {
    dynamic |= base->type->record->polymorphic();
    virtual_dtor |= base->type->record->virtual_destructor;
  }
  r.default_form = default_form(ctx, r, declared_ctor, !defaults.empty());
  r.pending_default = r.default_form == DefaultConstructor::Template;
  ctor.deleted |=
      (r.default_form == DefaultConstructor::None && !r.anonymous_union) ||
      (r.default_form == DefaultConstructor::Declared && !ctor.method);
  ctor.trivial = !dynamic && !r.pending_default;
  dtor.trivial = !virtual_dtor;
  const bool relaxed_union = r.is_union && ctx.opt.dialect.year >= 26;
  const bool revised = ctx.opt.dialect.applies("CWG3189-20260519");
  const bool initialized_union =
      r.is_union && std::ranges::any_of(r.fields, [](auto field) {
        return field->has_initializer();
      });
  // [dcl.init] A user-provided constructor can leave a member
  // uninitialized. Otherwise every subobject needs its own initializer
  // or the same const-default-constructibility guarantee.
  r.const_default = !r.is_union || r.fields.empty() || initialized_union;
  bool all_const = r.is_union && !r.fields.empty();
  for (auto field : r.fields) {
    Ty t = field->type;
    if (r.abstract && field->is_virtual_base) {
      // [except.spec] An abstract class does not construct this base,
      // but a virtual destructor still inherits its exception risk.
      if (virtual_dtor)
        dtor.no_throw &= destruction_of(t).no_throw;
      continue;
    }
    auto elem = element_type(t);
    auto sub_dtor = destruction_of(t);
    auto unavailable = [&](Function *method, Function *caller) {
      return method &&
             !method->owner->permits(method->access, &r, caller,
                                     field->is_base ? &r : method->owner);
    };
    dtor.no_throw &= sub_dtor.no_throw;
    all_const &= elem->is_const;
    if (revised && (r.is_union || field->anonymous_union)) {
      // CWG3189 considers variants in the enclosing union-like class.
      // The synthetic anonymous union holder has no user-written
      // constructors of its own and is not itself a variant.
      auto variant = [&](Variable *part) {
        auto operation = destruction_of(part->type);
        if (provided_ctor || part->has_initializer())
          dtor.deleted |= operation.deleted || !operation.trivial ||
                          unavailable(operation.method, dtor.method);
        if (part->has_initializer())
          ctor.deleted |=
              operation.deleted || unavailable(operation.method, ctor.method);
      };
      if (field->anonymous_union) {
        for (auto part : t->record->fields)
          variant(part);
      } else
        variant(field);
    } else {
      if (!relaxed_union) {
        dtor.trivial &= sub_dtor.trivial;
        dtor.deleted |= sub_dtor.deleted ||
                        unavailable(sub_dtor.method, dtor.method) ||
                        (r.is_union && !sub_dtor.trivial);
      } else if (field->has_initializer() && !sub_dtor.trivial)
        dtor.deleted = true;
      if (!relaxed_union || field->has_initializer())
        ctor.deleted |=
            sub_dtor.deleted || unavailable(sub_dtor.method, ctor.method);
    }
    if (field->has_initializer()) {
      ctor.trivial = false;
      ctor.no_throw &= !can_throw(field->init);
      continue;
    }
    if (r.is_union && (initialized_union || relaxed_union))
      continue;
    if (!r.is_union && elem->object() && elem->record->pending_default &&
        (r.default_form == DefaultConstructor::Implicit ||
         (ctor.method && ctor.method->defaulted_first()))) {
      r.pending_default = true;
      ctor.trivial = false;
    } else {
      auto sub_ctor = default_construction_of(t);
      if (unavailable(sub_ctor.method, ctor.method))
        sub_ctor.deleted = true;
      ctor.trivial &= sub_ctor.trivial;
      ctor.no_throw &= sub_ctor.no_throw;
      ctor.deleted |= sub_ctor.deleted || (r.is_union && !sub_ctor.trivial);
    }
    if (!r.is_union && !const_default_constructible(t, ctx.opt.dialect.year)) {
      r.const_default = false;
      if (elem->is_const)
        ctor.deleted = true;
    }
  }
  ctor.deleted |= all_const && !relaxed_union;
  finish(ctor);
  // An explicitly defaulted declaration needs its deletion status as
  // soon as the class is complete, including in a class specialization.
  if (ctor.method && ctor.method->defaulted_first())
    complete_default(r);
  if (r.default_form == DefaultConstructor::Template ||
      (ctor.method && !ctor.method->defaulted && !ctor.method->is_deleted))
    r.const_default = true;
  // [class.default.ctor] Anonymous unions have no implicitly declared
  // default constructor. Their enclosing class initializes the variant
  // itself. Do not apply a named union's constructor test to that slot.
  if (relaxed_union && !revised && !r.anonymous_union &&
      (ctor.deleted || !ctor.trivial))
    dtor.deleted = true;
  finish(dtor);
  if (!dtor.no_throw && !dtor.deleted) {
    for (auto base : r.bases) {
      auto parent = base->type->record;
      if (parent->virtual_destructor && parent->destructor.no_throw)
        diagnostic(dtor.method ? dtor.method->loc : r.loc,
                   "potentially throwing destructor overrides a non-throwing "
                   "virtual destructor",
                   "E.virtual.signature");
    }
  }
}
} // namespace cf::front
