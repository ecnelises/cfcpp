#include "front/parser.hpp"
#include <algorithm>
#include <functional>

namespace cf::front {
bool Parser::visible_template(const string &path) const {
  auto it = ctx.generic.find(path);
  return it != ctx.generic.end() &&
         std::ranges::any_of(it->second, [&](auto def) {
           return !def->friend_class && !later_member(def);
         });
}

Overloads Parser::visible_functions(const string &path) const {
  Overloads result;
  if (auto it = ctx.overloads.find(path); it != ctx.overloads.end())
    for (auto function : it->second)
      if (!later_member(function) && !function->block_only &&
          function->hidden_in.empty())
        result.push_back(function);
  return result;
}

Overloads Parser::functions(const string &name, const Args &args, Loc loc,
                            const vector<Tokens> *explicit_list,
                            const AssociatedClasses *associated, Expr object,
                            Ty address_target) {
  // 'name' is the canonical spelling selected during lookup. Looking up
  // that spelling again from the call site could find an unrelated member.
  bool generic = ctx.generic.contains(name);
  bool foreign =
      associated && (foreign_module(name) || hidden_header_name(name));
  Overloads result;
  if (auto it = ctx.overloads.find(name); it != ctx.overloads.end()) {
    for (auto f : it->second) {
      if (later_member(f) || f->block_only || explicit_list ||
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
    auto selected =
        specialize(name, explicit_list ? *explicit_list : vector<Tokens>{},
                   args, loc, associated, object, address_target);
    result.insert(result.end(), selected.begin(), selected.end());
  }
  if (!args.empty() && !ctx.inheriting.empty()) {
    if (auto it = ctx.inheriting.find(name); it != ctx.inheriting.end())
      inherited_candidates(result, *it->second, args, loc);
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
  auto set = block_calls.contains(e) ? block_calls.at(e)
                                     : functions(e->text, args, e->loc, list,
                                                 nullptr, nullptr, target);
  if (auto extra = additional_sets.find(e); extra != additional_sets.end())
    for (auto &path : extra->second) {
      auto more = functions(path, args, e->loc, list, nullptr, nullptr, target);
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
                                  Overloads initial) {
  Associations associated{ctx, [&](Ty t) { complete_class(t, loc); }};
  for (auto e : args)
    associated.argument(e);
  for (auto &scope : associated.namespaces) {
    string path = scope.empty() ? name : scope + "::" + name;
    for (auto f :
         functions(path, args, loc, explicit_list, &associated.classes))
      if (std::ranges::find(initial, f) == initial.end())
        initial.push_back(f);
  }
  return initial;
}

Overloads Parser::free_operators(const string &name, const Args &args,
                                 Loc loc) {
  Overloads ordinary;
  for (auto &path : paths(name)) {
    if (auto it = ctx.names.find(scope_of(path));
        it != ctx.names.end() && it->second->object())
      continue;
    if (!visible_template(path) && visible_functions(path).empty())
      continue;
    ordinary = functions(path, args, loc);
    break;
  }
  return argument_lookup(name, args, loc, nullptr, std::move(ordinary));
}
} // namespace cf::front
