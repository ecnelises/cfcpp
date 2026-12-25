#include "front/modules.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
[[noreturn]] void ModuleDeclarations::unsupported(const Loc &loc,
                                                  string feature) {
  fail(loc, "semantic-only module cannot represent " + std::move(feature),
       "E.module.semantic");
}

ModuleDeclarations::Type
ModuleDeclarations::Type::capture(const Context &ctx, const ModuleScope &scope,
                                  Ty type, const Loc &loc) {
  ModuleDeclarations::Type result;
  while (type->ptr() || type->ref() || type->array()) {
    if (result.layers.size() >= ModuleDeclarations::max_layers)
      unsupported(loc, "a deeply nested type");
    // Array cv is wholly determined by the element type.
    if (type->array())
      result.layers.push_back({K::Array, false, false, type->count});
    else
      result.layers.push_back({type->k, type->is_const, type->is_volatile});
    type = type->elem;
  }
  if (type->object()) {
    if (type->record->primary_template)
      unsupported(loc, "a concrete class template specialization");
    result.record = true;
    result.base = ModuleVisibility::relative(type->plain->name);
    auto it = ctx.names.find(scope.prefix + "::" + result.base);
    if (it == ctx.names.end() || it->second != type->plain)
      unsupported(loc, "an unbound class type");
  } else {
    if (type->k > K::Null)
      unsupported(loc, "type '" + type->name + "'");
    result.base = type->plain->name;
  }
  result.constant = type->is_const;
  result.vol = type->is_volatile;
  std::ranges::reverse(result.layers);
  return result;
}

ModuleDeclarations ModuleDeclarations::capture(const Context &ctx,
                                               const ModuleUnit &unit,
                                               const ModuleScope &scope) {
  ModuleDeclarations result;
  result.location = unit.location;
  // Without a replay stream every declaration needed by an importer
  // must be accounted for. This includes hidden declarations that a
  // later implementation unit can find in the same module.
  if (unit.header || !unit.interface || unit.partition())
    unsupported(unit.location, "a partition or header unit");
  for (auto &d : unit.directives) {
    if (d.kind == ModuleDirective::Private)
      break;
    if (d.kind == ModuleDirective::Import) {
      if (!d.provider || !d.provider->declarations)
        unsupported(d.loc,
                    "import '" + d.name + "' without a semantic interface");
      result.imports.push_back({d.name, d.loc, d.exported});
    }
  }
  if (scope.using_declaration)
    unsupported(scope.using_declaration, "a using-declaration");
  // Includes in a global fragment may supply the implementation of a
  // generator. Its result must be self-contained in the named purview.
  for (auto &d : unit.directives)
    if (d.kind == ModuleDirective::Named) {
      auto limit = unit.import_limit();
      for (auto i = d.end; i < limit; ++i)
        if (unit.tokens[i].loc.file != unit.path)
          unsupported(unit.tokens[i].loc,
                      "a textual include in module purview");
      break;
    }
  if (ctx.reflections && !ctx.reflections->annotations.empty())
    unsupported(unit.location, "annotations");

  auto prefix = scope.prefix + "::";
  auto belongs = [&](const string &name) {
    return name == scope.prefix || name.starts_with(prefix);
  };
  auto &index = ctx.declarations;
  for (auto &[name, point] : index.spaces) {
    if (!name.starts_with(prefix))
      continue;
    if (ctx.namespace_alias.contains(name))
      unsupported(point.site, "namespace aliases");
    result.spaces.emplace(name.substr(prefix.size()),
                          Space{point.site,
                                ctx.modules->exported_names.contains(name),
                                point.imported});
  }
  for (auto &[name, nested] : ctx.inline_namespaces)
    if (belongs(name) && !nested.empty())
      unsupported(unit.location, "inline namespaces");
  for (auto &[name, uses] : ctx.namespace_uses)
    if (belongs(name) && !uses.empty())
      unsupported(unit.location, "using-directives");
  for (auto &[name, uses] : index.introductions)
    if (belongs(name))
      for (auto &[entity, point] : uses)
        if (!point.imported)
          unsupported(point.site, "using-declarations");
  for (auto &[name, point] : index.types) {
    if (!name.starts_with(prefix) || point.imported)
      continue;
    auto found = ctx.names.find(name);
    if (found == ctx.names.end() || !point.epoch)
      unsupported(point.site, "a type declaration");
    auto target = found->second;
    if (target->object() && target->name == name) {
      result.records.emplace(name.substr(prefix.size()),
                             Aggregate::capture(ctx, scope, *target->record));
      continue;
    }
    auto location = point.site;
    if (ctx.reflections) {
      auto &sites = ctx.reflections->locations;
      if (auto site = sites.find(name); site != sites.end())
        location = site->second;
    }
    result.aliases.emplace(
        name.substr(prefix.size()),
        Alias{location, Type::capture(ctx, scope, found->second, location),
              ctx.modules->exported_names.contains(name)});
  }
  result.capture_objects(ctx, scope);
  result.capture_templates(ctx, scope);
  for (auto &[name, entry] : scope.published)
    if (!entry.namespace_alias.empty())
      unsupported(unit.location, "namespace aliases");

  for (auto &f : ctx.functions) {
    if (!f.name.starts_with(prefix))
      continue;
    if (f.owner || f.weak || f.local || f.c_link || f.block_only ||
        f.inline_decl || f.constant || f.is_deleted || f.instantiated ||
        f.contracts || f.coroutine || f.return_pattern || f.literal_max ||
        f.constrained || !f.return_constraint.empty() ||
        f.name.contains("::operator ") || f.name.contains("::operator\"\"") ||
        f.symbol != ctx.mangle(f))
      unsupported(f.loc, "function '" + unqualified(f.name) + "'");
    Signature signature{f.name.substr(prefix.size()),
                        f.loc,
                        Type::capture(ctx, scope, f.result, f.loc),
                        {},
                        f.exported,
                        f.defined,
                        f.variadic,
                        f.no_throw,
                        f.explicit_noexcept,
                        f.no_return};
    for (auto param : f.params) {
      if (param->has_initializer() || param->indeterminate)
        unsupported(param->loc, "default arguments or attributed parameters");
      signature.parameters.push_back(
          {param->name, param->loc,
           Type::capture(ctx, scope, param->type, param->loc)});
    }
    result.functions.push_back(std::move(signature));
  }
  return result;
}

