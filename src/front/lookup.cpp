#include "front/c_linkage.hpp"
#include "front/parser.hpp"
#include "front/reference.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
namespace {
NameLinkage namespace_linkage(const Context &ctx, const string &name,
                              bool internal, bool exported = false,
                              unsigned declaration = 0) {
  if (internal || name.contains("__anonymous"))
    return NameLinkage::Internal;
  if (!ctx.modules || !name.starts_with("__cf_module_") || exported)
    return NameLinkage::External;
  auto &m = *ctx.modules;
  // A function name can denote overloads with different attachments.
  bool external = declaration ? m.global_overloads.contains(declaration)
                              : m.global_names.contains(name) ||
                                    m.exported_names.contains(name);
  return external ? NameLinkage::External : NameLinkage::Module;
}
} // namespace

// [basic.link] Linkage belongs to the name of the declared entity.
// The object-file symbol can vary across targets and instantiations.
NameLinkage name_linkage(const Context &ctx, const Template &def) {
  if (def.owner)
    return name_linkage(ctx, def.owner->type);
  if (def.friend_class && def.friend_class->type)
    return name_linkage(ctx, def.friend_class->type);
  return namespace_linkage(ctx, def.name, def.unit_local, def.exported,
                           def.first_declaration);
}

NameLinkage name_linkage(const Context &ctx, Ty type) {
  if (!type || type->plain != type || (!type->object() && type->k != K::Enum))
    return NameLinkage::None;
  if (type->object()) {
    auto &r = *type->record;
    if (r.enclosing_function || r.lambda)
      return NameLinkage::None;
    if (r.enclosing)
      return name_linkage(ctx, r.enclosing->type);
    if (r.primary_template)
      return name_linkage(ctx, *r.primary_template);
  } else if (auto it = ctx.type_access.find(type->name);
             it != ctx.type_access.end() && it->second.first)
    return name_linkage(ctx, it->second.first->type);
  if (type->name.contains(".__local."))
    return NameLinkage::None;
  return namespace_linkage(ctx, type->name, type->unit_local);
}

NameLinkage name_linkage(const Context &ctx, const Function &f) {
  if (f.owner)
    return name_linkage(ctx, f.owner->type);
  if (f.pattern)
    return name_linkage(ctx, *f.pattern);
  if (f.defined && !f.hidden_in.empty() && !f.local && !f.exported &&
      !f.c_link && !f.hidden_in.front()->enclosing_function)
    return name_linkage(ctx, f.hidden_in.front()->type);
  return namespace_linkage(ctx, f.name, f.unit_local(), f.c_link || f.exported,
                           f.first_declaration);
}

NameLinkage name_linkage(const Context &ctx, const Variable &v) {
  if (v.storage != Storage::Global || v.block_static)
    return NameLinkage::None;
  if (v.owner)
    return name_linkage(ctx, v.owner->type);
  return namespace_linkage(ctx, v.name, v.unit_local(), v.c_link);
}

void DeclarationIndex::bind(Map<Point> &table, const string &path,
                            const Loc &loc, unsigned import_point) {
  auto [entry, added] = table.try_emplace(path);
  // A name introduced only by friendship has an identity but no point
  // of visibility until a matching namespace declaration is seen.
  if (added || !entry->second.epoch)
    entry->second = {import_point ? import_point : ++epoch, loc,
                     import_point != 0};
}
void DeclarationIndex::introduce(const string &path, unsigned entity,
                                 const Loc &loc, unsigned import_point) {
  if (!entity)
    return;
  auto &bindings = introductions[path];
  if (!bindings.contains(entity))
    bindings.emplace(entity, Point{import_point ? import_point : ++epoch, loc,
                                   import_point != 0});
}

bool SemanticContext::visible(const Map<DeclarationIndex::Point> &bindings,
                              const string &path) const {
  auto it = bindings.find(path);
  return it == bindings.end() ||
         (it->second.epoch && (!definition || it->second.epoch <= definition));
}

void LookupBuffer::add(LookupExclusion item) {
  if (excluded.size() < limit &&
      std::ranges::none_of(excluded, [&](auto &entry) {
        return entry.entity == item.entity && entry.path == item.path;
      }))
    excluded.push_back(std::move(item));
}
Json LookupExclusion::event(unsigned attempt, bool adl) const {
  Json row{{"kind", "lookup.excluded"},
           {"attempt", attempt},
           {"path", path},
           {"search", adl ? "argument-dependent" : "ordinary"},
           {"location", declaration.json()},
           {"template", is_template},
           {"entity_id", entity},
           {"definition_epoch", definition},
           {"visible_from", introduction ? introduction->epoch : entity},
           {"reason", introduction ? "introduced-after-definition"
                                   : "declared-after-definition"}};
  if (introduction)
    row["introduced_at"] = introduction->site.json();
  return row;
}

