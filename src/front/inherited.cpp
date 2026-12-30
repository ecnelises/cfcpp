#include "front/parser.hpp"
#include "front/temporary.hpp"
#include <algorithm>

namespace cf::front {
// [class.qual], [namespace.udecl] A typedef or a template parameter in
// using T::T may already have been resolved by qualified_id.
bool Parser::inherit_constructors(const string &name,
                                  const Qualifier &qualifier, const Loc &loc) {
  auto path = scope_of(name);
  if (path.empty())
    return false;
  auto id = unqualified(name);
  auto spelling = unqualified(path);
  if (qualifier.spelling != id && spelling.substr(0, spelling.find('<')) != id)
    return false;
  auto type = qualifier.type;
  if (!type || !type->object())
    return false;
  inherit_constructors(*owner, type, loc);
  return true;
}

void Parser::inherit_constructors(Record &derived, Ty type, const Loc &loc) {
  auto edge = std::ranges::find_if(derived.bases, [&](auto base) {
    return base->type->plain == type->plain;
  });
  if (edge == derived.bases.end())
    diagnostic(loc, "inherited constructor must name a direct base",
               "E.ctor.base");
  auto &bases = derived.inherited_bases;
  if (std::ranges::find(bases, *edge) != bases.end())
    diagnostic(loc, "duplicate constructor using-declaration",
               "E.ctor.duplicate");
  bases.push_back(*edge);
  ctx.inheriting[derived.name + "::" + unqualified(derived.name)] = &derived;
}

void Parser::inherited_candidates(Overloads &result, Record &record,
                                  const Args &args, const Loc &loc,
                                  bool implicit) {
  for (auto edge : record.inherited_bases) {
    auto &name = edge->type->record->name;
    auto path = name + "::" + unqualified(name);
    auto candidates = implicit ? converting_constructors(path, args, loc)
                               : functions(path, args, loc);
    for (auto ctor : candidates) {
      if (!ctor->ctor)
        continue;
      // [over.match.funcs] Exclude a one-argument reference along
      // the inheritance chain, including a deduced forwarding reference.
      if (args.size() == 1 && !ctor->params.empty()) {
        auto param = ctor->params.front()->type;
        if (param->ref() && param->elem->object()) {
          auto middle = param->elem->record;
          if (record.offset_to(middle, false) != -1 &&
              middle->offset_to(ctor->owner, false) != -1)
            continue;
        }
      }
      if (std::ranges::find(result, ctor) == result.end())
        result.push_back(ctor);
    }
  }
}

// [class.inhctor.init] Keep the actual constructor as the selected
// function. Intermediate classes on a nominated path are initialized
// memberwise even when their own default constructor is deleted.
Expr Parser::invoke_constructor(Record &target, Function *ctor, Args args,
                                Loc loc) {
  if (ctor->owner == &target)
    return invoke(ctor, std::move(args), nullptr, loc);

  // Coalesce all paths to a shared virtual base at the complete object.
  // An unrelated occurrence of the same class still uses its default
  // constructor when no using-declaration leads through it.
  std::unordered_set<Variable *> paths;
  auto collect = [&](auto &&walk, Record *r) -> bool {
    if (r == ctor->owner)
      return true;
    bool found = false;
    for (auto edge : r->inherited_bases) {
      if (!walk(walk, edge->type->record))
        continue;
      found = true;
      paths.insert(edge->is_virtual_base
                       ? target.virtual_base(edge->type->record)
                       : edge);
    }
    return found;
  };
  collect(collect, &target);
  bool selected = false, shared = false;
  auto build = [&](auto &&initialize, Record &r, bool in_virtual) -> Expr {
    if (&r == ctor->owner) {
      if (selected)
        diagnostic(loc,
                   "constructor inherited through multiple base subobjects",
                   "E.ctor.ambiguous");
      selected = true;
      shared = in_virtual;
      return ctx.make(N::Construct, loc, r.type, {}, "inherited base");
    }
    Parser p(ctx, {});
    p.owner = &r;
    p.ns = scope_of(r.name);
    p.template_depth = template_depth;
    p.unevaluated = unevaluated;
    p.discarded_use = discarded_use;
    auto init = ctx.make(N::Init, loc, r.type, {}, "default");
    for (auto field : r.fields) {
      if (field->is_virtual_base && &r != &target) {
        init->children.push_back(nullptr);
        continue;
      }
      p.initializing_base = field->is_base ? field->type->record : nullptr;
      Expr part;
      if (paths.contains(field))
        part = initialize(initialize, *field->type->record,
                          in_virtual || field->is_virtual_base);
      else if (field->has_initializer())
        part = p.default_at(p.member_default(field), r.loc, r.name);
      else
        part = p.default_initialize(field->type, loc);
      if (!unevaluated && !discarded_use)
        check_member_binding(field, part, loc);
      init->children.push_back(part);
    }
    return init;
  };
  auto init = build(build, target, false);
  if (!selected)
    diagnostic(loc, "no base subobject for inherited constructor",
               "E.ctor.base");
  auto call = invoke(ctor, std::move(args), nullptr, loc, nullptr, &target);
  if (!unevaluated)
    request_destruction(target, loc, false);
  auto result =
      ctx.make(N::Construct, loc, target.type, {call, init}, "inherited");
  result->fn = ctor;
  result->bits = shared;
  return result;
}

bool Parser::constructor_viable(Record &target, Function *ctor,
                                const Args &args, const Loc &loc,
                                bool nonthrowing) {
  // [meta.unary.prop, meta.rel] Form the complete initialization in an
  // unrelated context. Even a noexcept constructor may require a throwing
  // default argument or a deleted copy of a by-value parameter.
  Parser probe(ctx, {});
  probe.unevaluated = 1;
  probe.template_depth = template_depth;
  probe.unrelated_access = true;
  if (nonthrowing && !probe.is_noexcept(ctor))
    return false;
  try {
    for (auto param : ctor->params) {
      auto type = param->type;
      probe.complete_class(type, loc);
      if (type->object()) {
        auto dtor = destruction_of(type);
        if (type->record->abstract || dtor.deleted ||
            (dtor.method && dtor.method->access != Access::Public))
          return false;
      }
    }
    if (ctor->owner != &target) {
      auto expr = probe.invoke_constructor(target, ctor, args, loc);
      return !nonthrowing || !probe.can_throw(expr);
    }
    // Do not require a body or force a deferred exception specification
    // when the query only asks whether this constructor is viable.
    auto expr = probe.form_call(ctor, args, nullptr, loc);
    return !nonthrowing || !probe.can_throw(expr);
  } catch (const Error &e) {
    if (!e.notes.empty())
      throw;
    return false;
  }
}
} // namespace cf::front
