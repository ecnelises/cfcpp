#include "front/allocation.hpp"
#include "front/calling.hpp"
#include "front/diagnostic.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include "front/partial.hpp"
#include "front/reflection.hpp"
#include "front/temporary.hpp"
#include "front/union.hpp"
#include <algorithm>
#include <functional>
#include <unordered_set>

namespace cf::front {
void Lower::completed_part(int address, Ty type, bool as_base) {
  if (ctx.exceptions && needs_destruction(type))
    rollback.push_back({temps.size(), Subobject{address, type, as_base}});
}

void Lower::init_field(int base, int dest, Variable *field, Expr e) {
  // The same initializer can run for many objects, including array
  // elements. Bind its implicit object to the destination for this use.
  auto initialize = [&] {
    if (field->is_bit_field())
      store_bits(dest, value(e), field->type, field);
    else {
      init(dest, field->type, e, field->is_base);
    }
  };
  auto self = field->initializer_self;
  if (!self)
    return initialize();
  auto old = initializer_objects[self];
  initializer_objects[self] = base;
  initialize();
  if (old)
    initializer_objects[self] = old;
  else
    initializer_objects.erase(self);
}

bool Lower::contains_union(Ty type) {
  while (type->array())
    type = type->elem;
  if (!type->object())
    return false;
  auto record = type->record;
  if (record->is_union)
    return true;
  if (auto it = union_storage.find(record); it != union_storage.end())
    return it->second;
  bool found = std::ranges::any_of(
      record->fields, [&](auto v) { return contains_union(v->type); });
  union_storage.emplace(record, found);
  return found;
}
void Lower::track_object(int address, Ty type) {
  // A union member may end its lifetime independently of its enclosing
  // objects. Preserve their identities even if all their bytes become
  // inactive, including during the execution of a destructor.
  if (checked && type->object() && contains_union(type))
    external("__cf_object_begin$" + hex_bytes(type->plain->name), ir::Void,
             {address, b.literal(type->size(), ir::U64)});
}
void Lower::init(int p, Ty type, Expr e, bool as_base) {
  if (!as_base)
    track_object(p, type);
  if (eval && ctx.opt.dialect.year < 26 && type->object() &&
      !type->record->virtual_bases.empty() && e->kind == N::Init) {
    // Before C++26 the implicit default constructor is not constexpr.
    b.emit(ir::Guard, ir::Void, {b.literal(0, ir::Bool)}, 7);
  }
  auto nulls = [&](int dest, Ty t, bool base) {
    if (ctx.opt.target.abi != Target::MSVC)
      return;
    zero_member_pointers(
        t, base, 0,
        [&](int at, int n) {
          b.emit(ir::Fill, ir::Void, {offset(dest, at), b.literal(255, ir::U8)},
                 n);
        },
        [&](int to, int from, int n) {
          b.emit(ir::Copy, ir::Void, {offset(dest, to), offset(dest, from)}, n);
        });
  };
  auto zero = [&] {
    if (as_base && !type->record->virtual_bases.empty())
      zero_base(p, type->record);
    else
      b.emit(ir::Fill, ir::Void, {p, b.literal(0, ir::U8)},
             as_base ? type->record->base_size() : type->size());
    nulls(p, type, as_base);
  };
  if (type->ref()) {
    b.emit(ir::Store, ir::Void, {p, bind_reference(e)});
    return;
  }
  if (e->kind == N::Init && e->text == "initializer_list") {
    auto type_of = initializer_list_element(type);
    auto &fields = type->record->fields;
    int n = int(e->children.size());
    auto owner = static_owner(e);
    auto data = owner ? owner_address(*owner)
                : n   ? b.alloc(n * type_of->size(), type_of->align())
                      : b.literal(0, ir::Ptr);
    auto start = rollback.size();
    for (int i = 0; i < n; ++i) {
      auto part = offset(data, i * type_of->size());
      init(part, type_of, e->arg(i));
      completed_part(part, type_of);
    }
    rollback.resize(start);
    if (n) {
      temps.push_back({data, ctx.types.array(type_of, n, e->loc), e});
      temps.back().static_object = owner;
      if (checked)
        protect(data, temps.back().type);
    }
    auto tail = fields.back();
    auto last = tail->type->ptr() ? offset(data, n * type_of->size())
                                  : b.literal(n, tail->type->ir_type());
    b.emit(ir::Store, ir::Void, {offset(p, fields.front()->offset), data});
    b.emit(ir::Store, ir::Void, {offset(p, tail->offset), last});
    return;
  }
  if (type->object() && e->kind != N::Construct && e->kind != N::Init &&
      (e->lvalue || e->xvalue)) {
    auto src = place(e);
    b.loc = e->loc;
    transfer(p, src, type, false, e->xvalue, e->type->is_const, as_base, e);
    return;
  }
  if (e->kind == N::Binary && e->text == "," && type->indirect_value()) {
    // The result object of a comma prvalue is the result object of its
    // right operand. Materializing a second temporary would destroy it twice.
    discard(e->arg());
    return init(p, type, e->arg(1), as_base);
  }
  if (e->kind == N::Await && type->indirect_value() && !e->lvalue &&
      !e->xvalue) {
    await_expression(e, false, p);
  } else if (e->kind == N::Conditional && type->indirect_value() &&
             !e->lvalue && !e->xvalue) {
    select(e, false, p);
  } else if (e->kind == N::Construct) {
    if (e->text == "array binding") {
      init_elements(p, type->elem, type->count, e->arg(1), e);
      return;
    }
    if (e->text == "inherited") {
      // [class.inhctor.init] The base call follows its normal place in
      // construction order, but all parameters precede every subobject.
      InheritedCall invocation{e->arg()};
      auto outer = inherited_call;
      if (!(as_base && e->bits))
        call_arguments(invocation.expression, e->fn->type(ctx.types), 0,
                       invocation.arguments);
      inherited_call = &invocation;
      init(p, type, e->arg(1), as_base);
      inherited_call = outer;
      return;
    }
    if (e->text == "inherited base") {
      call(inherited_call->expression, p, nullptr, true);
      return;
    }
    if (e->fn && e->fn->defaulted_first() && e->bits && !empty_class(type))
      zero();
    if (e->fn)
      call(e, p, nullptr, as_base);
    else
      init(p, type, e->arg(), as_base);
  } else if (type->indirect_value() &&
             (e->kind == N::Call || e->kind == N::Indirect) && !e->lvalue &&
             !e->xvalue) {
    call(e, p);
  } else if (e->kind == N::Init && type->aggregate()) {
    // Aggregate initialization initializes the elements individually.
    // Zeroing the entire destination would mask an uninitialized scalar
    // in a class element whose user-provided constructor did not write it.
    if ((e->text == "value" && !empty_class(type)) ||
        (type->array() && !type->elem->aggregate() && e->text != "default"))
      zero();
    if (checked && e->text == "value" && type->object() &&
        type->record->is_union && !type->record->fields.empty() &&
        e->children.empty()) {
      auto field = type->record->fields.front();
      int address = union_field(p, field, true);
      b.emit(ir::Fill, ir::Void, {address, b.literal(0, ir::U8)},
             field->type->size());
      nulls(address, field->type, false);
    }
    if (type->object() && !as_base)
      link_bases(p, type->record);
    auto start = rollback.size();
    size_t listed = e->children.size() - size_t(type->array() && e->bits);
    for (size_t i = 0; i < listed; ++i) {
      if (!e->arg(i))
        continue;
      auto field = type->array() ? nullptr
                   : e->var      ? e->var
                                 : type->record->fields.at(i);
      if (as_base && field && field->is_virtual_base)
        continue;
      auto part = field ? field->type : type->elem;
      int address =
          field ? field_address(p, field) : offset(p, i * part->size());
      if (field && type->record->is_union)
        address = union_field(address, field, true);
      if (field)
        init_field(p, address, field, e->arg(i));
      else
        init(address, part, e->arg(i));
      completed_part(address, part, field && field->is_base);
    }
    if (type->array() && e->bits)
      init_elements(offset(p, listed * type->elem->size()), type->elem, e->bits,
                    e->arg(listed));
    rollback.resize(start);
    if (type->object())
      set_dynamic_type(p, type->record);
  } else if (type->array() && e->kind == N::String) {
    b.emit(ir::Copy, ir::Void, {p, place(e)}, e->type->size());
    if (type->size() > e->type->size())
      b.emit(ir::Fill, ir::Void,
             {offset(p, e->type->size()), b.literal(0, ir::U8)},
             type->size() - e->type->size());
  } else {
    store(p, value(e), type);
    if (type->object())
      set_dynamic_type(p, type->record);
  }
}
void Lower::globals(const Vars &vars) {
  out.name = ".Lcf.init";
  out.local = true;
  out.startup = 1;
  for (auto v : vars)
    global(*v);
  if (!b.ended())
    b.emit(ir::Ret);
}
void Lower::thread_init(const Vars &vars) {
  out.name = ".Lcf.thread.init";
  out.local = true;
  if (use_sdk_tls(ctx.opt))
    out.startup = ir::Function::thread_startup;
  int guard = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, ".Lcf.thread.guard");
  int init = b.label(), done = b.label();
  int ready = b.emit(ir::Load, ir::U8, {guard});
  b.branch(cast(ready, ir::U8, ir::Bool), done, init);
  b.mark(init);
  // A later initializer can refer to an earlier member of this group.
  b.emit(ir::Store, ir::Void, {guard, b.literal(1, ir::U8)});
  for (auto v : vars)
    global(*v);
  if (!b.ended())
    b.jump(done);
  b.mark(done);
  b.emit(ir::Ret);
}
void Lower::thread_exit(Variable &v) {
  int top = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_tls_top");
  int node = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, v.finalizer + ".link");
  int previous = b.emit(ir::Load, ir::Ptr, {top});
  b.emit(ir::Store, ir::Void,
         {node, b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.finalizer)});
  b.emit(ir::Store, ir::Void, {offset(node, 8), previous});
  b.emit(ir::Store, ir::Void, {top, node});
  auto t = module.target;
  if (!checked && use_sdk_tls(ctx.opt)) {
    int add = b.label(), failed = b.label(), done = b.label();
    int flag = b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, "__cf_tls_draining");
    int draining = b.emit(ir::Load, ir::U8, {flag});
    b.branch(cast(draining, ir::U8, ir::Bool), done, add);
    b.mark(add);
    int fn = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, "__cf_tls_pop");
    int rc = external("__tlregdtor", ir::I32, {fn});
    b.branch(cast(rc, ir::I32, ir::Bool), failed, done);
    b.mark(failed);
    b.emit(ir::Trap);
    b.mark(done);
    return;
  }
  if (checked || t.os == Target::Windows || ctx.opt.freestanding ||
      ctx.opt.nostdlib || ctx.opt.cross_linux)
    return;
  int done = b.label(), first = b.label();
  b.branch(cast(previous, ir::Ptr, ir::Bool), done, first);
  b.mark(first);
  int fn = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, "__cf_tls_fini");
  int arg = b.literal(0, ir::Ptr);
  if (t.os == Target::Darwin)
    external("_tlv_atexit", ir::Void, {fn, arg});
  else {
    // The third argument must point into the image containing the thunk.
    int rc = external("__cxa_thread_atexit_impl", ir::I32, {fn, arg, fn});
    int failed = b.label();
    b.branch(cast(rc, ir::I32, ir::Bool), failed, done);
    b.mark(failed);
    b.emit(ir::Trap);
  }
  b.mark(done);
}
void Lower::finalizer(Variable &v) {
  out.name = v.finalizer;
  out.local = true;
  b.loc = v.loc;
  int p = b.emit(v.thread_storage ? ir::ThreadAddr : ir::Addr, ir::Ptr, {}, 0,
                 0, v.symbol);
  if (checked && const_object(v.type))
    b.emit(ir::Freeze, ir::Void, {p}, 1);
  destroy_parts(p, v.type, 0);
  b.emit(ir::Ret);
}
void Lower::finalize_all() {
  out.name = ".Lcf.fini";
  out.local = true;
  out.startup = -1;
  int count = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.registered");
  int stack = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.destructors");
  int test = b.label(), pop = b.label(), done = b.label();
  b.mark(test);
  int used = b.emit(ir::Load, ir::I64, {count});
  b.branch(cast(used, ir::I64, ir::Bool), pop, done);
  b.mark(pop);
  int index = b.emit(ir::Sub, ir::I64, {used, b.literal(8, ir::I64)});
  b.emit(ir::Store, ir::Void, {count, index});
  int slot = b.emit(ir::Add, ir::Ptr, {stack, index});
  b.emit(ir::Indirect, ir::Void, {b.emit(ir::Load, ir::Ptr, {slot})});
  b.jump(test);
  b.mark(done);
  b.emit(ir::Ret);
}
void Lower::publish_guard(bool complete) {
  auto type = checked ? ir::U32 : ir::U8;
  b.emit(ir::AtomicStore, ir::Void,
         {initializing_guard, b.literal(complete ? 2 : 0, type)});
  if (checked)
    external("__cf_wake_word", ir::Void, {initializing_guard});
}
Variable *Lower::static_owner(Expr e) {
  if (binding_owners.empty())
    return nullptr;
  auto found = binding_owners.find(e);
  if (found == binding_owners.end() || found->second.empty())
    return nullptr;
  auto owner = found->second.back();
  found->second.pop_back();
  return owner;
}

