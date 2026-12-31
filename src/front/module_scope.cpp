#include "front/allocation.hpp"
#include "front/diagnostic.hpp"
#include "front/immediate.hpp"
#include "front/lexical.hpp"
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

// The same unguarded header can define several entities when included
// under different macros. Reuse only a complete matching expansion from
// a previous unit. An include in a braced or parenthesized construct
// is part of that construct, not a free-standing declaration sequence.
struct HeaderReplay {
  using Body = vector<const Token *>;
  struct Known {
    Body body;
    unsigned variant;
  };
  Map<vector<Known>> seen;
  unsigned serial = 0;

  static string origin(const string &file, unsigned variant) {
    return variant ? file + '\0' + to_string(variant) : file;
  }

  static bool same(const Body &a, const Body &b) {
    return std::ranges::equal(a, b, [](const Token *l, const Token *r) {
      return l->kind == r->kind && l->text == r->text && l->space == r->space &&
             l->packing == r->packing && l->loc.file == r->loc.file;
    });
  }

  Tokens collect(const ModuleUnit &unit, size_t begin, size_t end,
                 FileSet &headers, vector<string> &included) {
    struct Expansion {
      Body body;
      unsigned variant = 0;
      bool skip = false;
      FileSet members;
    };
    Map<std::map<unsigned, Expansion>> files;
    auto header = [&](const Token &t) {
      return unit.header || t.loc.file != unit.path;
    };
    // Match nested fragments with the header that opened their enclosing
    // scope. The same text can declare members of unrelated classes, or
    // use a different alias in each. Skipping those tokens independently
    // can even leave member declarations at namespace scope.
    vector<Expansion *> owners(end - begin);
    Expansion *enclosing = nullptr;
    unsigned depth = 0;
    for (size_t i = begin; i < end; ++i) {
      auto &t = unit.tokens[i];
      bool from_header = header(t);
      if (from_header)
        headers.insert(t.loc.file);
      auto expansion = depth         ? enclosing
                       : from_header ? &files[t.loc.file][t.inclusion]
                                     : nullptr;
      if (t.is("{") || t.is("(") || t.is("[")) {
        if (!depth++)
          enclosing = expansion;
      } else if (depth && (t.is("}") || t.is(")") || t.is("]")))
        --depth;
      if (expansion) {
        owners[i - begin] = expansion;
        expansion->body.push_back(&t);
      }
    }
    for (auto &[path, entries] : files) {
      auto &known = seen[path];
      // Consume previous matches at most once per inclusion. Two
      // definitions in this unit still reach redeclaration checking.
      vector<unsigned char> used(known.size());
      for (auto &[id, expansion] : entries) {
        for (unsigned n = 0; n < used.size(); ++n)
          if (!used[n] && same(known[n].body, expansion.body)) {
            used[n] = true;
            expansion.variant = known[n].variant;
            expansion.skip = true;
            break;
          }
        if (!expansion.skip) {
          expansion.variant = ++serial;
          known.push_back({std::move(expansion.body), expansion.variant});
        }
      }
    }
    Tokens input;
    input.reserve(end - begin);
    for (size_t i = begin; i < end; ++i) {
      auto &t = unit.tokens[i];
      unsigned variant = 0;
      if (auto expansion = owners[i - begin]) {
        if (expansion->members.insert(t.loc.file).second)
          included.push_back(origin(t.loc.file, expansion->variant));
        if (expansion->skip)
          continue;
        variant = expansion->variant;
      } else if (header(t) && (!i || unit.tokens[i - 1].loc.file != t.loc.file))
        included.push_back(t.loc.file);
      input.push_back(t);
      input.back().inclusion = variant;
    }
    return input;
  }

  // Form the provider's view from its own inclusions, even if some of
  // them were coalesced with headers already parsed in the importer.
  // A definition supersedes the first forward declaration in either order.
  static void layouts(const ModuleVisibility &access, PublicNames &published,
                      const vector<string> &included) {
    if (included.empty() || published.empty())
      return;
    std::unordered_map<const Record *, const Loc *> seen;
    for (auto &file : included) {
      auto it = access.header_classes.find(file);
      if (it == access.header_classes.end())
        continue;
      for (auto &tag : it->second) {
        if (tag.forward)
          seen.try_emplace(tag.record, &tag.forward);
        else
          seen[tag.record] = nullptr;
      }
    }
    for (auto &[name, binding] : published) {
      auto type = binding.type;
      if (!type || !type->object() || type->record->primary_template)
        continue;
      auto it = seen.find(type->record);
      if (it != seen.end() && (!binding.header_class || *binding.header_class))
        binding.header_class = it->second ? *it->second : Loc{};
    }
  }
};
} // namespace