Ty ModuleDeclarations::Type::intern(Context &ctx, const ModuleScope &scope,
                                    const Loc &loc) const {
  auto &types = ctx.types;
  Ty target;
  if (record) {
    auto found = ctx.names.find(scope.prefix + "::" + base);
    if (found == ctx.names.end() || !found->second->object() ||
        ModuleVisibility::relative(found->second->name) != base)
      fail(loc, "unknown class type in module interface", "E.module.image");
    target = found->second;
  } else {
    auto found = types.builtins.find(base);
    if (found == types.builtins.end() || found->second->k > K::Null)
      fail(loc, "invalid fundamental type in module interface",
           "E.module.image");
    target = found->second;
  }
  auto type = types.qualify(target, constant, vol);
  for (auto &layer : layers) {
    if (type->ref() || (layer.kind != K::Ptr && (layer.constant || layer.vol)))
      fail(loc, "invalid reference layer in module interface",
           "E.module.image");
    if (layer.kind == K::Array) {
      try {
        type = types.array(type, layer.count, loc);
      } catch (const Error &e) {
        fail(loc, e.what(), "E.module.image");
      }
      continue;
    }
    auto next = types.indirect(type, layer.kind, loc);
    if (!next)
      fail(loc, "invalid indirect type in module interface", "E.module.image");
    type = types.qualify(*next, layer.constant, layer.vol);
  }
  return type;
}

void ModuleDeclarations::restore(Context &ctx, ModuleScope &scope) const {
  auto path = [&](const string &name) { return scope.prefix + "::" + name; };
  for (auto &[name, space] : spaces) {
    auto id = path(name);
    // Import edges have already introduced their namespaces. A local
    // namespace extension shares the first point with the import.
    auto &index = ctx.declarations;
    if (ctx.namespaces.contains(id) != space.imported)
      fail(space.location, "inconsistent module namespace", "E.module.image");
    if (space.imported) {
      const auto &point = index.spaces.at(id);
      if (!point.imported || point.site.file != space.location.file ||
          point.site.line != space.location.line ||
          point.site.column != space.location.column)
        fail(space.location, "inconsistent namespace origin", "E.module.image");
    } else {
      ctx.namespaces.insert(id);
      index.bind(index.spaces, id, space.location);
    }
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(id, space.location);
    if (space.exported) {
      ctx.modules->exported_names.insert(id);
      scope.binding(id).is_namespace = true;
    }
  }
  restore_records(ctx, scope);
  for (auto &[name, alias] : aliases) {
    auto id = path(name);
    auto type = alias.target.intern(ctx, scope, alias.location);
    if (ctx.namespaces.contains(id) || ctx.overloads.contains(id) ||
        !ctx.names.emplace(id, type).second)
      fail(alias.location, "conflicting module alias", "E.module.image");
    ctx.declarations.bind(ctx.declarations.types, id, alias.location);
    if (ctx.opt.dialect.year >= 26)
      reflections(ctx).locations.try_emplace(id, alias.location);
    if (alias.exported)
      scope.publish_type(ctx, id, type);
  }
  restore_objects(ctx, scope);
  restore_templates(ctx, scope);
  std::unordered_set<string> symbols;
  for (auto &signature : functions) {
    auto &loc = signature.location;
    Function f;
    f.name = path(signature.name);
    f.loc = loc;
    f.result = signature.result.intern(ctx, scope, loc);
    if (f.result->array())
      fail(loc, "array return in module interface", "E.module.image");
    f.defined = signature.defined;
    f.imported = true;
    f.variadic = signature.variadic;
    f.no_throw = signature.no_throw;
    f.explicit_noexcept = signature.explicit_noexcept;
    f.no_return = signature.no_return;
    for (auto &p : signature.parameters) {
      auto type = p.type.intern(ctx, scope, p.location);
      if (type->k == K::Void || type->array())
        fail(p.location, "invalid parameter in module interface",
             "E.module.image");
      f.params.push_back(
          ctx.variable(p.name, type, p.location, Storage::Parameter));
    }
    // The image never chooses an arbitrary linker symbol. Recompute
    // it using the same canonical types and owner as a source declaration.
    f.symbol = ctx.mangle(f);
    if (!symbols.insert(f.symbol).second || ctx.generic.contains(f.name) ||
        ctx.namespaces.contains(f.name) || ctx.names.contains(f.name) ||
        ctx.globals.contains(f.name))
      fail(loc, "conflicting module declarations", "E.module.image");
    auto entry = ctx.introduce_function(std::move(f));
    if (signature.exported)
      scope.publish_function(ctx, entry->name, *entry);
  }
}
} // namespace cf::front