bool Parser::visible_template(const string &path, unsigned limit,
                              LookupBuffer *buffer) const {
  auto it = ctx.generic.find(path);
  if (it == ctx.generic.end())
    return false;
  auto context = semantic_context();
  bool found = false;
  for (auto def : it->second) {
    if (!def->hidden_friend() && !later_member(def) &&
        (def->kind() != TemplateKind::Function ||
         !context.excluded(path, def, limit, buffer))) {
      if (!buffer)
        return true;
      found = true;
    }
  }
  return found;
}

Overloads Parser::visible_functions(const string &path, unsigned limit,
                                    LookupBuffer *buffer) const {
  Overloads result;
  auto context = semantic_context();
  if (auto it = ctx.overloads.find(path); it != ctx.overloads.end())
    for (auto function : it->second)
      if (!later_member(function) && !function->block_only &&
          function->hidden_in.empty() &&
          !context.excluded(path, function, limit, buffer))
        result.push_back(function);
  return result;
}

// Keep the functions in one lookup result together until the call or
// address target supplies the types used for overload resolution.
vector<string> Parser::function_paths(const string &name, bool nonmember,
                                      LookupBuffer *buffer) const {
  bool qualified = name.contains("::");
  auto limit = definition_epoch();
  bool local_directives = false;
  if (!qualified)
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
      if (auto found = it->using_functions.find(name);
          found != it->using_functions.end())
        return found->second;
      local_directives |= !it->using_ns.empty();
    }
  auto visible = [&](const string &path) {
    bool generic = visible_template(path, limit, buffer);
    bool normal = (buffer || !generic) && ctx.overloads.contains(path) &&
                  !visible_functions(path, limit, buffer).empty();
    return generic || normal;
  };
  // [over.match.oper] Non-member operator lookup ignores class members.
  // Skip the class scopes before any inherited lookup can report an
  // ambiguity. Member candidates come from the operands themselves.
  if (nonmember && !qualified) {
    auto scope = friend_class ? friend_class->name : scope_name();
    while (!scope.empty() && !ctx.namespaces.contains(scope))
      scope = scope_of(scope);
    return namespace_paths(scope, name, false, visible, limit);
  }
  // Reuse class lookup, including inherited names and module prefixes,
  // until reaching the first namespace in the scope chain.
  string start;
  bool expand = local_directives || !ctx.namespace_uses.empty() ||
                !ctx.inline_namespaces.empty() ||
                (ctx.modules && !ctx.modules->headers.empty() &&
                 !module_prefix().empty());
  for (auto &path : paths(name)) {
    auto scope = scope_of(path);
    if (expand && (scope.empty() || ctx.namespaces.contains(scope))) {
      start = std::move(scope);
      break;
    }
    if (nonmember) {
      auto it = ctx.names.find(scope);
      if (it != ctx.names.end() && it->second->object())
        continue;
    }
    if (visible(path))
      return {path};
  }
  if (!expand || (qualified && start.empty() && !scope_of(name).empty()))
    return {};
  return namespace_paths(start, unqualified(name), qualified, visible, limit);
}

vector<string> Parser::inline_namespace_set(const string &root) const {
  vector<string> scopes{root};
  for (size_t i = 0; i < scopes.size(); ++i) {
    auto found = ctx.inline_namespaces.find(scopes[i]);
    if (found != ctx.inline_namespaces.end())
      scopes.insert(scopes.end(), found->second.begin(), found->second.end());
  }
  return scopes;
}

// [dcl.meaning] Lookup for an explicit instantiation or specialization
// considers only templates nominable in the target namespace. A using
// declaration can introduce another template into the same lookup table.
// Ignore module storage prefixes when comparing namespace membership.
vector<Template *> Parser::nominable_templates(const string &name) const {
  auto bare = [&](string_view path) {
    return ctx.modules ? ModuleVisibility::relative(path) : path;
  };
  vector<Template *> result;
  auto id = unqualified(name);
  for (const auto &scope : inline_namespace_set(scope_of(name))) {
    auto path = scope.empty() ? id : scope + "::" + id;
    auto it = ctx.generic.find(path);
    if (it == ctx.generic.end() || hidden_header_name(path))
      continue;
    for (auto primary : it->second)
      if (!semantic_context().hidden_header_name(path,
                                                 primary->first_declaration) &&
          bare(primary->name) == bare(path) &&
          std::ranges::find(result, primary) == result.end())
        result.push_back(primary);
  }
  return result;
}

