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

// [meta.reflection.substitute] Feed each argument through the ordinary
// template machinery. A value argument is a splice, so an object stays an
// lvalue and a scalar stays a prvalue even for placeholder parameters.
uint64_t ReflectionStore::substitute(const Reflection &r, Operands args,
                                     Loc loc, SemanticEvent &event) {
  if (r.kind != Entity::Template)
    fail(loc, "expected a template", "E.reflect.exception");
  // Resolved types carry declaration identity, including local and
  // generated types with no usable source spelling. Share ordinary
  // specialization binding and defer completion until a query needs it.
  auto &def = *r.pattern;
  if ((def.record || def.alias_type) &&
      TemplateMatch::type_arguments(def, args.size())) {
    vector<Ty> types;
    types.reserve(args.size());
    for (auto id : args) {
      auto &arg = get(id, loc);
      if (!arg.represents_type())
        break;
      types.push_back(arg.type);
    }
    if (types.size() == args.size()) {
      if (event)
        event.row()["binding"] = "types";
      Parser binding(ctx, {});
      auto key = TemplateMatch::bind_types(binding, def, types, loc);
      if (!key) {
        event.reject(key.error(), "substitution-failed");
        return 0;
      }
      if (def.record) {
        auto t = binding.name_class(def, *key, loc);
        event.entity(t);
        return type(t);
      }
      // [meta.reflection.substitute] The result reflects the written
      // alias specialization. Its template arguments belong to the alias
      // even when its target is an unrelated specialization or a scalar.
      event.application(*key);
      auto instance = template_instance(def, binding.scopes.back());
      try {
        auto target = binding.instantiate_class(def, *key, loc);
        auto id = alias(*key, target, def.loc, &def);
        arguments.try_emplace(id, std::move(instance));
        return id;
      } catch (const Error &e) {
        if (!invalid_signature(e))
          throw;
        event.reject(e, "substitution-failed");
        return 0;
      }
    }
  }
  if (event)
    event.row()["binding"] = "syntax";
  Parser p(ctx, {});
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
  try {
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
} // namespace cf::front