// [dcl.ref] Check the designation itself. Binding need not read the
// object, and &ref must still participate in the original array.
int Lower::bind_reference(Expr e) {
  int address = place(e);
  if (eval && e->type && e->type->k != K::Fn)
    external("__cf_bind_reference", ir::Void, {address});
  return address;
}
int Lower::owner_address(const Variable &owner) {
  return b.emit(owner.thread_storage ? ir::ThreadAddr : ir::Addr, ir::Ptr, {},
                0, 0, owner.symbol);
}

void Lower::commit_binding(size_t start) {
  // Keep the complete objects available for unwinding while the other
  // temporaries of this full-expression are destroyed. Conditional slots
  // are null on paths that did not construct their object.
  auto keep = live.size();
  auto first = temps.begin() + start;
  auto unbound =
      std::stable_partition(first, temps.end(), [](const Lifetime &life) {
        return !life.static_object;
      });
  live.insert(live.end(), unbound, temps.end());
  temps.erase(unbound, temps.end());
  finish_temps(start);
  for (size_t i = keep; i < live.size() && !b.ended(); ++i) {
    auto &life = live[i];
    auto &owner = *life.static_object;
    bool freeze = checked && const_object(owner.type);
    if (owner.finalizer.empty() && !freeze)
      continue;
    int p = life.address, done = 0;
    if (life.conditional) {
      int active = b.label();
      done = b.label();
      p = b.emit(ir::Load, ir::Ptr, {p});
      b.branch(cast(p, ir::Ptr, ir::Bool), active, done);
      b.mark(active);
    }
    if (freeze)
      protect(p, owner.type);
    register_finalizer(owner);
    if (done)
      b.mark(done);
  }
  live.resize(keep);
  binding_owners.clear();
}

