#include "front/match.hpp"
#include "front/reflection.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
namespace {
ir::Data storage(Ty t) {
  return {"", string(t->size(), 0), t->align(), true, true};
}
void encode(ir::Data &image, size_t at, uint64_t bits, int bytes) {
  for (int i = 0; i < bytes; ++i)
    image.bytes.at(at + i) = char(bits >> (8 * i));
}
bool same_type(Ty actual, Ty requested) {
  return actual->plain == requested->plain &&
         (!actual->is_const || requested->is_const) &&
         (!actual->is_volatile || requested->is_volatile);
}
} // namespace

uint64_t ReflectionStore::operation(ir::VM &vm, string_view name, Operands args,
                                    Loc loc) {
  using enum Entity;
  auto error = [&](string why) -> uint64_t {
    fail(loc, string(name) + ": " + std::move(why), "E.reflect.exception");
  };
  auto require = [&](size_t n) {
    if (args.size() != n)
      error("invalid argument count");
  };
  auto &ty = ctx.types;
  if (name == "literal") {
    require(1);
    auto [symbol, offset] = vm.symbol_at(args[0]);
    for (auto &d : ctx.strings)
      if (d.name == symbol && size_t(offset) < d.bytes.size())
        return true;
    return false;
  }
  auto &r = get(args[0], loc);
  auto reference = [&](Ty t, uint64_t p) {
    auto [symbol, offset] = vm.symbol_at(p);
    if (symbol.empty() || symbol.starts_with(".Lcf.str.") ||
        symbol.starts_with(".Lcf.meta.text."))
      return error("object must be a valid constant template argument");
    return object(t, std::move(symbol), offset, loc);
  };
  auto store = [&](Ty t, ir::Data image) {
    if (!structural(t))
      return error("expected a structural type");
    for (auto &fix : image.fixups) {
      if (fix.symbol.starts_with(".Lcf.str."))
        return error("constant argument designates a string literal");
      if (fix.symbol.starts_with(".Lcf.meta.text."))
        return error("constant argument designates reflection query text");
    }
    if (t->object()) {
      auto qualified = ty.qualify(t->plain, true);
      cf::front::Variable temp{"template parameter", qualified, loc,
                               Storage::Global};
      temp.constant = temp.inline_storage = true;
      temp.image = std::move(image);
      temp.image->readonly = temp.image->weak = true;
      temp.image->local = false;
      auto v = parameter_image(ctx, std::move(temp)).expression->var;
      vm.publish(*v->image);
      return object(qualified, v->symbol, 0, loc);
    }
    if (t->array()) {
      auto p = promote(vm, image, t->plain);
      return reference(ty.qualify(t->plain, true), p);
    }
    return value(t, std::move(image), loc);
  };
  auto read = [&](Ty t, uint64_t p) {
    if (!t || t->incomplete() || t->size() <= 0 ||
        uint64_t(t->size()) > vm.memory_limit)
      return error("invalid reflected object type");
    auto d = storage(t);
    auto mask = vm.snapshot(p, d);
    if (!mask)
      return error("constant argument refers to temporary or thread storage");
    if (t->scalar() &&
        !std::ranges::all_of(*mask, [](unsigned char x) { return x == 255; }))
      return error("indeterminate value");
    return store(t, std::move(d));
  };
  if (name == "reflect_function") {
    require(2);
    auto [symbol, offset] = vm.symbol_at(args[1]);
    for (auto &f : ctx.functions)
      if (!symbol.empty() && !offset && symbol == f.symbol)
        return function(&f);
    return error("expected a function");
  }
  if (name == "reflect_object" || name == "reflect" || name == "array") {
    if (!r.represents_type())
      return error("expected a type");
    auto t = r.type;
    if (name == "array") {
      require(4);
      auto n = args[2];
      if (n > INT_MAX || t->size() <= 0 ||
          n > vm.memory_limit / size_t(t->size()))
        return error("invalid array extent");
      if (!n) {
        auto &empty = get(args[3], loc);
        if (!empty.represents_type() || !empty.type->object() ||
            empty.type->incomplete())
          return error("expected an empty array specialization");
        return store(empty.type, storage(empty.type));
      }
      t = ty.array(t, int(n), loc);
    } else
      require(2);
    if (name == "reflect_object")
      return reference(t, args[1]);
    return read(t, args[1]);
  }
  auto address_of = [&]() -> uint64_t {
    if (r.kind == Object)
      return vm.address(r.name) + r.index;
    if (r.kind == Variable && r.var->storage != Storage::Global) {
      if (auto p = vm.local_address(args[0]))
        return p;
      return error("reflected variable is outside its lifetime");
    }
    if (r.kind != Variable || r.var->storage != Storage::Global ||
        r.var->thread_storage)
      return error("expected a variable with static storage");
    if (!r.type->ref())
      return vm.address(r.var->symbol);
    auto &image = r.var->image;
    if (!image || image->fixups.size() != 1)
      return error("reference has no constant binding");
    auto &fix = image->fixups.front();
    return vm.address(fix.symbol) + fix.addend;
  };
  auto t = r.type;
  if (t && t->ref())
    t = t->elem;
  if (name == "object_of") {
    require(1);
    if (r.kind == Object)
      return args[0];
    return reference(t, address_of());
  }
  if (name == "constant_of") {
    require(1);
    if (r.kind == Entity::Function || r.kind == Value)
      return args[0];
    if (r.kind == Enumerator)
      return constant(r.var->folded);
    if (r.kind == Variable && r.var->storage == Storage::Local &&
        r.var->constant && (!r.fn || !r.fn->body) && !vm.local_address(args[0]))
      return constant(ctx.use(r.var, loc));
    if (r.kind == Annotation)
      return r.index;
    return read(t, address_of());
  }
  require(2);
  auto &requested = get(args[1], loc);
  if (!requested.represents_type())
    return error("expected an extraction type");
  auto dest = requested.type;
  if (r.kind == Annotation && !dest->ref()) {
    const uint64_t target[] = {r.index, args[1]};
    return operation(vm, name, target, loc);
  }
  if (dest->ref()) {
    if (!t || !same_type(t, dest->elem))
      return error("incompatible reference type");
    return address_of();
  }
  if (!t || dest->incomplete() || dest->size() <= 0 ||
      uint64_t(dest->size()) > vm.memory_limit)
    return error("invalid extraction type");
  if (r.kind == Field) {
    if (!dest->member() || dest->record != r.owner ||
        !same_type(t, dest->elem) || r.var->is_bit_field() || r.type->ref())
      return error("incompatible pointer to data member");
    auto d = storage(dest);
    auto delta = r.owner->is_union ? std::ranges::find(r.owner->fields, r.var) -
                                         r.owner->fields.begin()
                                   : r.var->offset;
    encode(d, 0, member_bias + delta, 8);
    return promote(vm, d, dest);
  }
  if (r.kind == Entity::Function) {
    auto f = r.fn;
    bool member = f->implicit_object();
    if ((member ? !dest->member_function() || dest->record != r.owner
                : !dest->ptr()) ||
        (dest->elem != t &&
         (!t->no_throw ||
          ty.signature(t, t->function_const, t->function_volatile,
                       t->function_ref, false) != dest->elem)))
      return error("incompatible function pointer");
    auto d = storage(dest);
    if (f->is_virtual)
      encode(d, 12, f->vslot + 1, 4);
    else
      d.fixups.push_back({0, f->symbol});
    return promote(vm, d, dest);
  }
  if (t->array() && dest->ptr() && same_type(t->elem, dest->elem) &&
      (r.kind == Object || r.kind == Variable)) {
    auto [symbol, offset] = vm.symbol_at(address_of());
    auto d = storage(dest);
    d.fixups.push_back({0, symbol, offset});
    return promote(vm, d, dest);
  }
  if (t->plain != dest->plain &&
      !(t->ptr() && dest->ptr() && same_type(t->elem, dest->elem)))
    return error("incompatible value type");
  if (r.kind == Object || r.kind == Variable)
    return address_of();
  if (r.kind == Value)
    return promote(vm, *r.image, t);
  if (r.kind == Enumerator) {
    auto d = storage(t);
    encode(d, 0, r.var->folded->bits, t->size());
    return promote(vm, d, t);
  }
  return error("expected an object, value or function");
}
} // namespace cf::front