// Resolve the terminal name before filtering by target namespace.
// A variable template and a function template from separate namespaces
// are ambiguous at lookup, even if just one would be nominable.
vector<Template *> Parser::declarator_templates(const string &name,
                                                const Loc &use) const {
  bool legacy = unqualified_instantiation_lookup();
  SemanticEvent event(ctx, "lookup.declarator",
                      legacy ? "basic.lookup.unqual" : "dcl.meaning", use);
  if (event) {
    event.row()["name"] = name;
    event.row()["qualified"] = written_qualified;
    event.row()["lookup"] = legacy ? "unqualified" : "nominable";
  }
  auto context = semantic_context();
  auto visible = [&](const string &key) {
    return (ctx.globals.contains(key) &&
            context.visible(ctx.declarations.objects, key)) ||
           (ctx.names.contains(key) &&
            context.visible(ctx.declarations.types, key)) ||
           visible_template(key) ||
           (ctx.overloads.contains(key) && !visible_functions(key).empty());
  };
  auto found = namespace_paths(scope_of(name), unqualified(name),
                               written_qualified, visible, 0);
  vector<Template *> candidates;
  bool has_function = false, has_other = false;
  for (auto &path : found) {
    has_function |=
        ctx.overloads.contains(path) && !visible_functions(path).empty();
    has_other |= (ctx.globals.contains(path) &&
                  context.visible(ctx.declarations.objects, path)) ||
                 (ctx.names.contains(path) &&
                  context.visible(ctx.declarations.types, path));
    if (auto it = ctx.generic.find(path); it != ctx.generic.end())
      for (auto candidate : it->second) {
        if (candidate->hidden_friend() || later_member(candidate) ||
            context.hidden_header_name(path, candidate->first_declaration))
          continue;
        if (candidate->kind() != TemplateKind::Function) {
          has_other = true;
          continue;
        }
        has_function = true;
        if (std::ranges::find(candidates, candidate) == candidates.end())
          candidates.push_back(candidate);
      }
  }
  if (event) {
    auto &row = event.row();
    row["path_count"] = unsigned(found.size());
    row["paths"] = Json::Array(
        found.begin(), found.begin() + std::min(found.size(), size_t(32)));
    row["found_templates"] = unsigned(candidates.size());
  }
  if (found.size() > 1 && has_function && has_other) {
    event.finish("ambiguous");
    diagnostic(
        use, "ambiguous reference to '" + name + "' in a template declaration",
        "E.lookup.ambiguous");
  }
  auto local = nominable_templates(name);
  vector<Template *> selected;
  for (auto candidate : candidates)
    if (legacy || std::ranges::find(local, candidate) != local.end())
      selected.push_back(candidate);
  if (event) {
    Json::Array excluded;
    unsigned count = 0;
    for (auto candidate : candidates)
      if (std::ranges::find(selected, candidate) == selected.end()) {
        ++count;
        if (excluded.size() < 32)
          excluded.push_back(Json{{"name", candidate->name},
                                  {"location", candidate->loc.json()},
                                  {"reason", "not-nominable"}});
      }
    event.row()["excluded_count"] = count;
    event.row()["excluded"] = std::move(excluded);
    event.row()["candidate_count"] = unsigned(selected.size());
    event.finish(selected.empty() ? "empty" : "found");
  }
  return selected;
}