void Lower::global(Variable &v) {
  b.loc = v.loc;
  int state = 0, done = 0;
  if (v.block_static || v.inline_storage) {
    // [stmt.dcl] State 0 is uninitialized, 2 publishes the completed
    // object. Check completion with a load on the hot path. Only a
    // thread that observed 0 attempts a write.
    state = b.emit(v.thread_storage ? ir::ThreadAddr : ir::Addr, ir::Ptr, {}, 0,
                   0, v.symbol + ".guard");
    int retry = b.label(), slow = b.label(), claim = b.label();
    int body = b.label(), wait = b.label();
    done = b.label();
    auto type = checked ? ir::U32 : ir::U8;
    int zero = b.literal(0, type), complete = b.literal(2, type);
    b.jump(retry);
    b.mark(retry);
    int seen = b.emit(ir::AtomicLoad, type, {state});
    b.branch(b.emit(ir::Eq, ir::Bool, {seen, complete}), done, slow);
    b.mark(slow);
    int locked =
        checked ? external("__cf_guard_owner", type, {}) : b.literal(1, type);
    b.branch(b.emit(ir::Eq, ir::Bool, {seen, zero}), claim, wait);
    b.mark(wait);
    if (checked) {
      // A peer can finish between the load and suspension. The wait
      // operation checks the observed owner again before parking.
      b.emit(ir::Guard, ir::Void, {b.emit(ir::Ne, ir::Bool, {seen, locked})},
             4);
      external("__cf_wait_word", ir::Void,
               {state, seen, b.literal(UINT64_MAX, ir::I64)});
    }
    b.jump(retry);
    b.mark(claim);
    int prior = b.emit(ir::AtomicCompare, type, {state, zero, locked});
    b.branch(b.emit(ir::Eq, ir::Bool, {prior, zero}), body, retry);
    b.mark(body);
    initializing_guard = state;
  }
  if (v.init && !v.image) {
    int p = b.emit(v.thread_storage ? ir::ThreadAddr : ir::Addr, ir::Ptr, {}, 0,
                   0, v.symbol);
    auto start = temps.size();
    if (static_temporaries) {
      auto it = static_temporaries->find(&v);
      if (it != static_temporaries->end())
        for (auto owner = it->second.rbegin(); owner != it->second.rend();
             ++owner)
          binding_owners[owner->init].push_back(&*owner);
    }
    init(p, v.type, v.init);
    if (!binding_owners.empty())
      commit_binding(start);
    else
      finish_temps(start);
    if (checked && (const_object(v.type) || v.type->ref()))
      protect(p, v.type);
  }
  register_finalizer(v);
  if (state) {
    publish_guard(true);
    initializing_guard = 0;
  }
  if (done)
    b.mark(done);
}

