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

ModuleBinding &ModuleScope::binding(const string &name) {
  auto bare = prefix.empty() || !name.starts_with(prefix + "::")
                  ? name
                  : name.substr(prefix.size() + 2);
  for (auto scope = scope_of(bare); !scope.empty(); scope = scope_of(scope))
    published[scope].is_namespace = true;
  return published[bare];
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
  return ctx.modules && path.starts_with("__cf_module_") &&
         path.substr(0, path.find("::")) != module_prefix();
}

bool Parser::hidden_header_name(const string &path) const {
  if (!ctx.modules)
    return false;
  auto &modules = *ctx.modules;
  auto declaration = modules.origins.find(path);
  if (declaration == modules.origins.end() ||
      modules.headers.contains(peek().loc.file))
    return false;
  auto files = modules.visible.find(module_prefix());
  if (files == modules.visible.end())
    return true;
  return std::ranges::none_of(declaration->second, [&](auto &file) {
    return files->second.contains(file) ||
           ((path.starts_with("std::") || path.starts_with("operator new") ||
             path.starts_with("operator delete")) &&
            files->second.contains("std:" + file));
  });
}

void Parser::publish(const string &name, Ty type, Variable *value,
                     Function *function, Template *definition) {
  if (owner || fn || friend_class)
    return;
  if (ctx.modules && pos && !module_scope) {
    auto &file = tokens[pos - 1].loc.file;
    if (ctx.modules->headers.contains(file))
      ctx.modules->origins[name].insert(file);
  }
  if (!exporting || !module_scope)
    return;
  ctx.modules->exported_names.insert(name);
  auto &dest = module_scope->binding(name);
  if (type)
    dest.type = type;
  else if (value)
    dest.value = value;
  else if (function) {
    function->exported = true;
    extend(dest.functions, Overloads{function});
  } else if (definition) {
    definition->exported = true;
    extend(dest.templates, vector<Template *>{definition});
  } else
    dest.is_namespace = true;
}

// Add aliases to the importing scope, retaining the canonical entity and
// its linkage. Only an export-import forwards those aliases to clients.
void ModuleScope::expose(Context &ctx, const PublicNames &names, bool reexport,
                         Loc loc) {
  for (auto &[name, entry] : names) {
    auto id = prefix.empty() ? name : prefix + "::" + name;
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
    bind(ctx.globals, entry.value);
    if (!entry.functions.empty())
      extend(ctx.overloads[id], entry.functions);
    if (!entry.templates.empty())
      extend(ctx.generic[id], entry.templates);
    if (reexport) {
      auto &dest = published[name];
      if (entry.type)
        dest.type = entry.type;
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

PublicNames ModuleGraph::translate(Context &ctx, const ModuleUnit &root) {
  if (root.directives.empty()) {
    Parser(ctx, root.tokens).translation_unit();
    return {};
  }
  std::unordered_map<const ModuleUnit *, PublicNames> views;
  auto &access = ctx.modules.emplace();
  std::unordered_map<const ModuleUnit *, FileSet> forwarded;
  auto parse = [&](auto &&visit,
                   const ModuleUnit &unit) -> const PublicNames & {
    if (auto it = views.find(&unit); it != views.end())
      return it->second;
    ModuleScope scope;
    Parser parser(ctx, {});
    bool imported = &unit != &root;
    auto domain = unit.name.empty() || unit.header
                      ? string{}
                      : "__cf_module_" + hex_bytes(unit.primary());
    auto &exported_headers = forwarded[&unit];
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
      parser.eof.loc = input.back().loc;
      parser.tokens = std::move(input);
      parser.pos = 0;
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
      } else if (imported) {
        for (size_t i = vars; i < ctx.variables.size(); ++i) {
          auto &v = ctx.variables[i];
          if (v.storage == Storage::Global && !v.inline_storage &&
              !v.block_static && !v.is_static)
            v.imported = true;
        }
        for (size_t i = functions; i < ctx.functions.size(); ++i) {
          auto &f = ctx.functions[i];
          if (!f.weak && !f.local)
            f.imported = true;
        }
      }
    };
    size_t begin = 0;
    for (auto &d : unit.directives) {
      segment(begin, d.begin);
      begin = d.end;
      if (d.kind == ModuleDirective::Named) {
        scope.prefix = domain;
        scope.interface = unit.interface;
        parser.module_scope = &scope;
        parser.ns = scope.prefix;
        ctx.namespaces.insert(parser.ns);
      }
      if (d.kind == ModuleDirective::Private) {
        for (auto &f : ctx.functions)
          if (f.name.starts_with(domain + "::") && !f.owner && !f.defined &&
              (f.weak || (f.exported && f.result->placeholder())))
            fail(d.loc, "function must be defined before the private fragment",
                 "E.module.private.definition");
        if (imported) {
          begin = unit.tokens.size();
          break;
        }
        scope.private_fragment = true;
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
    return views.emplace(&unit, std::move(scope.published)).first->second;
  };
  parse(parse, root);
  return std::move(views.at(&root));
}
} // namespace cf::front