vector<string>
Parser::namespace_paths(const string &start, const string &id, bool qualified,
                        const std::function<bool(const string &)> &visible,
                        unsigned limit, LookupKind kind) const {
  vector<string> result;
  auto collect = [&](const string &scope) {
    string path = scope.empty() ? id : scope + "::" + id;
    if (!hidden_header_name(path) && visible(path) &&
        std::ranges::find(result, path) == result.end())
      result.push_back(std::move(path));
  };
  auto include = [](vector<string> &list, const string &item) {
    if (std::ranges::find(list, item) == list.end())
      list.push_back(item);
  };
  auto extend = [&](vector<string> &list, const auto &table,
                    const string &scope) {
    if (auto i = table.find(scope); i != table.end())
      for (auto &child : i->second)
        include(list, child);
  };
  auto nominate = [&](vector<string> &list, const string &scope) {
    auto uses = ctx.namespace_uses.find(scope);
    if (uses == ctx.namespace_uses.end())
      return;
    auto points = ctx.declarations.directives.find(scope);
    for (auto &target : uses->second) {
      if (ctx.modules && semantic_context().hidden_directive(scope, target))
        continue;
      if (limit && points != ctx.declarations.directives.end()) {
        auto point = points->second.find(target);
        if (point != points->second.end() && point->second.epoch > limit)
          continue;
      }
      include(list, target);
    }
  };
  if (qualified) {
    // [namespace.qual] Search a namespace and its inline set first.
    // Only an empty direct result follows using-directives, independently
    // for each nominated namespace. A cycle may lead back to the root.
    auto context = semantic_context();
    vector<string> pending{start};
    for (size_t i = 0; i < pending.size(); ++i) {
      auto direct = inline_namespace_set(pending[i]);
      if (auto global = header_namespace(pending[i]))
        for (auto &other : inline_namespace_set(*global))
          include(direct, other);
      bool found = false;
      for (auto &scope : direct) {
        auto path = scope.empty() ? id : scope + "::" + id;
        if (context.hidden_header_name(path))
          continue;
        found |= visible(path) ||
                 (kind == LookupKind::Ordinary && ctx.globals.contains(path) &&
                  context.visible(ctx.declarations.objects, path)) ||
                 (ctx.names.contains(path) &&
                  context.visible(ctx.declarations.types, path));
        collect(scope);
      }
      if (!found)
        for (auto &scope : direct)
          nominate(pending, scope);
    }
    return result;
  }

  // [basic.lookup.unqual] A nominated namespace contributes at the
  // first enclosing scope that contains it. Keep transitive nominations
  // active as the search ascends, stopping at the first non-empty level.
  vector<string> active;
  for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
    for (auto &target : it->using_ns)
      include(active, target);
  size_t expanded = 0;
  for (auto scope = start;; scope = scope_of(scope)) {
    auto global = header_namespace(scope);
    nominate(active, scope);
    extend(active, ctx.inline_namespaces, scope);
    if (global) {
      nominate(active, *global);
      extend(active, ctx.inline_namespaces, *global);
    }
    while (expanded < active.size()) {
      auto target = active[expanded++];
      nominate(active, target);
      extend(active, ctx.inline_namespaces, target);
    }
    collect(scope);
    if (global)
      collect(*global);
    auto enclosed = [](const string &where, const string &target) {
      return where.empty() || target == where ||
             target.starts_with(where + "::");
    };
    for (auto &target : active)
      if (enclosed(scope, target) || (global && enclosed(*global, target)))
        collect(target);
    if (!result.empty() || scope.empty())
      return result;
  }
}

// Namespace aliases introduce bindings, not new namespace identities.
// Search with the same nomination rules as ordinary and overload lookup.
std::optional<string> Parser::namespace_target(const string &name,
                                               const Loc &use) const {
  bool qualified = name.contains("::");
  if (!qualified)
    for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope)
      if (auto it = scope->namespace_alias.find(name);
          it != scope->namespace_alias.end())
        return it->second;
  auto context = semantic_context();
  auto visible = [&](const string &path) {
    return (ctx.namespaces.contains(path) ||
            ctx.namespace_alias.contains(path)) &&
           context.visible(ctx.declarations.spaces, path);
  };
  for (auto &path : paths(name)) {
    auto scope = scope_of(path);
    if (!scope.empty() && !ctx.namespaces.contains(scope))
      continue;
    auto group = namespace_paths(scope, unqualified(name), qualified, visible,
                                 definition_epoch());
    std::optional<string> result;
    for (auto &key : group) {
      auto it = ctx.namespace_alias.find(key);
      auto &target = it == ctx.namespace_alias.end() ? key : it->second;
      if (result && header_namespace(*result) == target)
        continue;
      if (result && header_namespace(target) == *result)
        result = target;
      if (result && *result != target) {
        if (!use)
          return {};
        diagnostic(use,
                   "ambiguous namespace '" + name + "' through '" + *result +
                       "' and '" + target + "'",
                   "E.lookup.ambiguous");
      }
      result = target;
    }
    return result;
  }
  return {};
}

