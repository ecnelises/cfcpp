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
                                 const Function *enclosing_fn,
                                 string_view owner_module_prefix) const {
  if (!root)
    return;
  if (owner_module_prefix.empty() &&
      (!module_scope || !module_scope->interface ||
       module_scope->private_fragment))
    return;
  string owner_prefix;
  if (!owner_module_prefix.empty())
    owner_prefix = string(owner_module_prefix) + "::";
  auto in_owner = [&](const string &name) {
    return owner_prefix.empty() || name.starts_with(owner_prefix);
  };
  auto check_type = [&](Ty t) {
    if (!t || !t->unit_local)
      return;
    while (t->ptr() || t->ref() || t->array())
      t = t->elem;
    auto base = t->plain;
    if (!base->unit_local)
      return;
    if (!in_owner(base->name))
      return;
    if (enclosing_fn && base->object() && base->record &&
        base->record->enclosing_function == enclosing_fn)
      return;
    diagnostic(
        loc,
        "declaration in module interface exposes translation-unit-local entity",
        "E.module.exposure");
  };
  std::unordered_set<const Function *> visited;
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
    // The call operator body is stored on the closure, separately from
    // the captured initializers. A returned closure still exposes names
    // referenced in its body even if there is no call at this site.
    if (e->kind == N::Init && e->text == "lambda" && e->type &&
        e->type->object())
      for (auto method : e->type->record->methods)
        if (method->body && visited.insert(method).second)
          self_fn(self_fn, method->body, false);
    if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
        !e->var->owner && !e->var->block_static &&
        (e->var->is_static || e->var->name.contains("__anonymous")) &&
        in_owner(e->var->name)) {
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
    if ((e->kind == N::Name || e->kind == N::Call) && e->fn &&
        e->fn->unit_local() && in_owner(e->fn->name))
      diagnostic(loc,
                 "declaration in module interface exposes "
                 "translation-unit-local entity",
                 "E.module.exposure");
    for (auto child : e->children)
      self_fn(self_fn, child, false);
  };
  walk(walk, root, initial_addr_of);
}

