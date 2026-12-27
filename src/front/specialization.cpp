#include "front/match.hpp"
#include <algorithm>
#include <utility>

namespace cf::front {
namespace {
// Keep argument lookup in the written scope. In particular, binding the
// first argument must not hide a name in a later argument.
struct SpecializationDeclarator {
  bool &active;
  bool previous = std::exchange(active, true);
  ~SpecializationDeclarator() { active = previous; }
};

void bind_specialization(Context &ctx, TemplateInstance &instance,
                         Template &def) {
  instance.explicit_class = &def;
  instance.explicit_specialization = true;
  instance.from_primary = false;
  ctx.generic[def.name].push_back(&def);
}
} // namespace

// The template arguments of a restored or injected class have already
// been bound. Attach its declaration to the same canonical instance used
// by a written full specialization, without reparsing an argument list.
Template &declare_specialization(Context &ctx, Ty type, const Loc &loc,
                                 bool forward) {
  auto &info = ctx.instances.at(type);
  if (auto previous = info.explicit_class) {
    if (!forward)
      previous->forward = false;
    return *previous;
  }
  auto &primary = *type->record->primary_template;
  auto &def = ctx.templates.emplace_back();
  def.name = primary.name;
  def.scope = primary.scope;
  def.owner = primary.owner;
  def.unit_local = primary.unit_local;
  def.loc = loc;
  def.first_declaration = ++ctx.declarations.epoch;
  def.record = true;
  def.partial = true;
  def.forward = forward;
  bind_specialization(ctx, info, def);
  return def;
}

// [temp.expl.spec] A full class specialization declares a class, not
// a pattern to deduce at each use. Bind the primary's arguments here,
// including defaults. Equivalent type-ids must reach the same class.
void Parser::register_explicit_class(Template &def) {
  const Template *primary = nullptr;
  for (auto candidate : nominable_templates(def.name)) {
    if (!candidate->record || candidate->partial || candidate->owner)
      continue;
    if (primary)
      diagnostic(def.loc, "ambiguous class template '" + def.name + "'",
                 "E.template.specialization");
    primary = candidate;
  }
  if (!primary)
    diagnostic(def.loc, "no primary class template for '" + def.name + "'",
               "E.template.specialization");
  def.name = primary->name;
  def.scope = primary->scope;
  Parser binding(ctx, {});
  binding.ns = scope_name();
  binding.scopes = scopes;
  binding.push();
  binding.template_depth = template_depth + 1;
  string key;
  {
    SpecializationDeclarator access{specialization_declarator};
    key = binding.bind(*primary, def.pattern, {}, def.loc, *this);
  }
  if (key.empty())
    diagnostic(def.loc,
               "invalid arguments for specialization of '" + def.name + "'",
               "E.template.specialization");
  auto type = binding.name_class(*primary, key, def.loc);
  auto found = ctx.instances.find(type);
  if (found == ctx.instances.end() || !type->record ||
      type->record->primary_template != primary)
    diagnostic(def.loc,
               "specialization does not name a class template instance",
               "E.template.specialization");
  auto &info = found->second;
  auto &exact = info.explicit_class;
  if (exact) {
    if (def.forward)
      return;
    if (!exact->forward)
      diagnostic(def.loc, "redefinition of class specialization '" + key + "'",
                 "E.template.redecl");
    def.first_declaration = exact->first_declaration;
    *exact = def;
  } else {
    if (type->record->complete || !ctx.pending_classes.contains(type))
      diagnostic(def.loc,
                 "explicit specialization of '" + key + "' after instantiation",
                 "E.template.specialization");
    bind_specialization(ctx, info, def);
  }
  publish(def.name, nullptr, nullptr, nullptr, exact);
  // Check ordinary members, default arguments and assertions immediately.
  // A declaration alone continues to suppress implicit instantiation.
  if (!def.forward)
    complete_class(type, def.loc);
}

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
  // [temp.expl.spec] A member of an explicitly specialized class is
  // declared like the member of an ordinary class. Each enclosing
  // implicit specialization needs its own template<> instead.
  unsigned enclosing = 0;
  for (auto owner = current.owner; owner; owner = owner->enclosing) {
    auto instance = ctx.instances.find(owner->type);
    if (instance != ctx.instances.end() &&
        !instance->second.explicit_specialization)
      ++enclosing;
  }
  if (current.owner && !ns.empty() &&
      !current.owner->name.starts_with(ns + "::"))
    diagnostic(loc, "specialization outside an enclosing namespace",
               "E.template.scope");
  if (enclosing && !declaration.partial && specialization_heads <= enclosing) {
    auto methods = current.owner->methods;
    for (auto method : methods)
      if (method->name == name && !method->function_template &&
          compatible(method) && eligible(method))
        matches.push_back(method);
  }
  if (matches.empty() && (!current.owner || ctx.generic.contains(name))) {
    auto lookup =
        current.owner ? TemplateLookup::Reference : TemplateLookup::Declarator;
    auto candidates = specialize(name, declaration.pattern, args, loc, nullptr,
                                 nullptr, signature, false, 0, nullptr, lookup);
    for (auto f : candidates)
      if (f->owner == current.owner && compatible(f))
        matches.push_back(f);
  }
  auto target = select_signature(matches);
  if (!target && !matches.empty())
    diagnostic(loc, "ambiguous explicit specialization of '" + name + "'",
               "E.template.specialization");
  if (!target)
    diagnostic(loc,
               "no function template matches the specialization of '" + name +
                   "'",
               "E.template.specialization");
  if (written_instantiation == Instantiation::Implicit &&
      specialization_heads != enclosing + unsigned(target->function_template))
    diagnostic(loc, "wrong number of template<> heads for '" + name + "'",
               "E.template.specialization");
  // N4861 [temp.explicit] limits the placement of an unqualified
  // instantiation after lookup and deduction. N4950 [dcl.meaning]
  // limits the set of function templates considered during deduction.
  if (!current.owner && unqualified_instantiation_lookup() && target->pattern) {
    auto local = nominable_templates(name);
    if (std::ranges::find(local, target->pattern) == local.end())
      diagnostic(loc,
                 "explicit instantiation outside the namespace of '" +
                     target->pattern->name + "'",
                 "E.template.specialization");
  }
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
  Ty type;
  {
    SpecializationDeclarator access{specialization_declarator};
    auto name = qualified_id();
    if (!is("<"))
      diagnostic(loc, "expected a class template-id",
                 "E.template.instantiation");
    type = template_type(name, loc);
  }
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
