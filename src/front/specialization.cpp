#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
// [temp.deduct.decl] Deduce against the entire declared function type.
// The winning specialization has the primary's cache entry and linkage
// name. It must not become a separate non-template overload.
Function *Parser::specialization_target(const Function &current,
                                        const Template &declaration) {
  auto &loc = current.loc;
  auto &name = current.name;
  for (auto param : current.params)
    if (param->has_initializer())
      diagnostic(param->loc,
                 "an explicit specialization cannot supply a default argument",
                 "E.template.specialization");
  Args args;
  auto signature = current.type(ty);
  for (auto t : signature->params) {
    auto value = ctx.make(N::Empty, loc, t->ref() ? t->elem : t);
    value->lvalue = t->k == K::Ref;
    value->xvalue = t->k == K::RRef;
    args.push_back(value);
  }
  Overloads matches;
  auto compatible = [&](Function *candidate) {
    return candidate->variadic == current.variadic &&
           candidate->result == current.result &&
           candidate->is_const == current.is_const &&
           candidate->is_volatile == current.is_volatile &&
           candidate->ref_qualifier == current.ref_qualifier &&
           candidate->explicit_object() == current.explicit_object() &&
           std::ranges::equal(
               candidate->params, current.params,
               [](auto a, auto b) { return a->type->plain == b->type->plain; });
  };
  if (current.owner) {
    // [temp.expl.spec] Non-template members of implicit class
    // specializations can be specialized independently of their siblings.
    auto instance = ctx.instances.find(current.owner->type);
    if (instance != ctx.instances.end() &&
        !instance->second.explicit_specialization) {
      auto methods = current.owner->methods;
      for (auto method : methods)
        if (method->name == name && !method->function_template &&
            compatible(method) && eligible(method))
          matches.push_back(method);
    }
  } else {
    auto candidates =
        specialize(name, declaration.pattern, args, loc, nullptr, nullptr,
                   signature, false, 0, nullptr, TemplateLookup::Declarator);
    for (auto f : candidates) {
      if (f->owner || !compatible(f))
        continue;
      matches.push_back(f);
    }
  }
  Function *target = nullptr;
  if (matches.size() == 1)
    target = matches.front();
  else if (!matches.empty()) {
    auto selected = best_overload(matches, args, nullptr);
    if (selected)
      target = *selected;
    else if (selected.error().kind == OverloadFailure::Deleted)
      target = selected.error().deleted;
    else
      diagnostic(loc, "ambiguous explicit specialization of '" + name + "'",
                 "E.template.specialization");
  }
  if (!target)
    diagnostic(loc,
               "no function template matches the specialization of '" + name +
                   "'",
               "E.template.specialization");
  if (written_instantiation == Instantiation::Implicit &&
      !target->explicit_specialization &&
      (target->body || target->body_use == Function::BodyUse::Direct ||
       (!target->owner && target->body_requested()) ||
       target->instantiation != Instantiation::Implicit))
    diagnostic(loc,
               "explicit specialization of '" + name + "' after instantiation",
               "E.template.specialization");
  if ((written_instantiation == Instantiation::Implicit ||
       current.explicit_noexcept) &&
      is_noexcept(target) != current.no_throw)
    diagnostic(loc, "incompatible exception specification for '" + name + "'",
               "E.except.spec");
  return target;
}
namespace {
void check_instantiation(Instantiation previous, Instantiation next, Loc loc) {
  if (previous == Instantiation::Definition)
    fail(loc,
         next == Instantiation::Definition
             ? "duplicate explicit instantiation definition"
             : "extern template follows an explicit instantiation definition",
         "E.template.instantiation");
}
} // namespace

void Parser::instantiate_definition(Function &target, Instantiation kind,
                                    Loc loc) {
  // [temp.explicit] The named specialization keeps the primary's defaults,
  // body and linkage. A previous explicit specialization takes precedence.
  if (target.explicit_specialization)
    return;
  check_instantiation(target.instantiation, kind, loc);
  target.instantiation = kind;
  if (kind == Instantiation::Definition && !target.is_deleted) {
    if (!target.defined && !target.defaulted)
      diagnostic(loc, "explicit instantiation requires a template definition",
                 "E.template.instantiation");
    require_body(&target, loc);
  }
}

void Parser::instantiate_record(Instantiation kind, Loc loc) {
  bool is_union = pop().is("union");
  auto name = qualified_id();
  if (!is("<"))
    diagnostic(loc, "expected a class template-id", "E.template.instantiation");
  auto type = template_type(name, loc);
  need(";");
  if (!type->object() || !ctx.instances.contains(type) ||
      type->record->is_union != is_union || !type->record->complete)
    diagnostic(loc, "explicit instantiation requires a defined class template",
               "E.template.instantiation");
  auto &instance = ctx.instances.at(type);
  if (instance.explicit_specialization)
    return;
  check_instantiation(instance.instantiation, kind, loc);
  instance.instantiation = kind;
  // Member templates and members whose constraints are unsatisfied do
  // not participate. A definition only covers members defined so far.
  auto methods = type->record->methods;
  for (auto f : methods)
    if (!f->function_template && !f->is_deleted && !f->defaulted && !f->pure &&
        (kind == Instantiation::Declaration || f->defined) && eligible(f))
      instantiate_definition(*f, kind, loc);
}
} // namespace cf::front
