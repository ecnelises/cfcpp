#include "front/reflection.hpp"
#include "front/match.hpp"
#include "ir/vm.hpp"
#include <algorithm>

namespace cf::front {
ReflectionStore &reflections(Context &ctx) {
  if (!ctx.reflections)
    ctx.reflections = std::make_shared<ReflectionStore>(ctx);
  return *ctx.reflections;
}
const Reflection &ReflectionStore::get(uint64_t id, const Loc &loc) const {
  if (id >= entries.size())
    fail(loc, "invalid reflection value", "E.reflect.invalid");
  return entries[id];
}
uint64_t ReflectionStore::intern(Reflection r) {
  if (r.key.empty())
    r.key = r.name;
  r.key = to_string(int(r.kind)) + ":" + r.key;
  auto [it, inserted] = indices.try_emplace(r.key, entries.size());
  if (inserted)
    entries.push_back(std::move(r));
  return it->second;
}
uint64_t ReflectionStore::type(Ty t) {
  if (!t)
    return 0;
  Reflection r{Entity::Type, t->name, t};
  if (t->object()) {
    r.loc = t->record->loc;
    r.owner = t->record->enclosing;
    r.fn = t->record->enclosing_function;
  } else if (t->k == K::Enum) {
    if (auto it = enum_locations.find(t->plain); it != enum_locations.end()) {
      r.loc = it->second.first;
      r.fn = it->second.second;
      if (auto end = r.name.find(".__local."); end != string::npos) {
        r.key = r.name;
        r.name.resize(end);
      }
    }
  }
  // Qualified and derived types of distinct local classes can have
  // identical diagnostic spellings. Use declaration identity for ties.
  if (auto it = indices.find(to_string(int(r.kind)) + ":" + r.name);
      r.key.empty() && it != indices.end() && entries[it->second].type != t)
    r.key = r.name + ":" +
            to_string(std::ranges::find_if(ctx.types.pool,
                                           [t](auto &u) { return &u == t; }) -
                      ctx.types.pool.begin());
  return intern(std::move(r));
}
uint64_t ReflectionStore::named_alias(const string &name, Ty t) {
  const string *path = &name;
  if (ctx.modules) {
    auto &declarations = ctx.modules->type_declarations;
    if (auto found = declarations.find(name); found != declarations.end())
      path = &found->second;
  }
  auto where = locations.find(*path);
  return where == locations.end() ? 0 : alias(*path, t, where->second);
}
uint64_t ReflectionStore::alias(string name, Ty t, Loc loc,
                                const Template *pattern) {
  Reflection r{Entity::Alias, std::move(name), t, std::move(loc)};
  r.target = type(t);
  r.pattern = pattern;
  if (auto it = ctx.type_access.find(r.name); it != ctx.type_access.end())
    r.owner = it->second.first;
  return intern(std::move(r));
}
uint64_t ReflectionStore::local_alias(string name, uint64_t target, Loc loc,
                                      Function *fn) {
  auto &entity = get(target, loc);
  auto kind =
      entity.kind == Entity::Namespace ? Entity::NamespaceAlias : Entity::Alias;
  Reflection r{kind, std::move(name), entity.type, std::move(loc)};
  r.target = target;
  r.fn = fn;
  r.key = fn->symbol + ":" + r.name + ":" + r.loc.str();
  return intern(std::move(r));
}
uint64_t ReflectionStore::space(string name) {
  // [basic.namespace] A module attachment does not give the namespace
  // itself another identity. Keep declaration locations in provider scope.
  Reflection r{Entity::Namespace,
               ctx.modules ? string(ModuleVisibility::relative(name)) : name};
  if (auto it = locations.find(r.name); it != locations.end())
    r.loc = it->second;
  return intern(std::move(r));
}
uint64_t ReflectionStore::namespace_alias(string name, string target) {
  Reflection r{Entity::NamespaceAlias, std::move(name)};
  r.target = space(std::move(target));
  if (auto it = locations.find(r.name); it != locations.end())
    r.loc = it->second;
  return intern(std::move(r));
}
uint64_t ReflectionStore::function(Function *f) {
  if (!f)
    return 0;
  auto t = f->type(ctx.types);
  if (f->implicit_object())
    t = ctx.types.signature(t, f->is_const, f->is_volatile, f->ref_qualifier,
                            f->no_throw);
  Reflection r{Entity::Function, f->name, t, f->loc};
  r.fn = f;
  r.pattern = f->pattern;
  r.owner = f->owner;
  r.key = f->symbol.empty() ? f->name + ":" + t->name : f->symbol;
  return intern(std::move(r));
}
uint64_t ReflectionStore::pattern(const Template *t) {
  if (!t)
    return 0;
  Reflection r{Entity::Template, t->name, nullptr, t->loc};
  r.pattern = t;
  r.owner = t->owner;
  if (t->kind() == TemplateKind::Function) {
    // The body changes when a forward declaration is completed and can
    // be identical for overloads with different template-head constraints.
    // Use the same normalized signature as the specialization key.
    auto signature = template_identity(*t);
    r.key = t->name + ":" +
            (signature ? *signature
                       : render(t->constraint) + ":" + render(t->body));
    if (t->friend_class)
      r.key += "@" + t->friend_class->name;
  }
  return intern(std::move(r));
}
uint64_t ReflectionStore::variable(Variable *v, Function *fn) {
  if (!v)
    return 0;
  Reflection r{Entity::Variable, v->name, v->type, v->loc};
  r.var = v;
  r.owner = v->owner;
  if (v->storage == Storage::Enumerator) {
    r.kind = Entity::Enumerator;
    r.name = v->type->name + "::" + v->name;
  } else if (v->storage == Storage::Field) {
    r.kind = v->is_base ? Entity::Base : Entity::Field;
    if (r.owner)
      r.name = r.owner->name + "::" + (v->is_base ? v->type->name : v->name);
    // Several declarations can share a spelling or even come from
    // the same member description. Identify them by declaration order.
    if (!v->is_base && v->declared_at &&
        (v->name.empty() || v->name == "_"))
      r.key = r.name + ":member:" + to_string(v->declared_at);
    else if (v->name.empty())
      r.key = r.name + ":" + v->loc.str();
  } else {
    if (v->binding)
      r.kind = Entity::Binding;
    if (v->storage == Storage::Local || v->storage == Storage::Parameter ||
        v->block_static) {
      if (fn)
        locals.try_emplace(v, fn);
      r.fn = locals[v];
      // Instantiations of an expansion may declare distinct variables
      // with the same name and source location.
      r.key = (r.fn ? r.fn->symbol : "") + ":" + v->name + ":" + v->loc.str();
      auto found = indices.find(to_string(int(r.kind)) + ":" + r.key);
      if (found != indices.end() && entries[found->second].var != v)
        r.key +=
            ":" +
            to_string(std::ranges::find_if(ctx.variables,
                                           [v](auto &w) { return &w == v; }) -
                      ctx.variables.begin());
    } else if (!v->symbol.empty())
      r.key = v->symbol;
  }
  return intern(std::move(r));
}
uint64_t ReflectionStore::parameter(uint64_t parent, size_t index) {
  auto &source = get(parent, {});
  Reflection r{Entity::Parameter};
  r.target = parent;
  r.index = index;
  r.key = source.key + ":" + to_string(index);
  if (source.kind == Entity::Function) {
    r.fn = source.fn;
    r.var = r.fn->params.at(index);
    r.name = r.var->name;
    r.loc = r.var->loc;
    r.type = r.var->type;
  } else
    r.type = source.type->params.at(index);
  auto id = intern(std::move(r));
  // A definition can replace the parameter names and variable objects
  // recorded at a previous declaration without changing parameter identity.
  if (source.kind == Entity::Function) {
    auto &current = entries[id];
    auto v = source.fn->params.at(index);
    current.var = v;
    current.name = v->name;
    current.type = v->type;
    current.loc = v->loc;
  }
  return id;
}
uint64_t ReflectionStore::parent(const Reflection &r) {
  if (r.kind == Entity::Parameter || r.kind == Entity::Annotation)
    return r.target;
  if (r.kind == Entity::Enumerator)
    return type(r.type);
  if (r.kind == Entity::Null || r.kind == Entity::Object ||
      r.kind == Entity::Value || r.kind == Entity::MemberSpec ||
      (r.kind == Entity::Namespace && r.name.empty()))
    return 0;
  if (r.kind == Entity::Type &&
      ((!r.type->object() && r.type->k != K::Enum) || r.type != r.type->plain))
    return 0;
  if (r.fn && r.kind != Entity::Function)
    return function(r.fn);
  if (r.owner)
    return type(r.owner->type);
  auto path = scope_of(r.name);
  if (auto it = ctx.names.find(path); it != ctx.names.end())
    return type(it->second);
  return space(path);
}
namespace {
uint64_t scalar_bits(const ir::Data &data) {
  uint64_t bits = 0;
  for (size_t i = std::min(size_t(8), data.bytes.size()); i--;)
    bits = bits * 256 + uint8_t(data.bytes[i]);
  return bits;
}
string image_key(const ir::Data &d) {
  string key = hex_bytes(d.bytes);
  for (auto &fix : d.fixups) {
    key += "_p" + to_string(fix.offset) + "_" + hex_bytes(fix.symbol) + "_" +
           to_string(fix.addend);
    if (!fix.erased_type.empty())
      key += "_v" + hex_bytes(fix.erased_type);
    for (auto &step : fix.path)
      key += "_u" + to_string(step.offset) + "_" + to_string(step.index);
  }
  for (auto &member : d.active)
    key += "_u" + to_string(member.offset) + "_" + to_string(member.index);
  return key;
}
} // namespace
uint64_t ReflectionStore::value(Ty t, ir::Data d, Loc loc) {
  t = t->plain;
  Reflection r{Entity::Value, {}, t, std::move(loc)};
  // A reflected reflection contains a translation-local VM handle.
  // Use the entity it denotes for linkage and cross-unit comparisons.
  r.key = t->name + ":";
  if (t->k == K::Info)
    r.key += get(scalar_bits(d), r.loc).key;
  else
    r.key += image_key(d);
  r.image = std::move(d);
  return intern(std::move(r));
}
uint64_t ReflectionStore::constant(Expr e) {
  if (e->type->object()) {
    auto value = template_value(ctx, e).expression;
    return object(value->type, value->var->symbol, 0, e->loc);
  }
  Variable v{"reflected value", e->type, e->loc, Storage::Global};
  v.init = e;
  v.constant = true;
  static_initialize(ctx, v, true);
  return value(e->type, std::move(*v.image), e->loc);
}
uint64_t ReflectionStore::object(Ty t, string symbol, int64_t displacement,
                                 Loc loc) {
  Reflection r{Entity::Object, std::move(symbol), t, std::move(loc)};
  r.key = r.name + ":" + to_string(displacement) + ":" + t->name;
  r.index = displacement;
  return intern(std::move(r));
}
uint64_t ReflectionStore::promote(ir::VM &vm, const ir::Data &image, Ty t,
                                  bool text) {
  // String views from reflection queries do not designate template
  // parameter objects, even when their bytes match a promoted array.
  auto &symbol =
      static_data[(text ? "text:" : "") + t->name + ":" + image_key(image)];
  if (symbol.empty()) {
    symbol =
        (text ? ".Lcf.meta.text." : ".Lcf.meta.") + to_string(ctx.unique++);
    auto v =
        ctx.variable(symbol, ctx.types.qualify(t, true), {}, Storage::Global);
    v->symbol = symbol;
    v->constant = v->is_static = true;
    v->image = image;
    v->image->local = v->image->readonly = true;
    v->image->name = symbol;
  }
  auto data = image;
  data.name = symbol;
  data.local = data.readonly = true;
  return vm.publish(data);
}
Expr ReflectionStore::expression(const Reflection &r, Loc loc) {
  if (r.kind == Entity::Enumerator)
    return ctx.literal(loc, r.type, r.var->folded->bits);
  if (r.kind == Entity::Object) {
    auto a =
        ctx.make(N::ConstantAddress, loc, ctx.types.ptr(r.type), {}, r.name);
    a->bits = r.index;
    auto e = ctx.make(N::Deref, loc, r.type, {a}, "*");
    e->lvalue = true;
    return e;
  }
  if (r.kind != Entity::Value || !r.image)
    fail(loc, "reflection does not designate a value", "E.splice.expression");
  auto &data = *r.image;
  if (r.type->scalar() && !r.type->member_function() && data.fixups.empty())
    return ctx.literal(loc, r.type, scalar_bits(data));
  auto v = ctx.variable("<reflected value>", r.type, loc, Storage::Global);
  v->constant = v->is_static = true;
  v->image = data;
  v->image->name = v->symbol = ".Lcf.value." + to_string(ctx.unique++);
  v->image->local = v->image->readonly = true;
  auto e = ctx.use(v, loc);
  e->lvalue = false;
  return e;
}
} // namespace cf::front