void Lower::register_finalizer(Variable &v) {
  // Register only after construction completes. Local statics can initialize
  // in an order unrelated to their declarations, or never initialize at all.
  if (!v.finalizer.empty() && v.thread_storage)
    thread_exit(v);
  else if (!v.finalizer.empty() && use_atexit(ctx.opt)) {
    // Share the CRT's registration order with other translation units,
    // user callbacks and destructors for function-local statics.
    int fn = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.finalizer);
    int result = external("atexit", ir::I32, {fn});
    int failed = b.label(), registered = b.label();
    b.branch(cast(result, ir::I32, ir::Bool), failed, registered);
    b.mark(failed);
    b.emit(ir::Trap);
    b.mark(registered);
  } else if (!v.finalizer.empty()) {
    int count = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.registered");
    int stack = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.destructors");
    // Distinct local statics may finish concurrently on different threads.
    int retry = b.label(), reserved = b.label();
    b.mark(retry);
    int used = b.emit(ir::AtomicLoad, ir::I64, {count});
    int next = b.emit(ir::Add, ir::I64, {used, b.literal(8, ir::I64)});
    int seen = b.emit(ir::AtomicCompare, ir::I64, {count, used, next});
    b.branch(b.emit(ir::Eq, ir::Bool, {seen, used}), reserved, retry);
    b.mark(reserved);
    int slot = b.emit(ir::Add, ir::Ptr, {stack, used});
    b.emit(ir::Store, ir::Void,
           {slot, b.emit(ir::Addr, ir::Ptr, {}, 0, 0, v.finalizer)});
  }
}
// [meta.reflection.extract] Only the evaluation that began the lifetime
// can access an automatic object. Bind the declaration in the current
// invocation so recursion cannot overwrite a caller's address.
void Lower::bind_reflection(Variable *v) {
  if (!eval || !ctx.reflections || !ctx.reflections->locals.contains(v))
    return;
  auto id = ctx.reflections->variable(v);
  external("__cf_meta_bind", ir::Void, {b.literal(id, ir::U64), locals.at(v)});
}
void Lower::declare(Variable *v) {
  if (!eval && ctx.reflections && ctx.reflections->active && v->constant &&
      consteval_only(v->type))
    return;
  if (v->storage == Storage::Global) {
    if ((!v->image && v->init) || (!eval && !v->finalizer.empty()))
      global(*v);
    return;
  }
  b.loc = v->loc;
  auto start = temps.size();
  if (v->type->ref()) {
    locals[v] = bind_reference(v->init);
    bind_reflection(v);
    auto live_start = live.size();
    if (v->name == ".range" && ctx.opt.dialect.year >= 23) {
      // [class.temporary] Preserve temporaries of the for-range-initializer
      // in construction order. By-value parameter copies have no origin.
      auto begin = temps.begin() + start;
      auto keep = std::stable_partition(
          begin, temps.end(), [](auto &life) { return !life.origin; });
      live.insert(live.end(), keep, temps.end());
      temps.erase(keep, temps.end());
    } else
      extend(v->init, start);
    // Record the actual cleanup lists after reference binding. Ordinary
    // reference extension can keep a temporary alive in either edition.
    if (checked && !eval && ctx.opt.lifetime && v->name == ".range") {
      auto record = [&](Lifetime &life, bool extended) {
        if (life.origin && needs_destruction(life.type))
          life.range_site = ctx.opt.lifetime->schedule(
              life.origin->loc, life.type->name, extended);
      };
      for (size_t i = live_start; i < live.size(); ++i)
        record(live[i], true);
      for (size_t i = start; i < temps.size(); ++i)
        record(temps[i], false);
    }
    return;
  }
  auto entry = jump_slots.find(v);
  int p = entry != jump_slots.end() && !checked
              ? entry->second
              : allocate(v->type, v->alignment);
  locals[v] = p;
  if (checked && !v->type->array() && !v->type->ref())
    out.code.back().symbol = describe_type(module, v->type);
  if (checked && entry != jump_slots.end())
    b.emit(ir::Store, ir::Void, {entry->second, p});
  if (checked && v->type->array() &&
      (eval || ctx.opt.dialect.year >= 26 || v->type->elem->array()))
    external("__cf_array_object$" + similar_type_id(v->type->elem), ir::Void,
             {p, b.literal(v->type->size(), ir::U64),
              b.literal(v->type->elem->size(), ir::U64)});
  if (checked && v->indeterminate)
    external("__cf_indeterminate", ir::Void, {p});
  if (v->init) {
    init(p, v->type, v->init);
    if (v->type->aggregate())
      extend(v->init, start, false);
  } else
    track_object(p, v->type);
  if (checked && const_object(v->type))
    protect(p, v->type);
  bind_reflection(v);
  if (checked && entry != jump_slots.end())
    live.push_back({entry->second, v->type, nullptr, true});
  else
    live.push_back({p, v->type});
}
void Lower::destroy(int p, Ty type, bool as_base) {
  int pending = begin_destruction(type);
  destroy_parts(p, type, pending, as_base);
  finish_destruction(pending);
}
// [class.dtor] A destructor body owns its subobject cleanups. A base
// subobject leaves virtual bases for the most-derived destructor.
void Lower::destroy_members(int p, Ty type, int pending, bool as_base) {
  auto record = type->record;
  if (record->is_union)
    return;
  for (auto it = record->fields.rbegin(); it != record->fields.rend(); ++it) {
    auto part = *it;
    if ((as_base && part->is_virtual_base) || !part->type->aggregate())
      continue;
    int address = field_address(p, part);
    if (part->is_base)
      set_dynamic_type(address, part->type->record);
    destroy_parts(address, part->type, pending, part->is_base);
  }
}
namespace {
string destructor_entry(const Context &ctx, const Function &f, bool as_base,
                        bool eval) {
  if (!eval)
    if (auto complete = msvc_vbase_destructor(ctx, f))
      return as_base ? f.symbol : *complete;
  return as_base && !f.owner->virtual_bases.empty() ? f.symbol + ".base"
                                                    : f.symbol;
}
} // namespace
void Lower::destroy_parts(int p, Ty type, int pending, bool as_base) {
  if (!needs_destruction(type))
    return;
  if (type->object()) {
    auto &dtor = type->record->destructor;
    if (dtor.no_throw)
      pending = 0;
    auto f = dtor.method;
    if (f && (!f->defaulted_first() || f->contracts)) {
      external(destructor_entry(ctx, *f, as_base, eval), ir::Void, {p});
      if (ctx.exceptions)
        exception_point(unwinding ? ExceptionAction::Unwind
                                  : ExceptionAction::DeferredCleanup,
                        type->name);
      if (ctx.exceptions && !f->no_throw)
        defer_exception(pending);
    } else
      destroy_members(p, type, pending, as_base);
  } else if (type->array() && type->elem->aggregate()) {
    if (type->count > 16) {
      int cursor = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {cursor, b.literal(type->count, ir::I64)});
      int top = b.label(), body = b.label(), done = b.label();
      b.mark(top);
      int i = b.emit(ir::Load, ir::I64, {cursor});
      b.branch(cast(i, ir::I64, ir::Bool), body, done);
      b.mark(body);
      int last = b.emit(ir::Sub, ir::I64, {i, b.literal(1, ir::I64)});
      b.emit(ir::Store, ir::Void, {cursor, last});
      int delta = b.emit(ir::Mul, ir::I64,
                         {last, b.literal(type->elem->size(), ir::I64)});
      destroy_parts(b.emit(ir::Add, ir::Ptr, {p, delta}), type->elem, pending);
      b.jump(top);
      b.mark(done);
    } else {
      for (int i = type->count - 1; i >= 0; --i)
        destroy_parts(offset(p, int64_t(i) * type->elem->size()), type->elem,
                      pending);
    }
  }
}
// A reference can extend a temporary through a subobject, a cast, a
// conditional glvalue or the right operand of the built-in comma operator.
// In particular, do not follow a reference returned from a function.
void Lower::extend(Expr e, size_t start, bool bind) {
  if (start == temps.size())
    return;
  std::unordered_set<Expr> extended;
  binding_sources(e, [&](Expr root) { extended.insert(root); }, bind);
  // Preserve actual construction order even when the same expression
  // occurs several times in the binding tree.
  auto first = std::stable_partition(
      temps.begin() + start, temps.end(),
      [&](const Lifetime &life) { return !extended.contains(life.origin); });
  live.insert(live.end(), first, temps.end());
  temps.erase(first, temps.end());
}
void Lower::end_lifetime(Lifetime life) {
  if (life.members) {
    // A function-try-block can catch a throwing member destructor even
    // when the enclosing destructor itself is noexcept.
    int pending = begin_destruction(life.type, !handlers.empty());
    destroy_members(life.address, life.type, pending, base_subobject);
    if (pending) {
      finish_destruction(pending);
      check_exception();
    }
    return;
  }
  if (!life.type) {
    end_handler(life.address, life.previous_handler);
    return;
  }
  int p = life.address, done = 0;
  if (life.conditional) {
    int body = b.label();
    done = b.label();
    p = b.emit(ir::Load, ir::Ptr, {p});
    b.branch(cast(p, ir::Ptr, ir::Bool), body, done);
    b.mark(body);
  }
  if (checked && const_object(life.type) && needs_destruction(life.type))
    b.emit(ir::Freeze, ir::Void, {p}, 1);
  destroy(p, life.type);
  if (checked && !life.static_object && p != coroutine.promise) {
    b.emit(ir::End, ir::Void, {p});
    out.code.back().range_site = life.range_site;
  }
  if (ctx.exceptions && !unwinding && !destruction_of(life.type).no_throw)
    check_exception();
  if (done)
    b.mark(done);
}
void Lower::cleanup(size_t keep) {
  if (b.ended())
    return;
  auto saved = live_limit;
  vector<Destination> exited;
  for (size_t i = live_limit.value_or(live.size()); i > keep; --i) {
    // A return or break can leave multiple enclosing try blocks.
    // An outer local is destroyed outside the handlers already left.
    while (!handlers.empty() && i <= handlers.back().keep) {
      exited.push_back(handlers.back());
      handlers.pop_back();
    }
    live_limit = i - 1;
    end_lifetime(live[i - 1]);
  }
  handlers.insert(handlers.end(), exited.rbegin(), exited.rend());
  live_limit = saved;
}
void Lower::finish_temps(size_t keep) {
  auto saved = temp_limit;
  if (!b.ended()) {
    for (size_t i = temps.size(); i > keep; --i) {
      temp_limit = i - 1;
      end_lifetime(temps[i - 1]);
    }
  }
  temp_limit = saved;
  temps.resize(keep);
}
int Lower::full_expression(Expr expr) {
  auto start = temps.size();
  int id = value(expr);
  finish_temps(start);
  return id;
}
void Lower::loop(Expr e) {
  bool is_for = e->kind == N::For, post = e->kind == N::Do;
  auto start = live.size();
  int test = b.label(), body = b.label(), step = b.label(), end = b.label();
  if (is_for && e->arg())
    statement(e->arg());
  auto iteration = live.size();
  auto cond = e->arg(is_for ? 1 : 0);
  b.jump(post ? body : test);
  b.mark(test);
  // The condition variable remains alive in the loop body and for the
  // iteration expression, and is created again on every visit to test.
  if (e->children.size() > size_t(is_for ? 4 : 2))
    statement(e->children.back());
  exits.push_back({end, live.size()});
  next.push_back({step, live.size()});
  if (cond)
    b.branch(full_expression(cond), body, end);
  else
    b.jump(body);
  b.mark(body);
  statement(e->arg(is_for ? 3 : 1));
  b.jump(step);
  b.mark(step);
  if (is_for && e->arg(2)) {
    auto keep = temps.size();
    discard(e->arg(2));
    finish_temps(keep);
  }
  cleanup(iteration);
  b.jump(test);
  b.mark(end);
  exits.pop_back();
  next.pop_back();
  cleanup(start);
  live.resize(start);
}
void Lower::prepare_jumps(Function &f) {
  if (!f.jumps)
    return;
  for (auto v : f.jumps->shared)
    jump_slots.emplace(v, checked ? b.alloc(8, 8)
                                  : allocate(v->type, v->alignment));
}

