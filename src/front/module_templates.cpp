#include "front/match.hpp"
#include "front/modules.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Imported template bindings retain their original owner. Look up a
// reference relative to this provider, including its own import edges.
const Template *find_alias(const Context &ctx, const ModuleScope &scope,
                           const string &name) {
  auto it = ctx.generic.find(scope.prefix + "::" + name);
  if (it == ctx.generic.end() || it->second.size() != 1)
    return nullptr;
  auto def = it->second.front();
  return def->alias_type && ModuleVisibility::relative(def->name) == name
             ? def
             : nullptr;
}
[[noreturn]] void invalid(const Loc &loc, string feature) {
  fail(loc, "invalid " + std::move(feature) + " in module alias template",
       "E.module.image");
}
} // namespace

ModuleDeclarations::Pattern ModuleDeclarations::Pattern::capture(
    const Context &ctx, const ModuleScope &scope, const DependentType &type,
    unsigned depth) {
  if (depth >= 96 || type.layers.size() > max_layers)
    unsupported(type.loc, "a deeply nested alias template pattern");
  Pattern p{type.loc, type.cv, type.layers, type.parameter};
  if (type.fixed)
    p.fixed = Type::capture(ctx, scope, type.fixed, type.loc);
  else if (type.nested) {
    auto &use = *type.nested;
    p.application = ModuleVisibility::relative(use.pattern->name);
    if (find_alias(ctx, scope, p.application) != use.pattern)
      unsupported(type.loc, "an unbound template-id");
    for (auto &arg : use.arguments) {
      if (auto item = std::get_if<DependentType>(&arg))
        p.arguments.push_back(capture(ctx, scope, *item, depth + 1));
      else
        p.arguments.emplace_back().value = std::get<ValuePattern>(arg);
    }
  }
  return p;
}

void ModuleDeclarations::capture_templates(const Context &ctx,
                                           const ModuleScope &scope) {
  // Serialize declarations in formation order. Only previously bound
  // aliases can occur in a pattern, including in a default argument.
  auto prefix = scope.prefix + "::";
  vector<const Template *> ordered;
  for (auto &[id, items] : ctx.generic) {
    if (!id.starts_with(prefix))
      continue;
    for (auto def : items) {
      if (!def->name.starts_with(prefix))
        continue;
      if (def->name != id || !def->alias || !def->alias_type || def->owner ||
          def->unit_local || def->partial || def->params.empty() ||
          !def->constraint.empty() || !def->trailing.empty() ||
          items.size() != 1)
        unsupported(def->loc, "a template other than an unconstrained alias");
      ordered.push_back(def);
    }
  }
  std::ranges::sort(ordered, [](auto a, auto b) {
    return a->first_declaration < b->first_declaration;
  });
  for (auto def : ordered) {
    AliasTemplate entry{def->name.substr(prefix.size()), def->loc,
                        def->alias_location, def->exported,
                        Pattern::capture(ctx, scope, *def->alias_type)};
    for (auto &param : def->params) {
      if (param.pack || param.template_params ||
          (!param.type && !DependentValue::supported(param)) ||
          (param.has_default() && !param.default_type && !param.default_value))
        unsupported(def->loc, "an alias template parameter or default");
      AliasParameter item{param.name, param.type};
      item.default_value = param.default_value;
      if (param.default_type)
        item.fallback = Pattern::capture(ctx, scope, *param.default_type);
      entry.parameters.push_back(std::move(item));
    }
    templates.push_back(std::move(entry));
  }
}

DependentType
ModuleDeclarations::Pattern::intern(Context &ctx,
                                    const ModuleScope &scope) const {
  DependentType result;
  result.loc = location;
  result.cv = cv;
  result.layers = layers;
  result.parameter = parameter;
  if (fixed) {
    auto t = fixed->intern(ctx, scope, location);
    if (t->plain != t || t->ptr() || t->ref() || t->array())
      invalid(location, "fixed type");
    result.fixed = t;
  } else if (!application.empty()) {
    auto def = find_alias(ctx, scope, application);
    if (!def || !TemplateMatch::resolved_arguments(*def, arguments.size()))
      invalid(location, "template-id");
    DependentApplication call{def, location};
    for (auto &arg : arguments) {
      auto &param = def->params[call.arguments.size()];
      if (param.type == bool(arg.value))
        invalid(location, "template argument kind");
      if (arg.value)
        call.arguments.emplace_back(arg.value);
      else
        call.arguments.emplace_back(arg.intern(ctx, scope));
    }
    result.nested = std::make_shared<DependentApplication>(std::move(call));
  }
  return result;
}

void ModuleDeclarations::restore_templates(Context &ctx,
                                           ModuleScope &scope) const {
  for (auto &entry : templates) {
    auto id = scope.prefix + "::" + entry.name;
    if (ctx.namespaces.contains(id) || ctx.names.contains(id) ||
        ctx.generic.contains(id) || ctx.overloads.contains(id) ||
        ctx.globals.contains(id))
      invalid(entry.location, "declaration");
    auto &def = ctx.templates.emplace_back();
    def.loc = entry.location;
    def.name = id;
    def.scope = scope_of(id);
    def.first_declaration = ++ctx.declarations.epoch;
    def.alias = true;
    def.alias_location = entry.declaration;
    for (auto &item : entry.parameters) {
      auto &param = def.params.emplace_back();
      param.name = item.name;
      param.type = item.type;
      if (!item.type) {
        param.value_type = ctx.types[K::Int];
        param.default_value = item.default_value;
      }
      if (item.fallback)
        param.default_type =
            std::make_shared<DependentType>(item.fallback->intern(ctx, scope));
    }
    def.alias_type =
        std::make_shared<DependentType>(entry.target.intern(ctx, scope));
    ctx.generic[id].push_back(&def);
    if (entry.exported)
      scope.publish_template(ctx, id, def);
  }
}
} // namespace cf::front