// Consider the whole namespace lookup result before choosing a path.
// A using-declaration can give the same entity several paths.
// Different functions still belong to one overload set.
vector<string> Parser::ordinary_paths(const string &name, const Loc *use,
                                      bool as_template, LookupKind kind,
                                      bool fixed_bases) const {
  auto chain = paths(name, as_template, kind, fixed_bases);
  bool qualified = name.contains("::");
  auto limit = definition_epoch();
  if (ctx.namespace_uses.empty() && ctx.inline_namespaces.empty() &&
      (qualified || std::ranges::none_of(scopes, [](const Scope &s) {
         return !s.using_ns.empty();
       })))
    return chain;
  auto context = semantic_context();
  auto visible = [&](const string &path) {
    if (ctx.names.contains(path) &&
        context.visible(ctx.declarations.types, path))
      return true;
    if (kind == LookupKind::TypeOnly)
      return as_template && visible_template(path, limit);
    return (ctx.globals.contains(path) &&
            context.visible(ctx.declarations.objects, path)) ||
           visible_template(path, limit) ||
           (ctx.overloads.contains(path) &&
            !visible_functions(path, limit).empty());
  };
  for (auto &path : chain) {
    auto scope = scope_of(path);
    if (!scope.empty() && !ctx.namespaces.contains(scope)) {
      // A non-static field has no namespace table entry. It still
      // stops unqualified lookup before a using-directive takes effect.
      if (visible(path) ||
          (kind == LookupKind::Ordinary && hides_type(path, context)))
        return chain;
      continue;
    }
    // Member lookup may already have replaced an injected class name
    // D<T>::B with B<T>. Preserve that specialization when following
    // namespace directives or searching an inline namespace set.
    auto id = unqualified(path);
    auto group = namespace_paths(scope, id, qualified, visible, limit, kind);
    if (!use || group.size() < 2)
      return group;
    auto identity = [&](const string &key) {
      auto object = ctx.globals.find(key);
      auto type = ctx.names.find(key);
      return std::pair{kind == LookupKind::TypeOnly ||
                               object == ctx.globals.end() ||
                               !context.visible(ctx.declarations.objects, key)
                           ? nullptr
                           : object->second,
                       type == ctx.names.end() ||
                               !context.visible(ctx.declarations.types, key)
                           ? nullptr
                           : type->second};
    };
    const auto &first = group.front();
    auto entity = identity(first);
    for (auto &other : group)
      if (auto found = identity(other);
          entity.second != found.second ||
          !same_entity(entity.first, found.first)) {
        const auto &where =
            qualified && pos && pos <= tokens.size() && tokens[pos - 1].is(id)
                ? tokens[pos - 1].loc
                : *use;
        diagnostic(where,
                   "ambiguous reference to '" + id + "' through '" + first +
                       "' and '" + other + "'",
                   "E.lookup.ambiguous");
      }
    return group;
  }
  return chain;
}

Overloads Parser::converting_constructors(const string &name, const Args &args,
                                          const Loc &loc) {
  return functions(name, args, loc, nullptr, nullptr, nullptr, nullptr, true);
}

Overloads Parser::functions(const string &name, const Args &args, Loc loc,
                            TemplateArguments explicit_list,
                            const AssociatedClasses *associated, Expr object,
                            Ty address_target, bool implicit, unsigned limit,
                            OverloadProbe *probe, TemplateLookup lookup,
                            CandidateDefaults *defaults) {
  // 'name' is the canonical spelling selected during lookup. Looking up
  // that spelling again from the call site could find an unrelated member.
  bool generic = ctx.generic.contains(name);
  auto context = semantic_context();
  context.dependent_adl = associated && !limit;
  bool foreign = associated && (context.foreign_module(name) ||
                                context.hidden_header_name(name));
  Overloads result;
  LookupBuffer excluded{probe && associated && limit ? probe->log.remaining()
                                                     : 0};
  if (auto it = ctx.overloads.find(name); it != ctx.overloads.end()) {
    for (auto f : it->second) {
      if (later_member(f) ||
          context.excluded(name, f, limit,
                           excluded.limit ? &excluded : nullptr) ||
          f->block_only || explicit_list.specified ||
          (implicit && f->explicit_ctor) || (generic && f->function_template))
        continue;
      if ((f->hidden_in.empty() && (!foreign || f->exported)) ||
          (associated && std::ranges::any_of(f->hidden_in, [&](auto r) {
             return associated->contains(r);
           })))
        result.push_back(f);
    }
  }
  if (probe)
    probe->exclude(excluded.excluded, true);
  if (generic) {
    auto selected =
        specialize(name, explicit_list, args, loc, associated, object,
                   address_target, implicit, limit, probe, lookup, defaults);
    result.insert(result.end(), selected.begin(), selected.end());
  }
  if (!args.empty() && !ctx.inheriting.empty()) {
    if (auto it = ctx.inheriting.find(name); it != ctx.inheriting.end())
      inherited_candidates(result, *it->second, args, loc, implicit);
  }
  return result;
}

// A template-id can already designate a specialization without a target.
// If any pattern still permits deduction, wait for the destination
// before committing to a function or instantiating its body.
bool Parser::explicit_address(Expr e) const {
  auto list = explicit_template_args.find(e);
  if (list == explicit_template_args.end() || additional_sets.contains(e))
    return false;
  auto patterns = ctx.generic.find(e->text);
  if (patterns == ctx.generic.end())
    return false;
  return std::ranges::all_of(patterns->second, [&](auto def) {
    return def->params.size() <= list->second.size() &&
           !std::ranges::any_of(def->params, &TemplateParam::pack);
  });
}