string_view ModuleVisibility::relative(string_view path) {
  if (!path.starts_with("__cf_module_"))
    return path;
  auto end = path.find("::");
  return end == string_view::npos ? string_view{} : path.substr(end + 2);
}

vector<Template *> ModuleVisibility::local_templates(const Context &ctx,
                                                     const string &name) {
  vector<Template *> result;
  auto it = ctx.generic.find(name);
  if (it != ctx.generic.end())
    for (auto *def : it->second)
      if (def->name == name && !def->owner && !def->friend_class &&
          def->kind() == TemplateKind::Function)
        result.push_back(def);
  std::ranges::sort(result, {}, &Template::first_declaration);
  return result;
}

Overloads ModuleVisibility::local_functions(const Context &ctx,
                                            const string &name) {
  Overloads result;
  auto it = ctx.overloads.find(name);
  if (it != ctx.overloads.end())
    for (auto *f : it->second)
      if (f->name == name && !f->owner && !f->function_template &&
          !f->instantiated)
        result.push_back(f);
  std::ranges::sort(result, {}, &Function::first_declaration);
  return result;
}

const string *ModuleVisibility::module_for(const string &path,
                                           bool global) const {
  if (global || !path.starts_with("__cf_module_"))
    return nullptr;
  auto it = domains.find(path.substr(0, path.find("::")));
  return it == domains.end() ? nullptr : &it->second;
}

// A declaration in a visible header may precede this declaration even
// though its global module binding has no named-module lookup prefix.
// Do not introduce the header's unrelated overloads into qualified lookup.
string Parser::prior_header_name(const string &name) const {
  if (!module_scope || linkage_spec || fn || owner || friend_class ||
      !name.starts_with("__cf_module_"))
    return {};
  string path(ModuleVisibility::relative(name));
  if (!ctx.modules->origins.contains(path) || hidden_header_name(path))
    return {};
  return path;
}

void Parser::check_header_tag(const string &name, const Loc &loc) const {
  auto path = prior_header_name(name);
  if (path.empty())
    return;
  if (ctx.namespaces.contains(path) || ctx.namespace_alias.contains(path))
    diagnostic(loc, "tag conflicts with namespace '" + path + "'",
               "E.namespace.conflict");
  auto prior = ctx.names.find(path);
  if (prior != ctx.names.end())
    same_module_entity(name, prior->second->name, true, loc);
}

// [basic.link] Compare declarations in their target namespace, after
// matching overload signatures. An imported binding can retain a different
// lookup prefix even when both declarations belong to the global module.
bool Parser::same_module_entity(const string &name, const string &prior,
                                bool prior_global, const Loc &loc) const {
  if (!ctx.modules || fn || owner || friend_class ||
      (!module_scope && name.starts_with("__cf_module_")))
    return name == prior;
  auto path = ModuleVisibility::relative(name);
  if (path != ModuleVisibility::relative(prior))
    return false;
  auto &m = *ctx.modules;
  if (m.module_for(name, linkage_spec) != m.module_for(prior, prior_global))
    diagnostic(loc,
               "declarations of '" + string(path) +
                   "' are attached to different modules",
               "E.module.redeclaration");
  return true;
}

void ModuleScope::remember_partition(Context &ctx) {
  partition_epoch = ctx.declarations.epoch;
  auto domain = prefix + "::";
  for (auto &[name, type] : ctx.names)
    if (name.starts_with(domain) && type && type->object() &&
        type->name == name && !type->record->complete)
      partition_forwards.insert(name);
  for (auto &[name, value] : ctx.globals)
    if (name.starts_with(domain) && value && value->external &&
        value->name == name && !value->owner)
      partition_externs.insert(name);
  for (auto &f : ctx.functions) {
    if (!f.name.starts_with(domain) || f.instantiated || f.local)
      continue;
    size_t defaults = 0;
    for (auto p : f.params)
      defaults += p->has_initializer();
    partition_functions.insert_or_assign(
        &f, PriorFunction{f.loc, defaults, f.defined, f.exported});
  }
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
  if (name == function.name)
    function.exported = true;
  extend(binding(name).functions, Overloads{&function});
}

