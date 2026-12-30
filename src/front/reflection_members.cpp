#include "front/immediate.hpp"
#include "front/lower.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include "ir/vm.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [class.access.base] Access through one path suffices. A using-declaration
// can change lookup but is ignored by [meta.reflection.access.queries].
bool accessible_base(Record *derived, Record *base, Record *scope,
                     Function *function) {
  if (derived == base)
    return true;
  for (auto edge : derived->bases)
    if (derived->permits(edge->access, scope, function) &&
        accessible_base(edge->type->record, base, scope, function))
      return true;
  return false;
}
} // namespace

bool ReflectionStore::accessible(const Reflection &r, uint64_t context, Loc loc,
                                 uint64_t via) {
  Record *declaring = r.owner;
  Access access = Access::Public;
  if (r.var)
    access = r.var->access;
  else if (r.kind == Entity::Function)
    access = r.fn->access;
  else if (r.pattern)
    access = r.pattern->access;
  else if (auto it = ctx.type_access.find(r.name);
           it != ctx.type_access.end()) {
    declaring = it->second.first;
    access = it->second.second;
  }
  if (!declaring)
    return true;
  if (!declaring->complete && r.kind != Entity::Base)
    fail(loc, "member of an incomplete class", "E.reflect.exception");
  auto designator = declaring;
  if (via) {
    auto &target = get(via, loc);
    if (!target.represents_type() || !target.type->object() ||
        !target.type->record->complete)
      fail(loc, "expected a designating class", "E.reflect.exception");
    designator = target.type->record;
    if (designator->offset_to(declaring, false) == -1)
      return false;
  }
  if (!context)
    return true;
  auto &scope = get(context, loc);
  auto f = scope.kind == Entity::Function ? scope.fn : nullptr;
  auto host = f ? f->owner
              : scope.represents_type() && scope.type->object()
                  ? scope.type->record
                  : nullptr;
  if (r.kind == Entity::Base)
    return accessible_base(designator, r.type->record, host, f);
  bool object = r.kind == Entity::Field ||
                (r.kind == Entity::Function && !r.fn->is_static);
  return accessible_base(designator, declaring, host, f) &&
         declaring->permits(access, host, f, object ? designator : nullptr);
}

// The frontend normally selects implicit operations directly. Reflect
// them as declarations after the explicitly declared members without
// inserting extra overloads into ordinary name lookup.
const Handles &ReflectionStore::implicit_members(Record *r) {
  auto [it, fresh] = implicit.try_emplace(r);
  auto &result = it->second;
  if (!fresh || r->lambda)
    return result;
  auto &ty = ctx.types;
  auto t = r->type;
  bool dtor = false;
  bool copy_ctor = false, move_ctor = false, copy_assign = false,
       move_assign = false;
  for (auto f : r->methods) {
    dtor |= f->dtor;
    if (transfer_member(*f)) {
      bool move = f->non_object_parameters().front()->type->k == K::RRef;
      (f->ctor ? (move ? move_ctor : copy_ctor)
               : (move ? move_assign : copy_assign)) = true;
    }
  }
  auto add = [&](bool construct, bool destroy, Ty parameter, bool deleted,
                 bool no_throw) {
    auto &f = implicit_functions.emplace_back();
    f.loc = {"<implicit>"};
    f.owner = r;
    f.name = r->name + "::" +
             (construct ? unqualified(r->name)
              : destroy ? "~" + unqualified(r->name)
                        : "operator=");
    f.ctor = construct;
    f.dtor = destroy;
    f.defaulted = true;
    f.no_throw = no_throw;
    f.is_deleted = deleted;
    f.is_virtual = destroy && r->virtual_destructor;
    f.result = construct || destroy ? ty[K::Void] : ty.ref(t);
    if (parameter)
      f.params.push_back(
          ctx.variable("", parameter, f.loc, Storage::Parameter));
    check_immediate_signature(ctx, f);
    f.symbol = ctx.mangle(f);
    implicit_set.insert(&f);
    result.push_back(function(&f));
  };
  if (r->default_form == DefaultConstructor::Implicit) {
    if (r->pending_default) {
      Parser p(ctx, {});
      p.complete_default(*r);
    }
    add(true, false, nullptr, r->default_ctor.deleted,
        r->default_ctor.no_throw);
  }
  bool allow_move =
      !(copy_ctor || move_ctor || copy_assign || move_assign || dtor);
  for (bool assign : {false, true}) {
    for (bool move : {false, true}) {
      if (move ? !allow_move : (assign ? copy_assign : copy_ctor))
        continue;
      bool is_const = !move && r->accepts_const_copy(assign);
      auto plan = declared_transfer(t, assign, move, is_const);
      auto param = ty.ref(ty.qualify(t, is_const), move);
      add(!assign, false, param,
          plan.deleted || (!move && (move_ctor || move_assign)), plan.no_throw);
    }
  }
  if (!dtor)
    add(false, true, nullptr, r->destructor.deleted, r->destructor.no_throw);
  return result;
}

