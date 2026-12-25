#include "front/modules.hpp"
#include "front/parser.hpp"
#include <algorithm>

namespace cf::front {
namespace {
template <class T> void extend(vector<T *> &dest, const vector<T *> &source) {
  for (auto item : source)
    if (std::ranges::find(dest, item) == dest.end())
      dest.push_back(item);
}
} // namespace

string_view ModuleVisibility::relative(string_view path) {
  if (!path.starts_with("__cf_module_"))
    return path;
  auto end = path.find("::");
  return end == string_view::npos ? string_view{} : path.substr(end + 2);
}

ModuleBinding &ModuleScope::binding(const string &name) {
  auto bare = prefix.empty() || !name.starts_with(prefix + "::")
                  ? name
                  : name.substr(prefix.size() + 2);
  for (auto scope = scope_of(bare); !scope.empty(); scope = scope_of(scope))
    published[scope].is_namespace = true;
  return published[bare];
}

void ModuleScope::publish_function(Context &ctx, const string &name,
                                   Function &function) {
  // A using-declaration can publish a binding in another namespace.
  ctx.modules->exported_names.insert(name);
  function.exported = true;
  extend(binding(name).functions, Overloads{&function});
}

void ModuleScope::publish_template(Context &ctx, const string &name,
                                   Template &pattern) {
  ctx.modules->exported_names.insert(name);
  pattern.exported = true;
  extend(binding(name).templates, vector<Template *>{&pattern});
}

void ModuleScope::publish_type(Context &ctx, const string &name, Ty type) {
  ctx.modules->exported_names.insert(name);
  auto &dest = binding(name);
  dest.type = type;
  dest.type_domain = prefix;
}

void ModuleScope::publish_object(Context &ctx, const string &name,
                                 Variable &object) {
  ctx.modules->exported_names.insert(name);
  binding(name).value = &object;
}

string Parser::module_prefix() const {
  if (!ctx.modules)
    return {};
  auto &where = owner ? owner->name : ns;
  if (!where.starts_with("__cf_module_"))
    return {};
  return where.substr(0, where.find("::"));
}

// [basic.lookup.argdep] A function attached to the module of an associated
// class can be found even through an indirect import when it is exported.
// The separate hidden-friend rule does not require that export.
bool Parser::foreign_module(const string &path) const {
  return ctx.modules && semantic_context().foreign_module(path);
}
bool SemanticContext::foreign_module(const string &path) const {
  return modules && path.starts_with("__cf_module_") &&
         path.substr(0, path.find("::")) != module;
}

bool Parser::hidden_header_name(const string &path) const {
  return ctx.modules && semantic_context().hidden_header_name(path);
}
bool SemanticContext::hidden_header_name(const string &path) const {
  if (!modules)
    return false;
  auto declaration = modules->origins.find(path);
  if (declaration == modules->origins.end() || modules->headers.contains(file))
    return false;
  auto files = modules->visible.find(module);
  if (files == modules->visible.end())
    return true;
  return std::ranges::none_of(declaration->second, [&](auto &file) {
    return files->second.contains(file) ||
           ((path.starts_with("std::") || path.starts_with("operator new") ||
             path.starts_with("operator delete")) &&
            files->second.contains("std:" + file));
  });
}

void Parser::check_exposure(const Loc &loc, Ty type, bool is_alias,
                            const Record *target_record) const {
  if (!module_scope || !module_scope->interface ||
      module_scope->private_fragment || !type || !type->unit_local)
    return;
  if (ns.contains("__anonymous") || fn || friend_class)
    return;
  const Record *enclosing = target_record ? target_record : owner;
  if (enclosing && enclosing->type->unit_local)
    return;
  if (is_alias && !exporting)
    return;
  diagnostic(
      loc,
      "declaration in module interface exposes translation-unit-local entity",
      "E.module.exposure");
}

void Parser::check_body_exposure(const Loc &loc, Expr root,
                                 bool initial_addr_of,
                                 const Function *enclosing_fn) const {
  if (!root || !module_scope || !module_scope->interface ||
      module_scope->private_fragment)
    return;
  auto check_type = [&](Ty t) {
    if (!t || !t->unit_local)
      return;
    while (t->ptr() || t->ref() || t->array())
      t = t->elem;
    auto base = t->plain;
    if (!base->unit_local)
      return;
    if (enclosing_fn && base->object() && base->record &&
        base->record->enclosing_function == enclosing_fn)
      return;
    diagnostic(
        loc,
        "declaration in module interface exposes translation-unit-local entity",
        "E.module.exposure");
  };
  auto walk = [&](auto &&self_fn, Expr e, bool addr_of) -> void {
    if (!e)
      return;
    if (e->kind == N::Address) {
      for (auto child : e->children)
        self_fn(self_fn, child, true);
      return;
    }
    if (e->kind == N::Decl && e->var) {
      check_type(e->var->type);
      bool ref_init = e->var->type && e->var->type->ref();
      for (auto child : e->children)
        self_fn(self_fn, child, ref_init);
      return;
    }
    check_type(e->type);
    if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
        !e->var->owner && !e->var->block_static &&
        (e->var->is_static || e->var->name.contains("__anonymous"))) {
      bool const_usable =
          !addr_of && e->var->type->is_const &&
          (e->var->type->integral() || e->var->type->k == K::Enum) &&
          e->var->folded;
      if (!const_usable)
        diagnostic(loc,
                   "declaration in module interface exposes "
                   "translation-unit-local entity",
                   "E.module.exposure");
    }
    if ((e->kind == N::Name || e->kind == N::Call) && e->fn && e->fn->local)
      diagnostic(loc,
                 "declaration in module interface exposes "
                 "translation-unit-local entity",
                 "E.module.exposure");
    for (auto child : e->children)
      self_fn(self_fn, child, false);
  };
  walk(walk, root, initial_addr_of);
}

