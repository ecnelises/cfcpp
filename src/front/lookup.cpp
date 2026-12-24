#include "front/parser.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
bool Parser::visible_template(const string &path, unsigned limit) const {
  auto it = ctx.generic.find(path);
  return it != ctx.generic.end() &&
         std::ranges::any_of(it->second, [&](auto def) {
           return !def->friend_class && !later_member(def) &&
                  (def->kind() != TemplateKind::Function ||
                   !later_function(path, def, limit));
         });
}

Overloads Parser::visible_functions(const string &path, unsigned limit) const {
  Overloads result;
  if (auto it = ctx.overloads.find(path); it != ctx.overloads.end())
    for (auto function : it->second)
      if (!later_member(function) && !later_function(path, function, limit) &&
          !function->block_only && function->hidden_in.empty())
        result.push_back(function);
  return result;
}

// Keep the functions in one lookup result together until the call or
// address target supplies the types used for overload resolution.
vector<string> Parser::function_paths(const string &name,
                                      bool nonmember) const {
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
    return visible_template(path, limit) ||
           (ctx.overloads.contains(path) &&
            !visible_functions(path, limit).empty());
  };
  // Reuse class lookup, including inherited names and module prefixes,
  // until reaching the first namespace in the scope chain.
  string start;
  bool expand = local_directives || !ctx.namespace_uses.empty() ||
                !ctx.inline_namespaces.empty();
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

