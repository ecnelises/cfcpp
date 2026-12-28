#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/reference.hpp"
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
bool fn_ptr_convertible(TypeSystem &ty, Ty from_fn, Ty to_fn) {
  if (from_fn == to_fn)
    return true;
  if (from_fn->k == K::Fn && to_fn->k == K::Fn && from_fn->no_throw &&
      !to_fn->no_throw)
    return ty.signature(from_fn, from_fn->function_const,
                        from_fn->function_volatile, from_fn->function_ref,
                        false) == to_fn;
  return false;
}
bool ptr_convertible(TypeSystem &ty, Ty from, Ty to) {
  if (from->ptr() && to->ptr() && from->elem->k == K::Fn &&
      to->elem->k == K::Fn)
    return fn_ptr_convertible(ty, from->elem, to->elem);
  if (from->ptr() && to->ptr() && to->elem->k == K::Void &&
      from->elem->k != K::Fn && includes_cv(to->elem, from->elem))
    return true;
  if (from->ptr() && to->ptr())
    return qualification_conversion(from->elem, to->elem);
  return qualification_conversion(from, to);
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
  std::unordered_set<const cf::front::Variable *> seen_vars;
  auto ensure_symbol_published = [&](auto &&self_data, auto &&self_sym,
                                     string_view sym) -> void {
    if (sym.empty())
      return;
    for (auto &s : ctx.strings)
      if (s.name == sym && s.readonly) {
        vm.publish(s);
        return;
      }
    for (auto &[name, g] : ctx.globals)
      if (g && g->symbol == sym) {
        self_data(self_data, self_sym, g);
        return;
      }
    for (auto &fn : ctx.functions)
      if (fn.symbol == sym && fn.body && fn.constant) {
        publish_function(vm, fn);
        return;
      }
  };
  auto ensure_data_published = [&](auto &&self_data, auto &&self_sym,
                                   const cf::front::Variable *v) -> void {
    if (!v || !v->image || v->image->name.empty() || !v->image->readonly ||
        v->image->thread_storage || !seen_vars.insert(v).second)
      return;
    for (auto &fix : v->image->fixups)
      self_sym(self_data, self_sym, fix.symbol);
    vm.publish(*v->image);
  };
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
    Parser(ctx, {}).require_static(r.var, loc);
    if (!r.type->ref()) {
      ensure_data_published(ensure_data_published, ensure_symbol_published,
                            r.var);
      return vm.address(r.var->symbol);
    }
    auto &image = r.var->image;
    if (!image || image->fixups.size() != 1)
      return error("reference has no constant binding");
    auto &fix = image->fixups.front();
    ensure_symbol_published(ensure_data_published, ensure_symbol_published,
                            fix.symbol);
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
    if (!dest->member() || r.var->is_bit_field() || r.type->ref())
      return error("incompatible pointer to data member");
    int64_t base_delta = 0;
    if (dest->record != r.owner) {
      if (!dest->record || !dest->record->complete)
        return error("incompatible pointer to data member");
      base_delta = dest->record->offset_to(r.owner, false);
      if (base_delta < 0)
        return error("incompatible pointer to data member");
    }
    if (!same_type(t, dest->elem) && !ptr_convertible(ty, t, dest->elem))
      return error("incompatible pointer to data member");
    auto d = storage(dest);
    auto delta = r.owner->is_union
                     ? int64_t(std::ranges::find(r.owner->fields, r.var) -
                               r.owner->fields.begin())
                     : int64_t(r.var->offset) + base_delta;
    encode(d, 0, dest->member_bits(delta), dest->size());
    return promote(vm, d, dest);
  }
  if (r.kind == Entity::Function) {
    auto f = r.fn;
    if (f->ctor || f->dtor)
      return error("cannot extract constructor or destructor");
    if (f->is_deleted)
      return error("cannot extract deleted function");
    f = materialize_implicit(f, &vm);
    bool member = f->implicit_object();
    int64_t base_delta = 0;
    if (member) {
      if (!dest->member_function())
        return error("incompatible function pointer");
      if (dest->record != r.owner) {
        if (!dest->record || !dest->record->complete)
          return error("incompatible function pointer");
        base_delta = dest->record->offset_to(r.owner, false);
        if (base_delta < 0)
          return error("incompatible function pointer");
      }
    } else if (!dest->ptr()) {
      return error("incompatible function pointer");
    }
    if (!fn_ptr_convertible(ty, t, dest->elem))
      return error("incompatible function pointer");
    auto d = storage(dest);
    if (f->is_virtual) {
      encode(d, 12, f->vslot.index + 1, 4);
      base_delta += f->vslot.offset;
    } else {
      // Taking the address needs the definition, even when substitute()
      // produced only a declaration during this very evaluation.
      Parser(ctx, {}).require_body(f, loc);
      if (f->body && f->constant)
        publish_function(vm, *f);
      d.fixups.push_back({0, f->symbol});
    }
    if (member && base_delta)
      encode(d, 8, uint32_t(int32_t(base_delta)), 4);
    return promote(vm, d, dest);
  }
  if (t->object() && t->record->lambda && t->record->captureless &&
      dest->ptr() && dest->elem->k == K::Fn) {
    auto target_sig = dest->elem;
    cf::front::Function *invoker = nullptr;
    for (auto *m : t->record->methods) {
      if (m->ctor || m->dtor || unqualified(m->name) != "operator()")
        continue;
      auto msig = m->type(ty);
      if (fn_ptr_convertible(ty, msig, target_sig)) {
        if (invoker)
          return error("ambiguous lambda-to-function conversion");
        invoker = m;
      }
    }
    if (!invoker)
      return error("incompatible lambda function pointer");
    if (invoker->method() && !invoker->conversion) {
      // Synthesize the same empty-object conversion thunk as lambda_pointer.
      auto &stub = ctx.functions.emplace_back();
      stub.name = stub.symbol = ".Lcf.invoke." + to_string(ctx.unique++);
      stub.loc = loc;
      stub.local = stub.defined = true;
      stub.constant = invoker->constant;
      stub.immediate = invoker->immediate;
      stub.no_throw = invoker->no_throw;
      stub.result = invoker->result;
      Parser p(ctx, {});
      Args call_args;
      for (auto pt : target_sig->params) {
        auto param = ctx.variable("", pt, loc, Storage::Parameter);
        stub.params.push_back(param);
        auto arg = ctx.use(param, loc);
        if (pt->k == K::RRef)
          arg = p.convert(arg, pt, Parser::Conversion::Explicit);
        call_args.push_back(arg);
      }
      auto dummy = ctx.make(N::Init, loc, t->plain, {}, "lambda");
      auto res = p.invoke(invoker, std::move(call_args), dummy, loc);
      stub.body = ctx.make(N::Return, loc, nullptr, {res});
      invoker->conversion = &stub;
      publish_function(vm, stub);
    }
    auto *target = invoker->method() ? invoker->conversion : invoker;
    if (!target)
      return error("incompatible lambda function pointer");
    if (!invoker->method() && target->body && target->constant)
      publish_function(vm, *target);
    auto d = storage(dest);
    d.fixups.push_back({0, target->symbol});
    return promote(vm, d, dest);
  }
  if (t->array() && dest->ptr() && ptr_convertible(ty, ty.ptr(t->elem), dest) &&
      (r.kind == Object || r.kind == Variable)) {
    auto [symbol, offset] = vm.symbol_at(address_of());
    auto d = storage(dest);
    d.fixups.push_back({0, symbol, offset});
    return promote(vm, d, dest);
  }
  if (t->plain != dest->plain &&
      !(t->ptr() && dest->ptr() && ptr_convertible(ty, t, dest)))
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