// In a placeholder or decltype context a specialization may be
// determined entirely by explicit and default template arguments.
Expr Parser::undeduced_address(Expr e) {
  if (!e || e->type ||
      (e->kind != N::Function && e->kind != N::Address &&
       e->kind != N::MemberAddress))
    return e;
  auto name = e->kind == N::Address ? e->arg() : e;
  if (explicit_template_args.contains(name))
    if (auto f = select_address(e))
      return resolved_address(e, f);
  return e;
}

// [over.over] Match the target function type, allowing the function
// pointer conversion that discards noexcept. There are no conversions
// of individual arguments as there would be for a call expression.
Function *Parser::select_address(Expr e, Ty target) {
  bool address_of = e->kind == N::Address;
  if (address_of)
    e = e->arg();
  if (e->kind != N::Function && e->kind != N::MemberAddress)
    return nullptr;
  address_of |= e->kind == N::MemberAddress;
  bool member = false;
  Args args;
  if (target) {
    if (target->ref())
      target = target->elem;
    member = target->member_function();
    if (member && e->kind != N::MemberAddress)
      return nullptr;
    if (target->ptr() || member)
      target = target->elem;
    else if (address_of)
      return nullptr;
    if (target->k != K::Fn)
      return nullptr;
    for (auto t : target->params) {
      auto arg = ctx.make(N::Empty, e->loc, t->ref() ? t->elem : t);
      arg->lvalue = t->k == K::Ref;
      arg->xvalue = t->k == K::RRef;
      args.push_back(arg);
    }
  }
  auto list = explicit_template_args.contains(e) ? &explicit_template_args.at(e)
                                                 : nullptr;
  auto set = block_calls.contains(e)
                 ? block_calls.at(e).functions
                 : functions(e->text, args, e->loc, list, nullptr, nullptr,
                             target, false, definition_epoch(), nullptr,
                             TemplateLookup::Reference);
  if (auto extra = additional_sets.find(e); extra != additional_sets.end())
    for (auto &path : extra->second) {
      auto more =
          functions(path, args, e->loc, list, nullptr, nullptr, target, false,
                    definition_epoch(), nullptr, TemplateLookup::Reference);
      set.insert(set.end(), more.begin(), more.end());
    }
  if (e->kind == N::MemberAddress && !list && e->access_through &&
      e->text.ends_with("::operator="))
    ctx.include_assignments(e->access_through, set);
  Overloads selected;
  for (auto f : set) {
    if (f->ctor || f->dtor ||
        (f->implicit_object() && e->kind != N::MemberAddress) ||
        (target && member != f->implicit_object()) ||
        std::ranges::find(selected, f) != selected.end() || !eligible(f))
      continue;
    if (f->result->placeholder())
      require_body(f, e->loc);
    is_noexcept(f);
    auto actual = member ? member_address_type(*f)->elem : f->type(ty);
    if (target && !function_compatible(ty, actual, target))
      continue;
    selected.push_back(f);
  }
  // A non-template removes all template specializations only after
  // matching the target. The declaring class is immaterial here. A
  // pointer-to-member conversion is checked separately after selection.
  if (std::ranges::any_of(selected,
                          [](auto f) { return !f->function_template; }))
    std::erase_if(selected, [](auto f) { return f->function_template; });
  return select_signature(selected);
}

// [over.over] and [temp.deduct.decl] order matching function types
// without forming a call or requiring an implicit object argument.
Function *Parser::select_signature(const Overloads &selected) {
  Function *chosen = nullptr;
  string_view reason;
  for (auto f : selected) {
    if (std::ranges::any_of(selected, [&](auto other) {
          return other != f && prefer_function(other, f, other->params.size(),
                                               FunctionOrder::Address, reason)
                                   .value_or(false);
        }))
      continue;
    if (chosen && same_entity(chosen, f)) {
      if (f->defined)
        chosen = f;
      continue;
    }
    if (chosen)
      return nullptr;
    chosen = f;
  }
  return chosen;
}

namespace {
// [basic.lookup.argdep] Only the innermost non-inline namespace and its
// inline namespace set participate. In particular using-directives at the
// declaration of a type do not extend its associated namespaces.
struct Associations {
  const Context &ctx;
  std::function<void(Ty)> complete;
  std::unordered_set<Record *> classes;
  std::unordered_set<Ty> visited;
  std::unordered_set<Record *> expanded_bases;
  vector<string> namespaces;