void Lower::transfer_control(Expr e) {
  if (!source || !source->jumps)
    return;
  auto &edges = source->jumps->edges;
  auto it = edges.find(e);
  if (it == edges.end())
    return;
  auto &edge = it->second;
  if (edge.leave)
    cleanup(jump_depth.at(edge.leave));
  // Native storage already dominates both entries. A checked allocation
  // must begin afresh on every incoming jump, including a backward one.
  // The lexical declaration supplies the cleanup at the target.
  if (checked && !edge.enter.empty()) {
    auto start = live.size();
    for (auto v : edge.enter)
      declare(v);
    live.resize(start);
  }
}

void Lower::switch_statement(Expr e) {
  int end = b.label(), fallback = end;
  int v = full_expression(e->arg());
  auto t = e->arg()->type->ir_type();
  std::unordered_set<uint64_t> seen;
  vector<std::pair<int, Expr>> entries;
  std::function<void(Expr)> gather = [&](Expr node) {
    if (!node || node->kind == N::Switch || node->type)
      return;
    if (node->kind == N::Case) {
      int label = cases[node] = b.label();
      if (checked && source && source->jumps &&
          source->jumps->edges.contains(node)) {
        label = b.label();
        entries.emplace_back(label, node);
      }
      if (node->text == "default") {
        if (fallback != end)
          fail(node->loc, "multiple default labels");
        fallback = label;
      } else {
        uint64_t n = ir::normalize(node->bits, t);
        if (!seen.insert(n).second)
          fail(node->loc, "duplicate case value");
        int skip = b.label();
        b.branch(b.emit(ir::Eq, ir::Bool, {v, b.literal(n, t)}), label, skip);
        b.mark(skip);
      }
    }
    for (auto child : node->children)
      gather(child);
  };
  gather(e->arg(1));
  b.jump(fallback);
  // Fallthrough goes directly to the lexical label. Only dispatch from
  // the switch condition starts the intervening lifetimes.
  for (auto [entry, node] : entries) {
    b.mark(entry);
    transfer_control(node);
    b.jump(cases.at(node));
  }
  exits.push_back({end, live.size()});
  statement(e->arg(1));
  b.jump(end);
  exits.pop_back();
  b.mark(end);
}
void Lower::statement(Expr e) {
  poll(ctx.opt.cancel, eval ? "constexpr" : "lower");
  if (!e)
    return;
  b.loc = e->loc;
  if (source && source->jumps && (e->kind == N::Decl || e->kind == N::Try))
    jump_depth[e] = live.size();
  switch (e->kind) {
  case N::Empty:
    break;
  case N::Block: {
    auto start = live.size();
    if (e == destructor_body)
      live.push_back(
          {.address = object, .type = source->owner->type, .members = true});
    for (auto child : e->children)
      statement(child);
    if (e->text != "declarations") {
      cleanup(start);
      live.resize(start);
    }
    break;
  }
  case N::Try:
    try_block(e);
    break;
  case N::Contract:
    contract(e);
    break;
  case N::Delegate:
    // [except.ctor] After the target constructor completes, unwinding
    // must destroy the entire object, including its destructor body.
    init(object, source->owner->type, e->arg(), base_subobject);
    constructing.push_back({object, source->owner->type, base_subobject});
    finish_temps();
    break;
  case N::SetDynamic:
    set_dynamic_type(object, source->owner);
    break;
  case N::Decl:
    if (e->var->storage == Storage::Field) {
      if (base_subobject && e->var->is_virtual_base)
        break;
      int slot = field_address(object, e->var);
      slot = union_field(slot, e->var, true);
      init_field(object, slot, e->var, e->arg());
      if (e->var->type->aggregate())
        constructing.push_back({slot, e->var->type, e->var->is_base});
    } else
      declare(e->var);
    finish_temps();
    break;
  case N::CoReturn:
    coroutine_return(e);
    break;
  case N::Return: {
    int v = 0;
    if (!e->children.empty()) {
      if (source->result->indirect_value())
        init(result_address, source->result, e->arg());
      else if (source->result->ref())
        v = bind_reference(e->arg());
      else
        v = value(e->arg());
    }
    // A direct integer load snapshots the return operand before cleanup.
    if (checked && !eval && ctx.opt.lifetime && v && !out.code.empty()) {
      auto &last = out.code.back();
      if (last.dst == v && last.op == ir::Load && last.type == ir::I32)
        last.return_read = true;
    }
    auto start = rollback.size();
    if (result_address)
      completed_part(result_address, source->result);
    finish_temps();
    postconditions(v);
    rollback.resize(start);
    normal_return(v, e->loc);
    break;
  }
  case N::If: {
    if (e->text == "consteval") {
      // The other arm may contain functions with no runtime definition.
      statement(e->arg(eval != bool(e->bits) ? 1 : 2));
      break;
    }
    int yes = b.label(), no = b.label(), end = b.label();
    b.branch(full_expression(e->arg()), yes, no);
    b.mark(yes);
    statement(e->arg(1));
    b.jump(end);
    b.mark(no);
    statement(e->arg(2));
    b.jump(end);
    b.mark(end);
    break;
  }
  case N::While:
  case N::Do:
  case N::For:
    loop(e);
    break;
  case N::Switch:
    switch_statement(e);
    break;
  case N::Case:
    b.mark(cases.at(e));
    statement(e->arg());
    break;
  case N::Break:
  case N::Continue: {
    auto dest = (e->kind == N::Break ? exits : next).back();
    cleanup(dest.keep);
    b.jump(dest.label);
    break;
  }
  case N::Label:
  case N::Goto: {
    if (!labels.contains(e->text))
      labels[e->text] = b.label();
    int label = labels.at(e->text);
    if (e->kind == N::Label) {
      if (!defined.insert(e->text).second)
        fail(e->loc, "duplicate label '" + e->text + "'");
      b.mark(label);
      statement(e->arg());
    } else {
      transfer_control(e);
      b.jump(label);
    }
    break;
  }
  default:
    discard(e);
    finish_temps();
  }
}
void Lower::normal_return(int result, const Loc &loc) {
  b.loc = loc;
  // Only a completed return violates [dcl.attr.noreturn]. Cleanups
  // and postconditions can still leave the function by throwing.
  if (source->no_return && (!eval || ctx.opt.dialect.year < 26))
    guard(8, loc);
  if (!result && out.result != ir::Void) {
    if (source->ctor)
      result = object;
    else if (result_address) {
      if (out.result == ir::Ptr)
        result = result_address;
      else if (empty_class(source->result))
        result = b.literal(0, out.result);
      else
        result = b.emit(ir::Load, out.result, {result_address});
    }
  }
  b.emit(ir::Ret, ir::Void, result ? vector<int>{result} : vector<int>{});
}
void Lower::function(Function &f, bool as_base) {
  source = &f;
  base_subobject = as_base;
  out.name = f.dtor ? destructor_entry(ctx, f, as_base, eval)
                    : f.symbol + (as_base ? ".base" : "");
  CallingConvention abi{module.target, f.vector_call};
  out.result = abi.result(f).type;
  out.variadic = f.variadic;
  out.vector_call = abi.convention(f, ctx.types);
  out.local = f.local;
  out.weak = f.weak;
  // Synthetic weak stubs and replaceable free functions in the target
  // headers must continue to resolve at link time. Instantiations and
  // ordinary inline definitions are interchangeable under the ODR.
  if (!checked && !f.no_inline && !f.no_return && !f.variadic &&
      !f.vector_call && !f.coroutine && !ctx.dll_exports.contains(f.symbol) &&
      !ctx.dll_imports.contains(f.symbol) && !is_storage_operator(f.name))
    out.inline_candidate =
        f.local ||
        (f.weak && (f.instantiated ||
                    (f.inline_decl &&
                     (f.owner || !is_library_location(f.loc, ctx.opt)))));
  out.constant = f.constant;
  out.library = checked && is_library_location(f.loc, ctx.opt);
  b.loc = f.loc;
  // A function address is a constant even if a call to the function
  // would be invalid in constant evaluation. Keep only the signature
  // for these declarations, so the checked VM rejects an actual call.
  if (eval && (!f.constant || !f.body)) {
    if (f.result->indirect_value())
      out.params.push_back(ir::Ptr);
    if (f.implicit_object())
      out.params.push_back(ir::Ptr);
    for (auto v : f.params)
      out.params.push_back(v->type->ir_type());
    out.constant = false;
    b.emit(ir::Trap);
    return;
  }
  if (f.coroutine)
    return outline_coroutine(f);
  int complete = bind_parameters(f);
  preconditions();
  if (complete) {
    // Keep one incoming signature, including any unnamed arguments.
    // Each path owns its constructor initializers, labels and cleanups.
    int whole = b.label(), part = b.label();
    b.branch(cast(complete, ir::I32, ir::Bool), whole, part);
    b.mark(part);
    Lower base = *this;
    base.base_subobject = true;
    base.function_body(f);
    b.id = base.b.id;
    b.label_id = base.b.label_id;
    b.mark(whole);
  }
  function_body(f);
}

