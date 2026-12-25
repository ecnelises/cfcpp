#include "front/diagnostic.hpp"
#include "front/match.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
// Class specializations already retain a TemplateInstance for deduction.
// Collect the corresponding bindings for other entities only when reflected,
// including conversions, defaults and expanded packs.
uint64_t ReflectionStore::application(Parser &source, const Template &def,
                                      const vector<Tokens> &args, Loc loc,
                                      uint64_t entity, Ty alias_type) {
  if (entity && arguments.contains(entity))
    return entity;
  Parser binding(ctx, def.body);
  binding.scopes = source.scopes;
  binding.ns = source.scope_name();
  binding.template_depth = source.template_depth + 1;
  binding.push();
  auto key = binding.bind(def, args, {}, loc, source);
  if (key.empty())
    fail(loc, "invalid specialization of '" + def.name + "'", "E.template");
  if (alias_type)
    entity = alias(key, alias_type, def.loc, &def);
  entries.at(entity).pattern = &def;
  arguments.try_emplace(entity, template_instance(def, binding.scopes.back()));
  return entity;
}

// [meta.reflection.substitute] Preserve the category of every argument.
// A probe may reject a substitution in the immediate context. Diagnostics
// from instantiating a nested definition must still reach the caller.
uint64_t ReflectionStore::substitute(const EvaluationContext &evaluation,
                                     const Reflection &r, Operands args,
                                     Loc loc, SemanticEvent &event) {
  if (r.kind != Entity::Template)
    fail(loc, "expected a template", "E.reflect.exception");
  const auto &def = *r.pattern;
  try {
    if (!def.partial)
      return substitute_resolved(evaluation, def, args, loc, event);
    if (event)
      event.row()["binding"] = "syntax";
    return substitute_syntax(evaluation, r, args, loc);
  } catch (const Error &e) {
    if (invalid_signature(e) ||
        (e.notes.empty() &&
         (e.code == "E.parse" || e.code == "E.splice.type" ||
          e.code == "E.reflect.name" || e.code == "E.reflect.overload" ||
          e.code == "E.reflect.placeholder" || e.code == "E.template.address" ||
          e.code == "E.constexpr"))) {
      event.reject(e, "substitution-failed");
      return 0;
    }
    throw;
  }
}

uint64_t
ReflectionStore::substitute_resolved(const EvaluationContext &evaluation,
                                     const Template &def, Operands args,
                                     const Loc &loc, SemanticEvent &event) {
  Parser source(ctx, {});
  if (!evaluation.module.empty())
    source.ns = evaluation.module;
  source.template_depth = 1;
  vector<TemplateArgument> resolved;
  resolved.reserve(args.size());
  bool types = true;
  for (auto id : args) {
    const auto &arg = get(id, loc);
    if (arg.represents_type()) {
      resolved.push_back({arg.type});
      continue;
    }
    types = false;
    if (arg.kind == Entity::Template) {
      // Use the reflected declaration even when a later declaration has
      // introduced another candidate with the same unqualified name.
      auto it = ctx.generic.find(arg.name);
      Template *found = nullptr;
      if (it != ctx.generic.end())
        for (auto pattern : it->second)
          if (pattern == arg.pattern)
            found = pattern;
      if (!found)
        fail(loc, "unavailable reflected template argument", "E.reflect.name");
      resolved.push_back({found->placeholder(ctx.types)});
      continue;
    }
    if (arg.kind != Entity::Value && arg.kind != Entity::Object &&
        arg.kind != Entity::Variable && arg.kind != Entity::Binding &&
        arg.kind != Entity::Function && arg.kind != Entity::Enumerator)
      fail(loc, "expected a valid template argument", "E.reflect.exception");
    resolved.push_back({nullptr, source.reflected_expression(arg, loc)});
  }
  if (event)
    event.row()["binding"] = types ? "types" : "arguments";

  if (def.kind() == TemplateKind::Function)
    return source.reflect_template_function(
        def.name, TemplateArguments(resolved), loc, &def, &event);

  if (def.variable || def.is_concept) {
    TemplateInstance instance;
    auto value = source.apply_variable(def, loc, TemplateArguments(resolved),
                                       source, 0, &instance);
    if (def.is_concept)
      return constant(value);
    if (!value->var)
      fail(loc, "expected a variable specialization", "E.reflect.name");
    auto id = variable(value->var);
    entries.at(id).pattern = &def;
    arguments.try_emplace(id, std::move(instance));
    return id;
  }

  Parser binding(ctx, def.record || def.alias_type ? Tokens{} : def.body);
  if (!evaluation.module.empty())
    binding.ns = evaluation.module;
  binding.template_depth = 1;
  auto key = TemplateMatch::bind_resolved(binding, def, resolved, loc);
  if (!key) {
    event.reject(key.error(), "substitution-failed");
    return 0;
  }
  if (def.record) {
    auto t = binding.name_class(def, *key, loc);
    event.entity(t);
    return type(t);
  }
  // Keep the specialization of the written alias even if its target
  // discards all of the supplied arguments.
  event.application(*key);
  auto instance = template_instance(def, binding.scopes.back());
  auto target = binding.instantiate_class(def, *key, loc);
  auto id = alias(*key, target, def.loc, &def);
  arguments.try_emplace(id, std::move(instance));
  return id;
}

uint64_t ReflectionStore::substitute_syntax(const EvaluationContext &evaluation,
                                            const Reflection &r, Operands args,
                                            const Loc &loc) {
  Parser p(ctx, {});
  if (!evaluation.module.empty())
    p.ns = evaluation.module;
  p.template_depth = 1;
  auto token = [&](string text, Kind kind = Kind::Punct) {
    p.tokens.push_back({kind, std::move(text), loc});
  };
  token("::");
  token(r.name, Kind::Id);
  token("<");
  for (size_t i = 0; i < args.size(); ++i) {
    auto &arg = get(args[i], loc);
    if (i)
      token(",");
    auto id = "__cf_meta_arg" + to_string(i);
    if (arg.represents_type()) {
      p.scopes.back().names[id] = arg.type;
      token(id, Kind::Id);
    } else if (arg.kind == Entity::Template) {
      token("::");
      token(arg.name, Kind::Id);
    } else {
      if (arg.kind != Entity::Value && arg.kind != Entity::Object &&
          arg.kind != Entity::Variable && arg.kind != Entity::Binding &&
          arg.kind != Entity::Function && arg.kind != Entity::Enumerator)
        fail(loc, "expected a valid template argument", "E.reflect.exception");
      auto v = ctx.variable(id, ctx.types[K::Info], loc, Storage::Enumerator);
      v->folded = ctx.literal(loc, v->type, args[i]);
      v->constant = true;
      p.scopes.back().vars[id] = v;
      token("[:");
      token(id, Kind::Id);
      token(":]");
    }
  }
  token(">");
  if (r.pattern->is_concept) {
    p.pos = 2;
    auto &defs = ctx.generic.at(r.name);
    for (auto def : defs)
      if (def == r.pattern)
        return constant(p.template_variable(*def, loc));
    return 0;
  }
  auto value = p.reflect_expression(loc);
  return p.done() ? value->bits : 0;
}
} // namespace cf::front