vector<string>
Parser::namespace_paths(const string &start, const string &id, bool qualified,
                        const std::function<bool(const string &)> &visible,
                        unsigned limit) const {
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
    auto points = ctx.directive_epochs.find(scope);
    for (auto &target : uses->second) {
      if (limit && points != ctx.directive_epochs.end()) {
        auto point = points->second.find(target);
        if (point != points->second.end() && point->second > limit)
          continue;
      }
      include(list, target);
    }
  };
  if (qualified) {
    // [namespace.qual] Search a namespace and its inline set first.
    // Only an empty direct result follows using-directives, independently
    // for each nominated namespace. A cycle may lead back to the root.
    vector<string> pending{start};
    for (size_t i = 0; i < pending.size(); ++i) {
      vector<string> direct{pending[i]};
      for (size_t j = 0; j < direct.size(); ++j)
        extend(direct, ctx.inline_namespaces, direct[j]);
      bool found = false;
      for (auto &scope : direct) {
        auto path = scope.empty() ? id : scope + "::" + id;
        found |= visible(path) || ctx.globals.contains(path) ||
                 ctx.names.contains(path);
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
    nominate(active, scope);
    extend(active, ctx.inline_namespaces, scope);
    while (expanded < active.size()) {
      auto target = active[expanded++];
      nominate(active, target);
      extend(active, ctx.inline_namespaces, target);
    }
    collect(scope);
    for (auto &target : active)
      if (scope.empty() || target == scope || target.starts_with(scope + "::"))
        collect(target);
    if (!result.empty() || scope.empty())
      return result;
  }
}

// Consider the whole namespace lookup result before choosing a path.
// A using-declaration can give the same entity several paths.
// Different functions still belong to one overload set.
vector<string> Parser::ordinary_paths(const string &name, const Loc *use,
                                      bool as_template) const {
  auto chain = paths(name, as_template);
  bool qualified = name.contains("::");
  auto limit = definition_epoch();
  if (ctx.namespace_uses.empty() && ctx.inline_namespaces.empty() &&
      (qualified || std::ranges::none_of(scopes, [](const Scope &s) {
         return !s.using_ns.empty();
       })))
    return chain;
  auto visible = [&](const string &path) {
    return ctx.names.contains(path) || ctx.globals.contains(path) ||
           visible_template(path, limit) ||
           (ctx.overloads.contains(path) &&
            !visible_functions(path, limit).empty());
  };
  for (auto &path : chain) {
    auto scope = scope_of(path);
    if (!scope.empty() && !ctx.namespaces.contains(scope)) {
      if (visible(path))
        return chain;
      continue;
    }
    auto id = unqualified(name);
    auto group = namespace_paths(scope, id, qualified, visible, limit);
    if (!use || group.size() < 2)
      return group;
    auto identity = [&](const string &key) {
      auto object = ctx.globals.find(key);
      auto type = ctx.names.find(key);
      return std::pair{object == ctx.globals.end() ? nullptr : object->second,
                       type == ctx.names.end() ? nullptr : type->second};
    };
    const auto &first = group.front();
    auto entity = identity(first);
    for (auto &other : group)
      if (entity != identity(other)) {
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
                            const vector<Tokens> *explicit_list,
                            const AssociatedClasses *associated, Expr object,
                            Ty address_target, bool implicit, unsigned limit,
                            OverloadProbe *probe) {
  // 'name' is the canonical spelling selected during lookup. Looking up
  // that spelling again from the call site could find an unrelated member.
  bool generic = ctx.generic.contains(name);
  bool foreign =
      associated && (foreign_module(name) || hidden_header_name(name));
  Overloads result;
  if (auto it = ctx.overloads.find(name); it != ctx.overloads.end()) {
    for (auto f : it->second) {
      if (later_member(f) || later_function(name, f, limit) || f->block_only ||
          explicit_list || (implicit && f->explicit_ctor) ||
          (generic && f->function_template))
        continue;
      if ((f->hidden_in.empty() && (!foreign || f->exported)) ||
          (associated && std::ranges::any_of(f->hidden_in, [&](auto r) {
             return associated->contains(r);
           })))
        result.push_back(f);
    }
  }
  if (generic) {
    auto selected = specialize(
        name, explicit_list ? *explicit_list : vector<Tokens>{}, args, loc,
        associated, object, address_target, implicit, limit, probe);
    result.insert(result.end(), selected.begin(), selected.end());
  }
  if (!args.empty() && !ctx.inheriting.empty()) {
    if (auto it = ctx.inheriting.find(name); it != ctx.inheriting.end())
      inherited_candidates(result, *it->second, args, loc, implicit);
  }
  return result;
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
  Args args;
  if (target) {
    if (target->ref())
      target = target->elem;
    if (target->ptr())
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
                             target, false, definition_epoch());
  if (auto extra = additional_sets.find(e); extra != additional_sets.end())
    for (auto &path : extra->second) {
      auto more = functions(path, args, e->loc, list, nullptr, nullptr, target,
                            false, definition_epoch());
      set.insert(set.end(), more.begin(), more.end());
    }
  Function *chosen = nullptr;
  int best = -1;
  bool tied = false;
  for (auto f : set) {
    if (f->implicit_object() || f == chosen || !eligible(f))
      continue;
    if (f->result->placeholder())
      require_body(f, e->loc);
    is_noexcept(f);
    auto actual = f->type(ty);
    if (target && actual != target &&
        (!f->no_throw ||
         ty.signature(actual, false, false, K::Void, false) != target))
      continue;
    int rank = f->function_template ? 0 : 1;
    if (rank > best) {
      chosen = f;
      best = rank;
      tied = false;
    } else if (rank == best)
      tied = true;
  }
  return tied ? nullptr : chosen;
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

  void enclose(const string &name) {
    auto scope = scope_of(name);
    // A local class has a distinct internal scope for template identity,
    // but its associated namespace is still the enclosing namespace.
    if (unqualified(scope).starts_with(".__local."))
      scope = scope_of(scope);
    if (auto it = ctx.names.find(scope);
        it != ctx.names.end() && it->second->object()) {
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
    if (record->complete)
      for (auto base : record->bases)
        add(base->type);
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

Overloads Parser::argument_lookup(const string &name, const Args &args, Loc loc,
                                  const vector<Tokens> *explicit_list,
                                  Overloads initial, OverloadProbe *probe) {
  Associations associated{ctx, [&](Ty t) { complete_class(t, loc); }};
  for (auto e : args)
    associated.argument(e);
  for (auto &scope : associated.namespaces) {
    string path = scope.empty() ? name : scope + "::" + name;
    for (auto f : functions(path, args, loc, explicit_list, &associated.classes,
                            nullptr, nullptr, false, 0, probe))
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