void Parser::check_template_body_exposure(Template &def) const {
  if (!module_scope || !module_scope->interface ||
      module_scope->private_fragment || def.unit_local ||
      def.scope.contains("__anonymous") ||
      (def.owner && def.owner->type->unit_local))
    return;
  def.interface_template = true;
  if (def.record || def.alias || def.variable || def.guide ||
      def.friend_class || def.forward || def.body.empty())
    return;
  if (ctx.modules && ctx.modules->headers.contains(def.loc.file))
    return;
  string prefix = module_scope->prefix + "::";
  if (!def.name.starts_with(prefix))
    return;
  const auto &body = def.body;
  size_t body_open = body.size();
  std::unordered_set<string> locals;
  for (auto &p : def.params)
    if (!p.name.empty())
      locals.insert(p.name);
  // Locate the function parameter list (...) and opening '{' of the body.
  size_t open_paren = body.size();
  for (size_t i = 0; i < body.size(); ++i) {
    if (body[i].is("(")) {
      open_paren = i;
      break;
    }
  }
  if (open_paren < body.size()) {
    int depth = 1;
    size_t close_paren = open_paren + 1;
    for (; close_paren < body.size() && depth; ++close_paren) {
      if (body[close_paren].is("("))
        ++depth;
      else if (body[close_paren].is(")"))
        --depth;
      else if (depth == 1 && body[close_paren].id() &&
               !keyword(body[close_paren].text) &&
               (close_paren + 1 < body.size()) &&
               (body[close_paren + 1].is(",") ||
                body[close_paren + 1].is(")") ||
                body[close_paren + 1].is("="))) {
        locals.insert(body[close_paren].text);
      }
    }
    for (size_t i = close_paren; i < body.size(); ++i) {
      if (body[i].is("{")) {
        body_open = i;
        break;
      }
    }
  }
  if (body_open >= body.size())
    return;
  auto match_brace = [&](size_t open) -> size_t {
    int d = 1;
    for (size_t i = open + 1; i < body.size() && d; ++i) {
      if (body[i].is("{"))
        ++d;
      else if (body[i].is("}") && --d == 0)
        return i;
    }
    return body.size();
  };
  size_t body_close = match_brace(body_open);
  auto check_key = [&](const string &key, const Loc &loc, bool addr_of) {
    if (!key.starts_with(prefix))
      return false;
    if (auto it = ctx.names.find(key); it != ctx.names.end()) {
      auto t = it->second->plain;
      if (t->unit_local && t->name.starts_with(prefix))
        diagnostic(loc,
                   "declaration in module interface exposes "
                   "translation-unit-local entity",
                   "E.module.exposure");
      return true;
    }
    if (auto it = ctx.globals.find(key); it != ctx.globals.end()) {
      auto v = it->second;
      if (v->storage == Storage::Global && !v->owner && !v->block_static &&
          (v->is_static || v->name.contains("__anonymous")) &&
          v->name.starts_with(prefix)) {
        bool const_usable = !addr_of && v->type->is_const &&
                            (v->type->integral() || v->type->k == K::Enum) &&
                            v->folded;
        if (!const_usable)
          diagnostic(loc,
                     "declaration in module interface exposes "
                     "translation-unit-local entity",
                     "E.module.exposure");
      }
      return true;
    }
    if (auto it = ctx.overloads.find(key); it != ctx.overloads.end()) {
      bool any_local = false, any_nonlocal = false;
      for (auto f : it->second) {
        if (!f->name.starts_with(prefix))
          continue;
        if (f->unit_local())
          any_local = true;
        else
          any_nonlocal = true;
      }
      if (any_local && !any_nonlocal)
        diagnostic(loc,
                   "declaration in module interface exposes "
                   "translation-unit-local entity",
                   "E.module.exposure");
      return true;
    }
    return false;
  };
  auto check_scope = [&](const string &scope, const string &name,
                         const Loc &loc, bool addr_of) {
    if (check_key(scope + "::" + name, loc, addr_of))
      return true;
    // Also inspect unnamed namespaces attached to this scope.
    if (auto uses = ctx.namespace_uses.find(scope);
        uses != ctx.namespace_uses.end()) {
      for (auto &use : uses->second) {
        if (use.contains("__anonymous") &&
            check_key(use + "::" + name, loc, addr_of))
          return true;
      }
    }
    return false;
  };
  for (size_t i = body_open + 1; i < body_close; ++i) {
    auto &tok = body[i];
    if (i > body_open + 1 &&
        (body[i - 1].is(".") || body[i - 1].is("->") || body[i - 1].is("::")))
      continue;
    if (!tok.id() || keyword(tok.text))
      continue;
    // Skip simple local variable names declared immediately after a type/param.
    if (i > body_open + 1 &&
        (body[i - 1].id() || body[i - 1].is("*") || body[i - 1].is("&") ||
         body[i - 1].is(">")) &&
        i + 1 < body_close &&
        (body[i + 1].is("=") || body[i + 1].is("{") || body[i + 1].is(";") ||
         body[i + 1].is(","))) {
      locals.insert(tok.text);
      continue;
    }
    if (locals.contains(tok.text))
      continue;
    bool addr_of = i > body_open + 1 && body[i - 1].is("&");
    if (i + 1 < body_close && body[i + 1].is("::")) {
      string q = tok.text;
      size_t k = i;
      while (k + 2 < body_close && body[k + 1].is("::") && body[k + 2].id()) {
        q += "::" + body[k + 2].text;
        k += 2;
      }
      string cur = def.scope;
      while (cur.starts_with(module_scope->prefix)) {
        if (check_scope(cur, q, tok.loc, addr_of))
          break;
        if (cur == module_scope->prefix)
          break;
        auto next = scope_of(cur);
        if (next.size() < module_scope->prefix.size())
          break;
        cur = std::move(next);
      }
      i = k;
      continue;
    }
    string cur = def.scope;
    while (cur.starts_with(module_scope->prefix)) {
      if (check_scope(cur, tok.text, tok.loc, addr_of))
        break;
      if (cur == module_scope->prefix)
        break;
      auto next = scope_of(cur);
      if (next.size() < module_scope->prefix.size())
        break;
      cur = std::move(next);
    }
  }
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
    if (entry.is_namespace) {
      ctx.namespaces.insert(id);
      if (entry.is_inline) {
        auto parent = scope_of(id);
        auto &children = ctx.inline_namespaces[parent];
        if (std::ranges::find(children, id) == children.end())
          children.push_back(id);
      }
    }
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
      dest.is_inline |= entry.is_inline;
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
                                unit.declarations || (semantic && !imported),
                                ctx.strings);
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