void Parser::publish(const string &name, Ty type, Variable *value,
                     Function *function, Template *definition) {
  if (owner || fn || friend_class)
    return;
  // An out-of-class definition of a nested type retains its member
  // declaration order. It adds no namespace lookup barrier.
  if ((type || value) && !name.contains('<') &&
      !ctx.type_access.contains(name)) {
    auto &index = ctx.declarations;
    auto &loc = pos ? tokens[pos - 1].loc : peek().loc;
    index.bind(type ? index.types : index.objects, name, loc);
  }
  if (ctx.modules && pos && !module_scope) {
    auto &file = tokens[pos - 1].loc.file;
    if (ctx.modules->headers.contains(file))
      ctx.modules->origins[name].insert(file);
  }
  if (!module_scope)
    return;
  if (value) {
    // An extern redeclaration can retain the old binding. Conversely
    // a definition after an exported extern can complete its type.
    if (exporting || (!module_scope->private_fragment &&
                      ctx.modules->exported_names.contains(name))) {
      auto found = ctx.globals.find(name);
      if (found != ctx.globals.end() && value->name == name)
        value = found->second;
      module_scope->publish_object(ctx, name, *value);
    }
    return;
  }
  if (!exporting)
    return;
  if (function)
    return module_scope->publish_function(ctx, name, *function);
  if (type)
    return module_scope->publish_type(ctx, name, type);
  if (definition)
    return module_scope->publish_template(ctx, name, *definition);
  ctx.modules->exported_names.insert(name);
  module_scope->binding(name).is_namespace = true;
}