  void add_namespace(const string &scope) {
    if (std::ranges::find(namespaces, scope) != namespaces.end())
      return;
    namespaces.push_back(scope);
    if (auto children = ctx.inline_namespaces.find(scope);
        children != ctx.inline_namespaces.end())
      for (auto &child : children->second)
        add_namespace(child);
  }

  void enclose(const string &name, bool include_owner = true) {
    auto scope = scope_of(name);
    // A local class has a distinct internal scope for template identity,
    // but its associated namespace is still the enclosing namespace.
    if (unqualified(scope).starts_with(".__local."))
      scope = scope_of(scope);
    if (auto it = ctx.names.find(scope);
        it != ctx.names.end() && it->second->object()) {
      if (include_owner)
        classes.insert(it->second->record);
      while (ctx.names.contains(scope) && ctx.names.at(scope)->object())
        scope = scope_of(scope);
    }
    while (!scope.empty()) {
      auto parent = scope_of(scope);
      auto it = ctx.inline_namespaces.find(parent);
      if (it == ctx.inline_namespaces.end() ||
          std::ranges::find(it->second, scope) == it->second.end())
        break;
      scope = std::move(parent);
    }
    add_namespace(scope);
  }

  // [basic.lookup.argdep] Associate direct and indirect bases as
  // entities. Only argument types contribute their template arguments.
  // Treating a base as a fresh argument can instantiate an unbounded
  // series of pending specializations. A base may also occur later as
  // a real argument, so keep this traversal separate from visited.
  void bases(Record *record) {
    if (!record->complete || !expanded_bases.insert(record).second)
      return;
    for (auto base : record->bases) {
      auto parent = base->type->record;
      classes.insert(parent);
      enclose(parent->name, false);
      bases(parent);
    }
  }

  void add(Ty t) {
    if (!t || !visited.insert(t->plain).second)
      return;
    t = t->plain;
    if (t->member())
      add(t->record->type);
    if (t->k == K::Fn)
      for (auto param : t->params)
        add(param);
    if (t->ptr() || t->ref() || t->array() || t->k == K::Fn || t->member())
      return add(t->elem);
    if (t->k == K::Deduced && t->deduction)
      return enclose(t->deduction->name);
    if (t->k == K::Enum)
      return enclose(t->name);
    if (!t->object())
      return;
    // [temp.inst] A class definition affects ADL through its bases
    // and hidden friend declarations, even in an unevaluated operand.
    complete(t);
    auto record = t->record;
    classes.insert(record);
    enclose(record->name);
    bases(record);
    if (auto it = ctx.instances.find(t); it != ctx.instances.end())
      for (auto &arg : it->second.args)
        if (!arg.value)
          add(arg.type);
  }

  void argument(Expr e) {
    if (e->kind == N::Function && !e->type) {
      if (auto set = ctx.overloads.find(e->text); set != ctx.overloads.end())
        for (auto f : set->second) {
          add(f->result);
          for (auto param : f->params)
            add(param->type);
        }
    } else
      add(e->type);
  }
};
} // namespace

namespace {
// [temp.dep.type] Substitution has already replaced the member aliases
// of the enclosing classes. Follow their original declarations in reverse
// order, including dependencies nested inside other template-ids.
bool dependent_class_alias(const DeclarationIndex &index, const Record *owner,
                           string_view name) {
  std::unordered_set<string_view> referenced;
  for (auto r = owner; r; r = r->enclosing) {
    auto it = index.member_patterns.find(r);
    if (it == index.member_patterns.end())
      continue;
    for (auto p = it->second.rbegin(); p != it->second.rend(); ++p) {
      if (p->variable)
        continue;
      if (!name.empty() && name == p->name)
        name = {};
      else if (!referenced.erase(p->name))
        continue;
      for (size_t i = 0; i < p->type.size(); ++i) {
        auto &t = p->type[i];
        if (t.dependent_component())
          return true;
        if (t.id() && (!i || !p->type[i - 1].is("::")))
          referenced.insert(t.text);
      }
      if (referenced.empty())
        return false;
    }
  }
  return false;
}

// [temp.dep.expr] A block alias can name an earlier alias of a
// parameter. Consult the nearest binding for a written unqualified name.
bool fixed_components(std::span<const Token> tokens,
                      const vector<Scope> &scopes, bool in_template,
                      const DeclarationIndex &index, const Record *owner,
                      bool deduced = false) {
  // A decltype-specifier inside a template-id can name a fixed type.
  // Inspect its operand in the original scopes. A parameter or a local
  // with dependent type can still look concrete after substitution.
  size_t operand = 0;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &token = tokens[i];
    if (token.is("decltype") && !token.template_parameter &&
        i + 1 < tokens.size() && tokens[i + 1].is("(")) {
      ++operand;
      ++i;
      continue;
    }
    if (operand) {
      if (token.is("("))
        ++operand;
      else if (token.is(")"))
        --operand;
      else if (in_template && token.is("this"))
        return false;
    }
    if (token.dependent_component() && !(deduced && token.is("auto")))
      return false;
    if (!token.id() || (i && tokens[i - 1].is("::")))
      continue;
    bool bound = false;
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
      if (operand && in_template) {
        auto v = it->vars.find(token.text);
        if (v != it->vars.end()) {
          auto *var = v->second;
          if (!var->nondependent_type && (var->storage == Storage::Local ||
                                          var->storage == Storage::Parameter))
            return false;
          bound = true;
          break;
        }
      }
      if (!it->names.contains(token.text))
        continue;
      if (std::ranges::find(it->dependent_aliases, token.text) !=
          it->dependent_aliases.end())
        return false;
      bound = true;
      break;
    }
    if (in_template && owner && !bound &&
        dependent_class_alias(index, owner, token.text))
      return false;
  }
  return true;
}
} // namespace