Handles ReflectionStore::list(const EvaluationContext &evaluation,
                              string_view name, uint64_t id, uint64_t context,
                              Loc loc, uint64_t via) {
  using enum Entity;
  const auto &r = get(id, loc);
  auto t = r.type;
  Handles result;
  auto expected = [&](string what) {
    fail(loc, string(name) + " requires " + what, "E.reflect.exception");
  };
  if (name == "annotations_of" || name == "annotations_of_with_type") {
    if (!r.represents_type() && r.kind != Variable && r.kind != Function &&
        r.kind != Parameter && r.kind != Namespace && r.kind != Enumerator &&
        r.kind != Base && r.kind != Field)
      expected("an annotatable declaration");
    Parser p(ctx, {});
    if (r.kind == Type && t->object() && !evaluation.staged(t) &&
        ctx.pending_classes.contains(t))
      p.complete_class(t, loc);
    auto remove_const = [&](Ty t) {
      return ctx.types.qualify(t->plain, false, t->is_volatile);
    };
    Ty filter = nullptr;
    if (name == "annotations_of_with_type") {
      const auto &u = get(context, loc);
      if (!u.represents_type())
        expected("a type filter");
      filter = remove_const(u.type);
      if (evaluation.staged(filter))
        expected("a complete type filter");
      p.complete_class(filter, loc);
      if (filter->incomplete() && filter->k != K::Fn)
        expected("a complete type filter");
    }
    if (auto it = annotations.find(id); it != annotations.end())
      for (auto a : it->second)
        if (!filter || remove_const(get(a, loc).type) == filter)
          result.push_back(a);
    return result;
  }
  if (name == "parameters_of") {
    if (r.kind == Function)
      for (size_t i = 0; i < r.fn->params.size(); ++i)
        result.push_back(parameter(id, i));
    else if (r.represents_type() && t->k == K::Fn) {
      for (auto p : t->params)
        result.push_back(type(p));
    } else
      expected("a function or function type");
    return result;
  }
  if (name == "template_arguments_of") {
    const TemplateInstance *instance = nullptr;
    if (auto it = arguments.find(id); it != arguments.end())
      instance = &it->second;
    else if (auto it = ctx.instances.find(t);
             r.kind == Type && it != ctx.instances.end())
      instance = &it->second;
    if (!instance)
      expected("a template specialization");
    for (auto &argument : instance->args) {
      if (argument.value && argument.type && argument.type->ref()) {
        // [meta.reflection.queries] A reference denotes its referent, even
        // for mutable storage. Loading its value loses subobject identity.
        Parser p(ctx, {});
        auto address = try_constant(ctx, p.address(argument.value, loc), true);
        if (!address || address->address.empty())
          expected("a reference to a static object or function");
        auto target = argument.type->elem;
        if (target->k == K::Fn) {
          auto found = std::ranges::find_if(ctx.functions, [&](auto &fn) {
            return fn.symbol == address->address;
          });
          if (found == ctx.functions.end() || address->offset)
            expected("a reference to a function");
          result.push_back(function(&*found));
        } else
          result.push_back(
              object(target, address->address, address->offset, loc));
      } else if (argument.value)
        result.push_back(constant(argument.value));
      else if (argument.type && argument.type->deduction)
        result.push_back(pattern(argument.type->deduction));
      else
        result.push_back(type(argument.type));
    }
    return result;
  }
  if (name == "enumerators_of") {
    if (!r.represents_type() || !ctx.enumerators.contains(t->plain))
      expected("an enumeration definition");
    for (auto v : ctx.enumerators.at(t->plain))
      result.push_back(variable(v));
    return result;
  }
  if (r.kind == NamespaceAlias || r.kind == Alias)
    return list(evaluation, name, r.target, context, loc, via);
  bool space_members = r.kind == Namespace && name == "members_of";
  Parser p(ctx, {});
  if (!space_members) {
    if (!r.represents_type() || !t->object())
      expected("a class type");
    if (evaluation.staged(t))
      expected("a complete class");
    p.complete_class(t, loc);
    if (!t->record->complete)
      expected("a complete class");
  }
  auto record = space_members ? nullptr : t->record;
  auto accept = [&](uint64_t item) {
    if (accessible(get(item, loc), context, loc, via))
      result.push_back(item);
  };
  if (name == "bases_of" || name == "subobjects_of") {
    for (auto base : record->bases)
      accept(variable(base));
    if (name == "bases_of")
      return result;
  }
  if (name == "nonstatic_data_members_of" || name == "subobjects_of") {
    for (auto field : record->fields)
      if (!field->is_base && !field->name.empty())
        accept(variable(field));
    return result;
  }

  if (name != "members_of" && name != "static_data_members_of")
    expected("a supported member query");

  // A class carries declaration ordinals across its field, type and
  // function tables. Namespace members use source locations for a
  // reproducible order independent of hash table traversal.
  const auto &path = record ? record->name : r.name;
  // [meta.reflection.member.queries] Iterate bindings in the evaluating
  // module and the global module. Only after selecting a binding may we
  // remove the provider prefix to check the declaring namespace. Scanning
  // every provider's declarations would expose non-exported members.
  if (space_members)
    p.ns = evaluation.module;
  auto lookup = p.semantic_context();
  auto local = !space_members || evaluation.module.empty() ? path
               : path.empty()                              ? evaluation.module
                              : evaluation.module + "::" + path;
  auto belongs = [&](const string &key) {
    auto scope = scope_of(key);
    return (scope == path || scope == local) && !lookup.hidden_header_name(key);
  };
  auto logical = [&](string_view key) {
    return ctx.modules ? ModuleVisibility::relative(key) : key;
  };
  vector<std::pair<size_t, uint64_t>> members;
  std::unordered_set<uint64_t> seen;
  auto append = [&](size_t order, uint64_t item) {
    if (seen.insert(item).second &&
        accessible(get(item, loc), context, loc, via))
      members.emplace_back(order, item);
  };
  for (auto &[key, v] : ctx.globals) {
    if (v->owner != record || v->storage != Storage::Global ||
        v->block_static || v->binding || v->type->placeholder() ||
        !belongs(key) || logical(v->name) != logical(key) ||
        unqualified(key).contains('<'))
      continue;
    append(v->declared_at, variable(v));
  }
  if (name == "members_of") {
    if (record && !record->lambda) {
      for (auto v : record->fields)
        if (!v->is_base)
          append(v->declared_at, variable(v));
      for (auto &[index, v] : record->padding)
        append(v->declared_at, variable(v));
    }
    auto consider = [&](cf::front::Function *f) {
      if (f->owner != record || f->function_template || f->block_only ||
          !f->hidden_in.empty() || f->result->placeholder() ||
          (record ? scope_of(f->name) != path
                  : logical(scope_of(f->name)) != path) ||
          !p.eligible(f))
        return;
      if (record && record->lambda && !f->name.ends_with("::operator()"))
        return;
      append(f->declared_at, function(f));
    };
    if (record) {
      for (auto f : record->methods)
        consider(f);
    } else {
      Overloads ordinary;
      for (auto &[key, set] : ctx.overloads)
        if (belongs(key))
          ordinary.insert(ordinary.end(), set.begin(), set.end());
      for (auto f : ordinary)
        consider(f);
      for (auto &n : ctx.namespaces)
        if (!logical(n).empty() && belongs(n))
          append(0, space(n));
      for (auto &[n, target] : ctx.namespace_alias)
        if (belongs(n))
          append(0, namespace_alias(n, target));
    }
    for (auto &[key, entries] : ctx.generic) {
      if (!belongs(key))
        continue;
      for (auto pattern : entries)
        if (pattern->owner == record && !pattern->partial && !pattern->guide &&
            !pattern->hidden_friend() && logical(pattern->name) == logical(key))
          append(pattern->declared_at, this->pattern(pattern));
    }
    for (auto &[key, member] : ctx.names) {
      if (!belongs(key) || unqualified(key).contains('<') ||
          logical(key).starts_with("__cf") ||
          ctx.declarations.using_names.contains(key))
        continue;
      auto order = record && record->declared_types.contains(key)
                       ? record->declared_types.at(key)
                       : 0;
      if (auto handle = named_alias(key, member))
        append(order, handle);
      else if (logical(key) == logical(member->name) &&
               (member->k == K::Enum ||
                (member->object() && !member->record->lambda)))
        append(order, type(member));
    }
  }
  std::ranges::stable_sort(members, [&](auto a, auto b) {
    auto &x = get(a.second, loc), &y = get(b.second, loc);
    if (record && a.first != b.first)
      return a.first < b.first;
    return std::tie(x.loc.file, x.loc.line, x.loc.column, x.key) <
           std::tie(y.loc.file, y.loc.line, y.loc.column, y.key);
  });
  for (auto [index, id] : members)
    result.push_back(id);
  if (record && name == "members_of")
    for (auto item : implicit_members(record))
      accept(item);
  return result;
}