// Add aliases to the importing scope, retaining the canonical entity and
// its linkage. Only an export-import forwards those aliases to clients.
void ModuleScope::expose(Context &ctx, const PublicNames &names, bool reexport,
                         Loc loc) {
  auto &index = ctx.declarations;
  // All names arrive at one import point, regardless of hash table order.
  auto point = ++index.epoch;
  for (auto &[name, entry] : names) {
    auto id = prefix.empty() ? name : prefix + "::" + name;
    if (entry.is_namespace || !entry.namespace_alias.empty())
      index.bind(index.spaces, id, loc, point);
    if (entry.type)
      index.bind(index.types, id, loc, point);
    if (entry.value)
      index.bind(index.objects, id, loc, point);
    for (auto f : entry.functions)
      index.introduce(id, f->first_declaration, loc, point);
    for (auto def : entry.templates)
      index.introduce(id, def->first_declaration, loc, point);
    if (entry.is_namespace)
      ctx.namespaces.insert(id);
    if (!entry.namespace_alias.empty())
      ctx.namespace_alias[id] = entry.namespace_alias;
    auto bind = [&](auto &table, auto entity) {
      if (!entity)
        return;
      auto [it, added] = table.emplace(id, entity);
      if (!added && it->second != entity)
        fail(loc, "conflicting imported declarations for '" + name + "'",
             "E.module.conflict");
    };
    bind(ctx.names, entry.type);
    if (entry.type && !entry.type_domain.empty())
      ctx.modules->type_declarations.try_emplace(id, entry.type_domain +
                                                         "::" + name);
    bind(ctx.globals, entry.value);
    if (!entry.functions.empty())
      extend(ctx.overloads[id], entry.functions);
    if (!entry.templates.empty())
      extend(ctx.generic[id], entry.templates);
    if (reexport) {
      auto &dest = published[name];
      if (entry.type) {
        dest.type = entry.type;
        dest.type_domain = entry.type_domain;
      }
      if (entry.value)
        dest.value = entry.value;
      dest.is_namespace |= entry.is_namespace;
      if (!entry.namespace_alias.empty())
        dest.namespace_alias = entry.namespace_alias;
      extend(dest.functions, entry.functions);
      extend(dest.templates, entry.templates);
    }
  }
}