void ModuleScope::publish_template(Context &ctx, const string &name,
                                   Template &pattern) {
  ctx.modules->exported_names.insert(name);
  if (name == pattern.name)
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
// A named module's prefix separates declarations by attachment. It
// does not make a namespace distinct from its global-module extensions.
// Each lookup must still check the origin of the individual binding.
std::optional<string> Parser::header_namespace(const string &scope) const {
  if (!ctx.modules || !scope.starts_with("__cf_module_") ||
      foreign_module(scope))
    return {};
  string path(ModuleVisibility::relative(scope));
  if (!path.empty() && !ctx.namespaces.contains(path))
    return {};
  return path;
}

// [basic.lookup.argdep] A function attached to the module of an associated
// class can be found even through an indirect import when it is exported.
// The separate hidden-friend rule does not require that export.
bool Parser::foreign_module(const string &path) const {
  return ctx.modules && semantic_context().foreign_module(path);
}
bool SemanticContext::foreign_module(const string &path) const {
  if (!modules || !path.starts_with("__cf_module_"))
    return false;
  auto prefix = path.substr(0, path.find("::"));
  return prefix != module && !(dependent_adl && prefix == modules->current);
}

void ModuleVisibility::Origins::add(const string &file, unsigned entity) {
  files.insert(file);
  if (entity)
    bindings[entity].insert(file);
}

void ModuleVisibility::record_origin(const string &name, const Token &token,
                                     unsigned entity) {
  auto &file = token.loc.file;
  // A later import can add a previously unseen header overload to this
  // path. Keep the earlier declarations of the consuming file visible.
  if (headers.contains(file) || origins.contains(name) ||
      (current.empty() && visible.contains(current) &&
       visible.at(current).contains(file)))
    origins[name].add(HeaderReplay::origin(file, token.inclusion), entity);
}

void ModuleVisibility::record_class(const Record &record, const Token &key,
                                    bool defining) {
  if (headers.contains(key.loc.file))
    header_classes[HeaderReplay::origin(key.loc.file, key.inclusion)].push_back(
        {&record, defining ? Loc{} : key.loc});
}

bool SemanticContext::hidden_directive(const string &scope,
                                       const string &target) const {
  if (!modules)
    return false;
  auto table = declarations.directives.find(scope);
  if (table != declarations.directives.end()) {
    auto point = table->second.find(target);
    if (point != table->second.end())
      return hidden_header_name(scope, point->second.epoch);
  }
  // An unnamed namespace contributes an implicit using-directive.
  return hidden_header_name(target);
}

bool Parser::hidden_header_name(const string &path) const {
  return ctx.modules && semantic_context().hidden_header_name(path);
}
bool SemanticContext::hidden_header_name(const string &path,
                                         unsigned entity) const {
  // [basic.stc.dynamic] The implicit global allocation and deallocation
  // declarations precede every header. They retain epoch zero even when
  // a header supplies a definition. Placement overloads have their own
  // declaration epochs and still require a visible declaration.
  if (!modules || (!entity && is_storage_operator(path)))
    return false;
  auto declaration = modules->origins.find(path);
  if (declaration == modules->origins.end() || modules->headers.contains(file))
    return false;
  auto &origins = declaration->second;
  const FileSet *from = &origins.files;
  if (entity) {
    auto binding = origins.bindings.find(entity);
    if (binding == origins.bindings.end())
      return false;
    from = &binding->second;
  }
  auto visible_from = [&](const string &domain) {
    auto files = modules->visible.find(domain);
    if (files == modules->visible.end())
      return false;
    return std::ranges::any_of(*from, [&](auto &file) {
      return files->second.contains(file) ||
             ((path.starts_with("std::") || path.starts_with("operator new") ||
               path.starts_with("operator delete")) &&
              files->second.contains("std:" + file));
    });
  };
  return !visible_from(module) &&
         !(dependent_adl && module != modules->current &&
           visible_from(modules->current));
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
          !addr_of && e->var->type->is_const && !e->var->type->is_volatile &&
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

void Parser::check_template_exposure(Template &def) const {
  if (!module_scope || !module_scope->interface ||
      module_scope->private_fragment || def.unit_local ||
      def.scope.contains("__anonymous") ||
      (def.owner && def.owner->type->unit_local))
    return;
  def.interface_template = true;
  if (def.friend_class ||
      (ctx.modules && ctx.modules->headers.contains(def.loc.file)))
    return;
  string prefix = module_scope->prefix + "::";
  if (!def.name.starts_with(prefix))
    return;
  auto exposed = [this](const Loc &loc) {
    diagnostic(
        loc,
        "declaration in module interface exposes translation-unit-local entity",
        "E.module.exposure");
  };
  // Visit explicit type arguments at their declaration sites. Omitted
  // arguments belong to the named template, whose defaults are checked
  // in its own scope. Never instantiate a dependent specialization here.
  auto check_type = [&](auto &&visit, const DependentType &type) -> void {
    if (type.fixed)
      check_exposure(type.loc, type.fixed);
    auto arguments = [&](const auto &args) {
      for (const auto &arg : args)
        if (auto nested = std::get_if<DependentType>(&arg))
          visit(visit, *nested);
    };
    if (type.nested) {
      auto &pattern = *type.nested->pattern;
      if ((pattern.unit_local || pattern.scope.contains("__anonymous")) &&
          pattern.name.starts_with(prefix))
        exposed(type.nested->loc);
      arguments(type.nested->arguments);
    }
    arguments(type.ttp_args);
  };
  auto check_declaration = [&](const auto &function) {
    check_type(check_type, function.result);
    for (const auto &parameter : function.params)
      check_type(check_type, parameter.type);
  };
  auto check_class = [&](auto &&visit, const DependentClass &record) -> void {
    for (const auto &base : record.bases)
      check_type(check_type, base.type);
    for (const auto &field : record.fields)
      check_type(check_type, field.type);
    for (const auto &object : record.statics)
      check_type(check_type, object.type);
    for (const auto &alias : record.aliases)
      check_type(check_type, alias.type);
    for (const auto &ctor : record.ctors)
      for (const auto &parameter : ctor.params)
        check_type(check_type, parameter.type);
    for (const auto &method : record.methods)
      check_declaration(method);
    for (const auto &method : record.member_templates)
      check_declaration(method);
    for (const auto &nested : record.nested_classes)
      if (nested.pattern)
        visit(visit, *nested.pattern);
  };
  if (def.class_pattern)
    check_class(check_class, *def.class_pattern);
  if (def.var_pattern)
    check_type(check_type, def.var_pattern->type);
  if (def.func_pattern)
    check_declaration(*def.func_pattern);
  if (exporting && def.alias_type)
    check_type(check_type, *def.alias_type);

  Scope constants;
  auto check_key = [&](const string &key, const string &spelling, const Loc &loc,
                       bool addr_of) {
    if (!key.starts_with(prefix))
      return false;
    if (auto it = ctx.names.find(key); it != ctx.names.end()) {
      auto t = it->second->plain;
      if (t->unit_local && t->name.starts_with(prefix))
        exposed(loc);
      return true;
    }
    if (auto it = ctx.globals.find(key); it != ctx.globals.end()) {
      auto v = it->second;
      if (v->storage == Storage::Global && !v->owner && !v->block_static &&
          (v->is_static || v->name.contains("__anonymous")) &&
          v->name.starts_with(prefix)) {
        bool const_usable =
            !addr_of && v->type->is_const && !v->type->is_volatile &&
            (v->type->integral() || v->type->k == K::Enum) && v->folded;
        if (!const_usable)
          exposed(loc);
        // [basic.link] The value is usable by a non-odr-use even after
        // finish_import retires its provider's namespace binding. Keep
        // this binding on the template only, behind its own parameters.
        constants.vars.write().emplace(spelling, v);
        // Qualified lookup can replace the written namespace with the
        // provider's canonical prefix before the expression is replayed.
        constants.vars.write().emplace("::" + key, v);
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
        exposed(loc);
      return true;
    }
    if (auto it = ctx.generic.find(key); it != ctx.generic.end()) {
      if (!it->second.empty() && std::ranges::all_of(it->second, [](auto *t) {
            return t->unit_local || t->scope.contains("__anonymous");
          }))
        exposed(loc);
      return true;
    }
    return false;
  };
  auto check_scope = [&](const string &scope, const string &name,
                         const Loc &loc, bool addr_of, bool global) {
    auto spelling = global ? "::" + name : name;
    if (check_key(scope + "::" + name, spelling, loc, addr_of))
      return true;
    // Also inspect unnamed namespaces attached to this scope.
    if (auto uses = ctx.namespace_uses.find(scope);
        uses != ctx.namespace_uses.end()) {
      for (auto &use : uses->second) {
        if (use.contains("__anonymous") &&
            check_key(use + "::" + name, spelling, loc, addr_of))
          return true;
      }
    }
    return false;
  };
  // Replay-only expressions can name entities that no longer occur in
  // the result type, e.g. &object or decltype(object). Respect the scope
  // of each declaration, including a nested lambda or requirement body.
  auto check_tokens = [&](const Tokens &tokens, const FileSet &bound,
                          bool function, bool reference = false) {
    if (tokens.empty())
      return;
    LexicalUses uses(tokens);
    size_t id = tokens.size();
    if (function) {
      const auto name = unqualified(def.name);
      size_t width = 1 + def.conversion_type.size();
      for (size_t i = 0; i + width < tokens.size(); ++i)
        if (tokens[i].is(name) && tokens[i + width].is("(")) {
          auto open = i + width;
          if (uses.ends[open] == tokens.size())
            return;
          id = i;
          uses.parameters(open, uses.ends[open], tokens.size());
          break;
        }
    }
    for (size_t i = 0; i < tokens.size(); ++i) {
      auto &tok = tokens[i];
      if (i == id || !tok.id() || keyword(tok.text) ||
          (i && (tokens[i - 1].is(".") || tokens[i - 1].is("->"))))
        continue;
      bool global = i && tokens[i - 1].is("::");
      if (global && i > 1 &&
          (tokens[i - 2].is(">") || tokens[i - 2].is(">>") ||
           tokens[i - 2].is(")") ||
           (tokens[i - 2].id() && !keyword(tokens[i - 2].text))))
        continue;
      size_t start = i - size_t(global);
      bool hidden = !global && (bound.contains(tok.text) || uses.shadowed[i]);
      string name = tok.text;
      while (i + 2 < tokens.size() && tokens[i + 1].is("::") &&
             tokens[i + 2].id()) {
        name += "::" + tokens[i + 2].text;
        i += 2;
      }
      if (hidden)
        continue;
      while (start && tokens[start - 1].is("("))
        --start;
      bool address =
          reference ||
          (start && tokens[start - 1].is("&") &&
           (start < 2 ||
            !(tokens[start - 2].is(")") || tokens[start - 2].is("]") ||
              tokens[start - 2].kind == Kind::Number ||
              (tokens[start - 2].id() && !keyword(tokens[start - 2].text)))));
      string cur = global ? module_scope->prefix : def.scope;
      while (cur == module_scope->prefix || cur.starts_with(prefix)) {
        if (check_scope(cur, name, tok.loc, address, global) ||
            cur == module_scope->prefix)
          break;
        cur = scope_of(cur);
      }
    }
  };
  auto check_head = [&](auto &&visit, const vector<TemplateParam> &params,
                        FileSet bound) -> FileSet {
    for (const auto &param : params) {
      check_exposure(def.loc, param.value_type);
      if (param.default_type)
        check_type(check_type, *param.default_type);
      else if (!param.fallback.empty())
        check_tokens(param.fallback, bound, false,
                     param.value_type && param.value_type->ref());
      if (param.template_params) {
        auto nested = visit(visit, *param.template_params, bound);
        check_tokens(param.template_constraint, nested, false);
      }
      bound.insert(param.name);
    }
    return bound;
  };
  auto bound = check_head(check_head, def.params, {});
  check_tokens(def.constraint, bound, false);
  if (def.is_concept)
    check_tokens(def.body, bound, false);
  else if (def.alias && exporting && !def.alias_type && def.body.size() >= 4)
    check_tokens(Tokens(def.body.begin() + 3, def.body.end()), bound, false);
  else if (!def.record && !def.alias && !def.variable && !def.guide)
    check_tokens(def.body, bound, true);
  if (!constants.vars.empty())
    def.environment.insert(def.environment.begin(), std::move(constants));
}

void Parser::publish(const string &name, Ty type, Variable *value,
                     Function *function, Template *definition) {
  if (owner || fn || friend_class)
    return;
  if (!ctx.unbound_class_templates.empty() &&
      ctx.unbound_class_templates.contains(name)) {
    auto loc = definition ? definition->loc
               : function ? function->loc
               : value    ? value->loc
               : pos      ? tokens[pos - 1].loc
                          : peek().loc;
    diagnostic(
        loc, "declaration conflicts with friend class template '" + name + "'",
        "E.template.redecl");
  }
  // An out-of-class definition of a nested type retains its member
  // declaration order. It adds no namespace lookup barrier.
  if ((type || value) && !name.contains('<') &&
      !ctx.type_access.contains(name)) {
    auto &index = ctx.declarations;
    auto &loc = pos ? tokens[pos - 1].loc : peek().loc;
    index.bind(type ? index.types : index.objects, name, loc);
  }
  if (ctx.modules && pos && !module_scope && !name.starts_with("__cf_module_"))
    ctx.modules->record_origin(name, tokens[pos - 1],
                               function     ? function->first_declaration
                               : definition ? definition->first_declaration
                                            : 0);
  if (!module_scope)
    return;
  // Declarations in a linkage specification belong to the global
  // module, even when the enclosing namespace uses a module prefix.
  if (linkage_spec) {
    auto &m = *ctx.modules;
    if (function && function->first_declaration && name == function->name)
      m.global_overloads.insert(function->first_declaration);
    else if (definition && definition->first_declaration &&
             name == definition->name)
      m.global_overloads.insert(definition->first_declaration);
  }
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
  SemanticContext before{
      index, 0, point, ctx.modules ? &*ctx.modules : nullptr, prefix, loc.file};
  for (auto &[name, entry] : names) {
    auto id = prefix.empty() ? name : prefix + "::" + name;
    // Importing a declaration at its own path cannot move a binding
    // that the importer already has (e.g. through a textual include).
    auto introduce = [&](auto item) {
      if (item->name != id ||
          before.hidden_header_name(id, item->first_declaration))
        index.introduce(id, item->first_declaration, loc, point);
    };
    for (auto f : entry.functions)
      introduce(f);
    for (auto def : entry.templates)
      introduce(def);
    if (prefix.empty() && ctx.modules) {
      // An importer can name an exported overload even if its provider
      // included a private header declaring other functions of that name.
      auto &origin = ctx.modules->origins[id];
      origin.add(loc.file);
      for (auto f : entry.functions)
        origin.add(loc.file, f->first_declaration);
      for (auto def : entry.templates)
        origin.add(loc.file, def->first_declaration);
    }
    if (entry.is_namespace || !entry.namespace_alias.empty())
      index.bind(index.spaces, id, loc, point);
    if (entry.type)
      index.bind(index.types, id, loc, point);
    if (entry.value)
      index.bind(index.objects, id, loc, point);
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
    if (entry.from_using)
      index.using_names.insert(id);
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
        if (!dest.header_class || *dest.header_class)
          dest.header_class = entry.header_class;
        dest.type = entry.type;
        dest.type_domain = entry.type_domain;
      }
      if (entry.value)
        dest.value = entry.value;
      dest.is_namespace |= entry.is_namespace;
      dest.is_inline |= entry.is_inline;
      dest.from_using |= entry.from_using;
      if (!entry.namespace_alias.empty())
        dest.namespace_alias = entry.namespace_alias;
      extend(dest.functions, entry.functions);
      extend(dest.templates, entry.templates);
    }
  }
}

namespace {
// Imports translate recursively in the same context. Each unit owns its
// requests and finishes them before publishing its declaration image.
struct UnitInstantiations {
  Context::DeferredInstantiations bodies;
  Context::DeferredInstantiations *&active;
  Context::DeferredInstantiations *parent = std::exchange(active, &bodies);
  ~UnitInstantiations() { active = parent; }
};
} // namespace

void ModuleGraph::translate(Context &ctx, const ModuleUnit &root, bool capture,
                            bool semantic) {
  translate_unit(ctx, root, capture, semantic, nullptr);
}

void ModuleGraph::translate_once(Context &ctx, ModuleUnit &root) {
  // Header units can have no directives and still be replayed by later
  // importers. Only a standalone non-provider can give up its token buffer.
  bool consume =
      root.primary_input && root.directives.empty() && !root.provides();
  translate_unit(ctx, root, false, false, consume ? &root.tokens : nullptr);
}

void ModuleGraph::translate_unit(Context &ctx, const ModuleUnit &root,
                                 bool capture, bool semantic,
                                 Tokens *consumable) {
  observed_exports.clear();
  boundary.reset();
  auto instantiate = [&](Parser &parser, UnitInstantiations &pending) {
    // At the final point, nested requests must be checked immediately,
    // including a use whose argument never became complete.
    ctx.deferred_instantiations = nullptr;
    for (auto &request : pending.bodies.virtuals) {
      auto f = request.function;
      if (!f->explicit_specialization && !f->body &&
          pending.bodies.queued.insert(f).second)
        pending.bodies.requests.push_back(std::move(request));
    }
    pending.bodies.virtuals.clear();
    for (auto &[function, loc, cause, callers] : pending.bodies.requests) {
      ScopedSemanticCause resume{ctx.observations.cause};
      ctx.observations.cause = cause;
      try {
        parser.require_body(function, loc);
      } catch (Error &error) {
        for (auto it = callers.rbegin(); it != callers.rend(); ++it)
          note_instantiation(error, ctx.opt, it->second, it->first->name);
        throw;
      }
    }
    pending.bodies.requests.clear();
    pending.bodies.queued.clear();
    ctx.deferred_instantiations = &pending.bodies;
  };
  auto finish = [&] {
    // [temp.explicit] A variable template definition may follow the
    // explicit instantiation. Only a still pending definition request
    // needs a diagnostic at the end of the translation unit.
    for (const auto &[pattern, uses] : ctx.waiting.variables)
      for (const auto &use : uses)
        if (use.instance.instantiation == Instantiation::Definition)
          fail(use.loc,
               "explicit instantiation requires a definition of '" +
                   pattern->name + "'",
               "E.template.instantiation");
    finish_immediate_signatures(ctx);
  };
  if (root.directives.empty()) {
    UnitInstantiations pending{{}, ctx.deferred_instantiations};
    Tokens input =
        consumable ? std::exchange(*consumable, Tokens{}) : root.tokens;
    Parser parser(ctx, std::move(input));
    if (opt.track_definitions())
      parser.definitions = &definitions;
    parser.translation_unit();
    instantiate(parser, pending);
    finish();
    if (parser.definitions)
      definitions.finish_unit(ctx);
    return;
  }
  std::unordered_map<const ModuleUnit *, PublicNames> views;
  auto &access = ctx.modules.emplace();
  HeaderReplay replay;
  unsigned import_id = 0;
  std::unordered_map<const ModuleUnit *, FileSet> forwarded;
  auto parse = [&](auto &&visit,
                   const ModuleUnit &unit) -> const PublicNames & {
    if (auto it = views.find(&unit); it != views.end())
      return it->second;
    UnitInstantiations pending{{}, ctx.deferred_instantiations};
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
      access.domains.try_emplace(domain, unit.primary());
    if (!unit.header && domain.empty())
      access.visible[domain].insert(unit.path);
    auto &exported_headers = forwarded[&unit];
    vector<string> own_headers;
    auto snapshot = [&] {
      if (!unit.provides() || unit.header)
        return;
      HeaderReplay::layouts(access, scope.published, own_headers);
      auto stored = expected_exports.find(&unit);
      if (!capture && stored == expected_exports.end())
        return;
      auto index = export_index(scope.published,
                                unit.declarations || (semantic && !imported),
                                access.domains, ctx.strings);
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
      vector<string> included;
      auto input = replay.collect(unit, begin, end, access.headers, included);
      if (unit.header) {
        for (auto &file : included)
          exported_headers.insert(unit.name == "std" ? "std:" + file : file);
      } else {
        auto &allowed = access.visible[domain];
        allowed.insert(included.begin(), included.end());
        own_headers.insert(own_headers.end(), included.begin(), included.end());
      }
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
        access.current = scope.prefix;
        instantiate(parser, pending);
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
          scope.expose(ctx, names,
                       d.exported && d.kind == ModuleDirective::Import, d.loc);
          if (d.provider->partition() && d.provider->declarations &&
              (unit.declarations || (semantic && !imported)))
            scope.remember_partition(ctx);
          if (!unit.header)
            access.visible[domain].insert(files.begin(), files.end());
          if (d.exported || unit.header)
            exported_headers.insert(files.begin(), files.end());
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
    instantiate(parser, pending);
    if (!scope.private_fragment)
      snapshot();
    return views.emplace(&unit, std::move(scope.published)).first->second;
  };
  parse(parse, root);
  finish();
  if (opt.track_definitions())
    definitions.finish_unit(ctx);
}
} // namespace cf::front