bool Parser::fixed_type_tokens(size_t first, size_t last, bool deduced) const {
  return fixed_components(std::span(tokens).subspan(first, last - first),
                          scopes, definition_epoch() != 0, ctx.declarations,
                          owner, deduced);
}

bool Parser::fixed_argument(Expr e) const {
  if (!e)
    return false;
  if (e->type_dependence != TypeDependence::Infer)
    return e->type_dependence == TypeDependence::Independent;
  // A folded template argument is not necessarily a written literal.
  if (e->integer_literal || e->kind == N::String)
    return true;
  if (e->kind == N::Name) {
    auto *v = e->var;
    if (!v)
      return false;
    if (v->nondependent_type)
      return true;
    if (v->storage != Storage::Global || v->owner || v->block_static)
      return false;
    auto it = ctx.declarations.objects.find(v->name);
    return it != ctx.declarations.objects.end() &&
           it->second.epoch <= definition_epoch();
  }
  // Follow built-in operations and implicit conversions. A written
  // cast has its own dependence, determined by the target type.
  if (e->kind != N::Unary && e->kind != N::Binary &&
      e->kind != N::Conditional && e->kind != N::Cast &&
      e->kind != N::Address && e->kind != N::Deref &&
      !(e->kind == N::Init && !e->type))
    return false;
  return std::ranges::all_of(e->children,
                             [&](Expr arg) { return fixed_argument(arg); });
}

bool Parser::fixed_call(const Args &args,
                        TemplateArguments explicit_list) const {
  for (auto &part : explicit_list.syntax)
    if (!fixed_components(part, scopes, definition_epoch() != 0,
                          ctx.declarations, owner))
      return false;
  return std::ranges::all_of(args, [&](Expr e) { return fixed_argument(e); });
}

Overloads Parser::argument_lookup(const string &name, const Args &args, Loc loc,
                                  TemplateArguments explicit_list,
                                  Overloads initial, OverloadProbe *probe,
                                  CandidateDefaults *defaults,
                                  bool expanded_pack) {
  // [temp.dep.candidate] A concrete parameter stays non-dependent even
  // when a dependent parameter has the same type after substitution.
  unsigned limit = definition_epoch();
  if (limit && (expanded_pack || !fixed_call(args, explicit_list)))
    limit = 0;
  Associations associated{ctx, [&](Ty t) { complete_class(t, loc); }};
  for (auto e : args)
    associated.argument(e);
  for (auto &scope : associated.namespaces) {
    string path = scope.empty() ? name : scope + "::" + name;
    for (auto f : functions(path, args, loc, explicit_list, &associated.classes,
                            nullptr, nullptr, false, limit, probe,
                            TemplateLookup::Ordinary, defaults))
      if (std::ranges::find(initial, f) == initial.end()) {
        if (probe && !probe->log.full())
          probe->added_by_adl.insert(f);
        initial.push_back(f);
      }
  }
  return initial;
}

Overloads Parser::free_operators(const string &name, const Args &args,
                                 Loc loc) {
  Overloads ordinary;
  for (auto &path : function_paths(name, true))
    for (auto f : functions(path, args, loc, nullptr, nullptr, nullptr, nullptr,
                            false, definition_epoch()))
      if (std::ranges::find(ordinary, f) == ordinary.end())
        ordinary.push_back(f);
  return argument_lookup(name, args, loc, nullptr, std::move(ordinary));
}
} // namespace cf::front