void Lower::function_body(Function &f) {
  prepare_jumps(f);
  if (f.dtor && !f.owner->is_union &&
      std::ranges::any_of(f.owner->fields, [](Variable *part) {
        return needs_destruction(part->type);
      })) {
    // Register this cleanup inside the protected block. On any exit it
    // follows the body locals and precedes the handlers and postconditions.
    destructor_body = f.body;
    if (!f.body->children.empty() && f.body->arg()->kind == N::Try &&
        f.body->arg()->text == "function")
      destructor_body = f.body->arg()->arg();
  }
  if (f.ctor && !base_subobject)
    link_bases(object, f.owner);
  if (f.defaulted && transfer_member(f)) {
    auto param = f.non_object_parameters().front();
    if (f.explicit_object())
      object = locals.at(f.params.front());
    transfer(object, locals.at(param), f.owner->type, !f.ctor,
             param->type->k == K::RRef, param->type->elem->is_const,
             base_subobject, f.body);
    if (!f.ctor) {
      postconditions(object);
      normal_return(object, f.loc);
    }
  } else
    statement(f.body);
  if (!b.ended()) {
    int result = f.name == "main" ? b.literal(0) : 0;
    if (result || f.result->k == K::Void) {
      postconditions(result);
      normal_return(result, f.loc);
    } else {
      cleanup(0);
      guard(2, f.loc);
      b.emit(ir::Trap);
    }
  }
  for (auto &[label, id] : labels)
    if (!defined.contains(label))
      fail(f.loc, "undefined label '" + label + "'", "E.jump");
}
int Lower::bind_parameters(Function &f) {
  CallingConvention abi{module.target, f.vector_call};
  auto result = abi.result(f);
  auto argument = [&](ir::Type t) {
    int number = int(out.params.size());
    out.params.push_back(t);
    return b.emit(ir::Arg, t, {}, number);
  };
  if (f.result->indirect_value() && !result.after_this)
    result_address = result.hidden ? argument(ir::Ptr) : allocate(f.result);
  if (f.implicit_object()) {
    object = argument(ir::Ptr);
    if (!eval)
      object = offset(object, -f.vslot.offset);
    if (result.after_this)
      result_address = argument(ir::Ptr);
    if (f.is_virtual && !f.coroutine)
      object = dynamic_target(object, f.owner->type);
    if (f.self) {
      locals[f.self] = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {locals.at(f.self), object});
    }
  }
  auto flag = eval ? std::nullopt : abi.vbase_flag(f);
  int complete = 0;
  if (flag && f.variadic)
    complete = argument(ir::I32);
  for (auto v : f.params) {
    auto t = v->type;
    if (checked && t->indirect_value() && v->indeterminate)
      out.indeterminate_params.push_back(int(out.params.size()));
    auto pt = abi.parameter(t);
    int param = argument(pt);
    if (t->ref())
      locals[v] = param;
    else if (t->indirect_value()) {
      int slot = param;
      if (pt != ir::Ptr) {
        slot = allocate(t);
        b.emit(ir::Store, ir::Void, {slot, param});
      }
      locals[v] = slot;
      if (abi.owns_parameter(t) && needs_destruction(t))
        live.push_back({slot, t});
    } else {
      auto dst = locals[v] = allocate(t);
      store(dst, param, t);
      if (!f.coroutine)
        live.push_back({dst, t});
    }
    if (!f.coroutine)
      bind_reflection(v);
  }
  if (flag && !f.variadic)
    complete = argument(ir::I32);
  parameters_end = live.size();
  return complete;
}
} // namespace cf::front