void ModuleGraph::translate(Context &ctx, const ModuleUnit &root, bool capture,
                            bool semantic) {
  observed_exports.clear();
  boundary.reset();
  if (root.directives.empty()) {
    Parser parser(ctx, root.tokens);
    if (opt.track_definitions())
      parser.definitions = &definitions;
    parser.translation_unit();
    if (parser.definitions)
      definitions.finish_unit(ctx);
    return;
  }
  std::unordered_map<const ModuleUnit *, PublicNames> views;
  auto &access = ctx.modules.emplace();
  unsigned import_id = 0;
  std::unordered_map<const ModuleUnit *, FileSet> forwarded;
  auto parse = [&](auto &&visit,
                   const ModuleUnit &unit) -> const PublicNames & {
    if (auto it = views.find(&unit); it != views.end())
      return it->second;
    ModuleScope scope;
    Parser parser(ctx, {});
    bool imported = &unit != &root;
    // Replaying an import is not another definition of the provider.
    if (!imported && opt.track_definitions())
      parser.definitions = &definitions;
    auto domain = unit.name.empty() || unit.header
                      ? string{}
                      : "__cf_module_" + hex_bytes(unit.primary());
    if (!domain.empty())
      domains.try_emplace(domain, unit.primary());
    auto &exported_headers = forwarded[&unit];
    auto snapshot = [&] {
      if (!unit.provides() || unit.header)
        return;
      auto stored = expected_exports.find(&unit);
      if (!capture && stored == expected_exports.end())
        return;
      auto index = export_index(scope.published,
                                unit.declarations || (semantic && !imported));
      if (stored != expected_exports.end() &&
          stored->second.dump() != index.dump())
        fail(unit.location,
             "exported declarations disagree with module interface",
             "E.module.image");
      if (semantic && !imported)
        boundary = ModuleDeclarations::capture(ctx, unit, scope);
      if (capture)
        observed_exports.emplace(&unit, std::move(index));
    };
    // Import records are processed at their point of appearance. The
    // parser retains namespace-level using directives between segments.
    auto segment = [&](size_t begin, size_t end) {
      if (begin == end)
        return;
      std::unordered_set<string> included;
      Tokens input;
      input.reserve(end - begin);
      for (size_t i = begin; i < end; ++i) {
        auto &token = unit.tokens[i];
        if (token.loc.file != unit.path || unit.header) {
          included.insert(token.loc.file);
          if (access.headers.contains(token.loc.file))
            continue;
        }
        input.push_back(token);
      }
      if (unit.header) {
        for (auto &file : included)
          exported_headers.insert(unit.name == "std" ? "std:" + file : file);
      } else {
        auto &allowed = access.visible[domain];
        allowed.insert(included.begin(), included.end());
      }
      access.headers.merge(included);
      if (input.empty())
        return;
      auto vars = ctx.variables.size(), functions = ctx.functions.size();
      auto templates = ctx.templates.size();
      parser.eof.loc = input.back().loc;
      parser.tokens = std::move(input);
      parser.pos = 0;
      // Parsing is sequential across import boundaries. Set the active
      // domain again after each dependency and in the global fragment.
      access.current = scope.prefix;
      parser.translation_unit();
      if (unit.header) {
        // [module.import] Header units implicitly export declarations,
        // but a strong external definition would require a separate object.
        for (size_t i = vars; i < ctx.variables.size(); ++i) {
          auto &v = ctx.variables[i];
          if (v.storage == Storage::Global && !v.inline_storage &&
              !v.block_static && !v.is_static && !v.external)
            fail(v.loc, "external variable definition in a header unit",
                 "E.module.header.definition");
        }
        for (size_t i = functions; i < ctx.functions.size(); ++i) {
          auto &f = ctx.functions[i];
          if (f.defined && !f.weak && !f.local)
            fail(f.loc, "external function definition in a header unit",
                 "E.module.header.definition");
        }
      } else if (imported)
        scope.finish_import(ctx, vars, functions, templates);
    };
    size_t begin = 0;
    for (auto &d : unit.directives) {
      segment(begin, d.begin);
      begin = d.end;
      if (d.kind == ModuleDirective::Named) {
        scope.prefix = domain;
        if (imported)
          scope.local_suffix = "$U" + to_string(++import_id);
        scope.interface = unit.interface;
        parser.module_scope = &scope;
        parser.ns = scope.prefix;
        ctx.namespaces.insert(parser.ns);
      }
      if (d.kind == ModuleDirective::Private) {
        // Later definitions in the private fragment must not update the
        // recorded layout or declarations observed by an importer.
        snapshot();
        scope.private_fragment = true;
        for (auto &f : ctx.functions)
          if (f.name.starts_with(domain + "::") && !f.owner && !f.defined &&
              (f.weak || (f.exported && f.result->placeholder())))
            fail(d.loc, "function must be defined before the private fragment",
                 "E.module.private.definition");
        if (imported) {
          begin = unit.tokens.size();
          break;
        }
      }
      if (d.provider) {
        try {
          const auto &names = visit(visit, *d.provider);
          auto &files = forwarded.at(d.provider);
          if (!unit.header)
            access.visible[domain].insert(files.begin(), files.end());
          if (d.exported || unit.header)
            exported_headers.insert(files.begin(), files.end());
          scope.expose(ctx, names,
                       d.exported && d.kind == ModuleDirective::Import, d.loc);
        } catch (Error &e) {
          e.notes.emplace_back(d.loc, "while importing '" + d.name + "'");
          throw;
        }
      }
    }
    segment(begin, unit.tokens.size());
    access.current = scope.prefix;
    if (unit.declarations)
      unit.declarations->restore(ctx, scope);
    if (!scope.private_fragment)
      snapshot();
    return views.emplace(&unit, std::move(scope.published)).first->second;
  };
  parse(parse, root);
  if (opt.track_definitions())
    definitions.finish_unit(ctx);
}
} // namespace cf::front