Function *ReflectionStore::materialized_implicit(const Function *f) const {
  auto it = implicit_materialized.find(f);
  return it != implicit_materialized.end() ? it->second : nullptr;
}

void ReflectionStore::publish_function(ir::VM &vm, Function &root) {
  if (!root.body)
    return;
  ir::Module scratch;
  scratch.target = {Target::VM, Target::Virtual};
  scratch.dialect = ctx.opt.dialect;
  std::unordered_map<string_view, Function *> available;
  for (auto &fn : ctx.functions)
    if (fn.body || !fn.symbol.starts_with("__cf_meta_"))
      available.emplace(fn.symbol, &fn);
  vector<Function *> pending{&root};
  available.erase(root.symbol);
  size_t next_function = 0;
  for (;;) {
    while (!pending.empty()) {
      auto *fn = pending.back();
      pending.pop_back();
      Lower(ctx, scratch, true).function(*fn);
      if ((fn->ctor || fn->dtor) && !fn->owner->virtual_bases.empty())
        Lower(ctx, scratch, true).function(*fn, true);
    }
    while (next_function < scratch.functions.size()) {
      for (auto &inst : scratch.functions[next_function++].code) {
        if (inst.symbol.empty())
          continue;
        auto key = string_view(inst.symbol);
        if (key.ends_with(".base"))
          key.remove_suffix(5);
        auto it = available.find(key);
        if (it != available.end()) {
          pending.push_back(it->second);
          available.erase(it);
        }
      }
    }
    if (pending.empty())
      break;
  }
  scratch.verify();
  std::unordered_set<string_view> needed_data;
  for (auto &lf : scratch.functions)
    for (auto &inst : lf.code)
      if (!inst.symbol.empty())
        needed_data.insert(inst.symbol);
  for (auto &d : scratch.data)
    if (d.readonly && !d.thread_storage && !d.name.empty())
      vm.publish(d);
  for (auto &s : ctx.strings)
    if (s.readonly && !s.name.empty() && needed_data.contains(s.name))
      vm.publish(s);
  std::unordered_set<const Variable *> seen_vars;
  auto publish_var_image = [&](auto &&self, const Variable *v) -> void {
    if (!v || !v->image || v->image->name.empty() || !v->image->readonly ||
        v->image->thread_storage || !seen_vars.insert(v).second)
      return;
    for (auto &fix : v->image->fixups) {
      if (fix.symbol.empty())
        continue;
      for (auto &s : ctx.strings)
        if (s.name == fix.symbol && s.readonly) {
          vm.publish(s);
          break;
        }
      for (auto &[name, g] : ctx.globals)
        if (g && g->symbol == fix.symbol) {
          self(self, g);
          break;
        }
    }
    vm.publish(*v->image);
  };
  for (auto &[name, g] : ctx.globals)
    if (g && needed_data.contains(g->symbol))
      publish_var_image(publish_var_image, g);
  for (auto &lf : scratch.functions)
    vm.publish(std::move(lf));
}

Function *ReflectionStore::materialize_implicit(Function *f, ir::VM *vm) {
  if (!f || !implicit_set.contains(f))
    return f;
  if (f->is_deleted || f->ctor || f->dtor || !transfer_member(*f))
    return f;
  auto [it, fresh] = implicit_materialized.try_emplace(f, nullptr);
  if (fresh) {
    auto &out = ctx.functions.emplace_back(*f);
    out.self = ctx.variable("this", ctx.types.ptr(f->owner->type), f->loc,
                            Storage::Parameter);
    out.body = ctx.make(N::Block, f->loc, nullptr, {});
    out.defined = true;
    out.inline_decl = true;
    out.weak = true;
    out.constant = true;
    it->second = &out;
  }
  Function *mat = it->second;
  if (vm)
    publish_function(*vm, *mat);
  return mat;
}
} // namespace cf::front
