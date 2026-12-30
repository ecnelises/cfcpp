#include "front/exception_pointer.hpp"
#include "front/lower.hpp"
#include "front/union.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
namespace {
// Propagation and the active handler belong to one thread. The termination
// handler belongs to the process. A retained exception can outlive its thread
// and travel to another one without moving or copying the payload.
constexpr int active = 8, uncaught = 16;
constexpr int disposer = 8, deallocator = 16, refs = 24, claimed = 28,
              payload = 32;
constexpr auto terminate_name = "__cf_eh_terminate";
constexpr auto state_name = "__cf_eh_state";
constexpr auto reserve_name = ".Lcf.eh.reserve";
constexpr auto release_name = ".Lcf.eh.release";
string destructor_name(Ty type) {
  return ".Lcf.eh.destroy." + hex_bytes(type->plain->name);
}
void terminate(Lower &l) {
  // A null slot selects the default handler. Use the same atomic state for
  // direct calls to terminate and for abandoned exception propagation.
  auto &b = l.b;
  int slot = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, terminate_name);
  int handler = b.emit(ir::AtomicLoad, ir::Ptr, {slot});
  int custom = b.label(), fallback = b.label();
  b.branch(l.cast(handler, ir::Ptr, ir::Bool), custom, fallback);
  b.mark(custom);
  b.emit(ir::Indirect, ir::Void, {handler});
  b.jump(fallback);
  b.mark(fallback);
  if (l.checked)
    l.external("__cf_terminate", ir::Void, {});
  else if (!l.ctx.opt.freestanding && !l.ctx.opt.nostdlib)
    l.external("abort", ir::Void, {});
  b.emit(ir::Trap);
}
int adjust_count(Lower &l, int p, int delta) {
  auto &b = l.b;
  auto old = b.emit(ir::Load, ir::I32, {p});
  auto next = b.emit(ir::Add, ir::I32, {old, b.literal(delta)});
  b.emit(ir::Store, ir::Void, {p, next});
  return next;
}
int adjust_references(Lower &l, int frame, int delta,
                      std::optional<ExceptionAction> rethrow = {}) {
  auto address = l.offset(frame, refs);
  if (l.eval) {
    int next = adjust_count(l, address, delta);
    if (rethrow)
      l.exception_point(*rethrow);
    return next;
  }
  auto &b = l.b;
  auto retry = b.label(), done = b.label();
  b.mark(retry);
  int current = b.emit(ir::AtomicLoad, ir::I32, {address});
  int next = b.emit(ir::Add, ir::I32, {current, b.literal(delta)});
  int observed = b.emit(ir::AtomicCompare, ir::I32, {address, current, next});
  if (rethrow)
    l.exception_point(*rethrow);
  b.branch(b.emit(ir::Eq, ir::Bool, {observed, current}), done, retry);
  b.mark(done);
  return next;
}
bool escapes(Expr e, Ty result) {
  if (!e)
    return false;
  if ((e->kind == N::Decl && !destruction_of(e->var->type).no_throw) ||
      (e->kind == N::Delete && e->text != "storage" &&
       !destruction_of(e->arg()->type->elem).no_throw) ||
      (e->type && e->type->object() && !e->lvalue && !e->xvalue &&
       !destruction_of(e->type).no_throw))
    return true;
  if (implicit_operation_throws(e, result))
    return true;
  if (e->kind == N::Throw || e->kind == N::Indirect || e->kind == N::New ||
      e->kind == N::Contract ||
      (e->kind == N::ExceptionOp && e->text == "rethrow") ||
      (e->kind == N::Cast && e->text == "dynamic" &&
       (e->lvalue || e->xvalue)) ||
      (e->kind == N::TypeId && !e->children.empty() &&
       e->arg()->kind == N::Deref))
    return true;
  if (e->fn && (e->kind == N::Call || e->kind == N::Construct) &&
      !e->fn->no_throw && (e->fn->is_virtual || e->fn->can_propagate))
    return true;
  for (auto child : e->children)
    if (escapes(child, result))
      return true;
  return false;
}
// Each throwing unit owns a process-wide pool. A slot becomes available
// only after destruction of the payload. If the pool fills, hosted programs
// can also keep records on the heap. The record carries its own releaser
// because the last exception_ptr may disappear in a different unit.
void native_state(Context &ctx, ir::Module &module, int stride) {
  module.data.push_back({".Lcf.eh.state", string(24, 0), 8, true});
  module.data.back().thread_storage = true;
  Lower state(ctx, module);
  state.out.name = state_name;
  state.out.result = ir::Ptr;
  state.out.weak = true;
  auto address =
      state.b.emit(ir::ThreadAddr, ir::Ptr, {}, 0, 0, ".Lcf.eh.state");
  state.b.emit(ir::Ret, ir::Void, {address});
  if (!stride)
    return;
  if (stride > (1 << 20))
    fail("exception object exceeds native implementation limit");
  int capacity = std::min(16, (1 << 20) / stride);
  module.data.push_back(
      {".Lcf.eh.pool", string(capacity * stride, 0), 16, true});
  Lower pool(ctx, module);
  pool.out.name = reserve_name;
  pool.out.result = ir::Ptr;
  pool.out.local = true;
  auto &b = pool.b;
  int base = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.eh.pool");
  int limit = pool.offset(base, capacity * stride);
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, base});
  int test = b.label(), step = b.label(), success = b.label(), full = b.label();
  b.jump(test);
  b.mark(test);
  int p = b.emit(ir::Load, ir::Ptr, {slot});
  int old = b.emit(ir::AtomicCompare, ir::I32,
                   {pool.offset(p, claimed), b.literal(0), b.literal(1)});
  b.branch(pool.cast(old, ir::I32, ir::Bool), step, success);
  b.mark(step);
  int next = pool.offset(p, stride);
  b.emit(ir::Store, ir::Void, {slot, next});
  b.branch(b.emit(ir::Eq, ir::Bool, {next, limit}), full, test);
  b.mark(success);
  b.emit(ir::Store, ir::Void,
         {pool.offset(p, deallocator), b.literal(0, ir::Ptr)});
  b.emit(ir::Ret, ir::Void, {p});
  b.mark(full);
  if (ctx.opt.freestanding || ctx.opt.nostdlib || ctx.opt.cross_linux) {
    b.emit(ir::Trap);
    return;
  }
  int storage = pool.external("malloc", ir::Ptr, {b.literal(stride, ir::U64)});
  int heap = b.label(), failed = b.label();
  b.branch(pool.cast(storage, ir::Ptr, ir::Bool), heap, failed);
  b.mark(failed);
  terminate(pool);
  b.mark(heap);
  int cleanup = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, ".Lcf.eh.free");
  b.emit(ir::Store, ir::Void, {pool.offset(storage, deallocator), cleanup});
  b.emit(ir::Ret, ir::Void, {storage});
  Lower release(ctx, module);
  release.out.name = ".Lcf.eh.free";
  release.out.local = true;
  release.out.params = {ir::Ptr};
  release.external("free", ir::Void, {release.b.emit(ir::Arg, ir::Ptr)});
  release.b.emit(ir::Ret);
}
void release_function(Context &ctx, ir::Module &module, bool eval) {
  Lower code(ctx, module, eval);
  code.out.name = release_name;
  code.out.params = {ir::Ptr};
  code.out.local = true;
  code.out.constant = true;
  auto &b = code.b;
  int p = b.emit(ir::Arg, ir::Ptr);
  int count = adjust_references(code, p, -1);
  int last = b.label(), destroy = b.label(), release = b.label(),
      done = b.label();
  b.branch(code.cast(count, ir::I32, ir::Bool), done, last);
  b.mark(last);
  int callback = b.emit(ir::Load, ir::Ptr, {code.offset(p, disposer)});
  b.branch(code.cast(callback, ir::Ptr, ir::Bool), destroy, release);
  b.mark(destroy);
  b.emit(ir::Indirect, ir::Void, {callback, code.offset(p, payload)});
  b.jump(release);
  b.mark(release);
  if (code.checked) {
    code.external("__cf_delete", ir::Void, {p});
    code.exception_point(ExceptionAction::Release);
  } else {
    int cleanup = b.emit(ir::Load, ir::Ptr, {code.offset(p, deallocator)});
    int heap = b.label(), pool = b.label();
    b.branch(code.cast(cleanup, ir::Ptr, ir::Bool), heap, pool);
    b.mark(heap);
    b.emit(ir::Indirect, ir::Void, {cleanup, p});
    b.jump(done);
    b.mark(pool);
    b.emit(ir::AtomicStore, ir::Void, {code.offset(p, claimed), b.literal(0)});
  }
  b.jump(done);
  b.mark(done);
  b.emit(ir::Ret);
}
} // namespace

void emit_exceptions(Context &ctx, ir::Module &module, bool eval) {
  if (!ctx.exceptions)
    return;
  module.data.push_back(
      {terminate_name, string(8, 0), 8, false, false, {}, true});
  // The body of a defaulted copy or move is a placeholder. Lower::transfer
  // emits its subobject calls during lowering, so walking children cannot
  // discover their effects. Use the computed exception specification here.
  for (auto &fn : ctx.functions)
    fn.can_propagate =
        !fn.no_throw && ((!fn.body && !fn.c_link) || fn.contracts ||
                         (fn.defaulted && transfer_member(fn)));
  bool changed;
  do {
    changed = false;
    for (auto &fn : ctx.functions) {
      if (!fn.can_propagate && !fn.no_throw && escapes(fn.body, fn.result)) {
        fn.can_propagate = true;
        changed = true;
      }
    }
  } while (changed);
  std::map<string, Ty> thrown;
  for (auto &e : ctx.nodes) {
    if (e.kind == N::New || e.kind == N::Coroutine) {
      for (string name : {"std::bad_alloc", "std::bad_array_new_length"}) {
        auto it = ctx.names.find(name);
        if (it != ctx.names.end() && !it->second->incomplete()) {
          it->second->needs_info = true;
          thrown.emplace(name, it->second);
        }
      }
    }
    Ty t = nullptr;
    if (e.kind == N::Throw && !e.children.empty())
      t = e.arg()->type->plain;
    else if (e.kind == N::Cast && e.text == "dynamic" &&
             (e.lvalue || e.xvalue) && ctx.names.contains("std::bad_cast"))
      t = ctx.names.at("std::bad_cast");
    else if (e.kind == N::TypeId && !e.children.empty() &&
             e.arg()->kind == N::Deref && ctx.names.contains("std::bad_typeid"))
      t = ctx.names.at("std::bad_typeid");
    if (t) {
      t->needs_info = true;
      thrown.emplace(t->name, t);
    }
  }
  int stride = 0;
  for (auto &[name, t] : thrown) {
    stride = std::max(stride, int(align_up(payload + t->size(), 16)));
    if (!t->object())
      continue;
    Lower thunk(ctx, module, eval);
    thunk.out.name = destructor_name(t);
    thunk.out.local = true;
    thunk.out.constant = true;
    thunk.out.params = {ir::Ptr};
    thunk.b.loc = t->record->loc;
    int value = thunk.b.emit(ir::Arg, ir::Ptr);
    thunk.destroy_parts(value, t, 0);
    thunk.b.emit(ir::Ret);
  }
  if (module.target.arch != Target::VM)
    native_state(ctx, module, stride);
  release_function(ctx, module, eval);
}
// Attach evidence to an operation already required by the exception ABI.
// Adding a trace must not introduce a call, a register use or a new
// scheduling point. Link and optimization carry the site with the instruction.
void Lower::exception_point(ExceptionAction action, string_view type,
                            const Loc &loc) {
  if (!checked || (eval ? !ctx.opt.semantics : !ctx.opt.lifetime))
    return;
  out.exception_sites.push_back({action, string(type), loc});
  out.code.back().exception_site = uint32_t(out.exception_sites.size());
}

int Lower::exception_state() { return external(state_name, ir::Ptr, {}); }
void Lower::release_exception(int frame) {
  external(release_name, ir::Void, {frame});
}
void Lower::end_handler(int frame, int old) {
  int state = exception_state();
  b.emit(ir::Store, ir::Void, {offset(state, active), old});
  release_exception(frame);
  exception_point(ExceptionAction::Leave);
}
void Lower::terminate_exception(int frame) {
  if (eval) {
    // A constant evaluation cannot consult the process termination
    // handler. Report the uncaught type, or the query diagnostic stored
    // in the standard reflection exception itself.
    auto descriptor = b.emit(ir::Load, ir::Ptr, {frame});
    exception_point(ExceptionAction::Terminate);
    if (auto it = ctx.names.find("std::meta::exception");
        it != ctx.names.end() && it->second->object() &&
        it->second->record->complete && it->second->record->polymorphic()) {
      auto type = it->second;
      for (auto method : type->record->methods) {
        if (!method->body || !method->constant ||
            method->name != "std::meta::exception::what" ||
            !method->params.empty() || !method->result->ptr())
          continue;
        auto target = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, info_symbol(type));
        int match = b.label(), other = b.label();
        b.branch(b.emit(ir::Eq, ir::Bool, {descriptor, target}), match, other);
        b.mark(match);
        auto message =
            external(method->symbol, ir::Ptr, {offset(frame, payload)});
        external("__cf_constexpr_error", ir::Void, {message});
        b.emit(ir::Trap);
        b.mark(other);
        break;
      }
    }
    auto name = b.emit(ir::Load, ir::Ptr, {offset(descriptor, 8)});
    external("__cf_constexpr_uncaught", ir::Void, {name});
    b.emit(ir::Trap);
    return;
  }
  // [except.terminate] The abandoned exception is considered handled
  // when the selected termination function is entered.
  int state = exception_state();
  b.emit(ir::Store, ir::Void, {offset(state, active), frame});
  exception_point(ExceptionAction::Terminate);
  adjust_count(*this, offset(state, uncaught), -1);
  terminate(*this);
}

// [except.ctor] Finish destroying the remaining bases, members and array
// elements after the first exception. Keep its frame out of the shared
// propagation slot while those destructors execute. The count still
// includes it, even if another exception is caught inside a destructor.
// A missing slot marks a nonthrowing boundary or an unwind in progress.
int Lower::begin_destruction(Ty type, bool protected_body) {
  if (!ctx.exceptions || unwinding ||
      (!protected_body && destruction_of(type).no_throw))
    return 0;
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, b.literal(0, ir::Ptr)});
  return slot;
}

void Lower::defer_exception(int pending) {
  int state = exception_state();
  int frame = b.emit(ir::Load, ir::Ptr, {state});
  int failed = b.label(), done = b.label();
  b.branch(cast(frame, ir::Ptr, ir::Bool), failed, done);
  b.mark(failed);
  b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
  if (pending) {
    int stop = b.label(), save = b.label();
    auto previous = b.emit(ir::Load, ir::Ptr, {pending});
    b.branch(cast(previous, ir::Ptr, ir::Bool), stop, save);
    b.mark(save);
    b.emit(ir::Store, ir::Void, {pending, frame});
    exception_point(ExceptionAction::Defer);
    b.jump(done);
    b.mark(stop);
  }
  terminate_exception(frame);
  b.mark(done);
}
void Lower::finish_destruction(int pending) {
  if (pending)
    b.emit(ir::Store, ir::Void,
           {exception_state(), b.emit(ir::Load, ir::Ptr, {pending})});
}
void Lower::propagate(int frame) {
  // A destructor may call other functions or throw and locally handle a
  // second exception. Keep this record in SSA until local unwinding ends.
  unwinding = true;
  size_t remaining = temp_limit.value_or(temps.size());
  auto end_temps = [&](size_t keep) {
    while (remaining > keep)
      end_lifetime(temps[--remaining]);
  };
  for (auto it = rollback.rbegin(); it != rollback.rend(); ++it) {
    end_temps(it->temporaries);
    if (auto allocation = std::get_if<Allocation>(&it->action))
      discard_allocation(*allocation);
    else {
      auto part = std::get<Subobject>(it->action);
      if (part.as_base)
        set_dynamic_type(part.address, part.type->record);
      destroy_parts(part.address, part.type, 0, part.as_base);
    }
  }
  end_temps(0);
  for (int partial : partial_exceptions)
    release_exception(partial);
  if (initializing_guard)
    publish_guard(false);
  cleanup(handlers.empty() ? 0 : handlers.back().keep);
  if (handlers.empty() || handlers.back().constructor_handler) {
    for (auto i = constructing.rbegin(); i != constructing.rend(); ++i) {
      if (i->as_base)
        set_dynamic_type(i->address, i->type->record);
      destroy(i->address, i->type, i->as_base);
    }
    if (coroutine.frame)
      free_coroutine();
  }
  unwinding = false;
  if (handlers.empty() &&
      (!source || source->no_throw || source->name == "main"))
    return terminate_exception(frame);
  b.emit(ir::Store, ir::Void, {exception_state(), frame});
  exception_point(handlers.empty() ? ExceptionAction::Propagate
                                   : ExceptionAction::Dispatch);
  if (!handlers.empty())
    b.jump(handlers.back().label);
  else if (out.result == ir::Void)
    b.emit(ir::Ret);
  else
    b.emit(ir::Ret, ir::Void, {b.literal(0, out.result)});
}
void Lower::check_exception() {
  int state = exception_state();
  int pending = b.emit(ir::Load, ir::Ptr, {state});
  int failed = b.label(), success = b.label();
  b.branch(cast(pending, ir::Ptr, ir::Bool), failed, success);
  b.mark(failed);
  b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
  propagate(pending);
  b.mark(success);
}
void Lower::throw_object(Ty type, Expr operand, Loc loc) {
  b.loc = loc;
  int frame;
  if (!checked)
    frame = external(reserve_name, ir::Ptr, {});
  else {
    int bytes = b.literal(payload + type->size(), ir::U64);
    frame = eval && type->object()
                ? external("__cf_eh_allocate$" + describe_type(module, type),
                           ir::Ptr, {bytes, b.literal(payload, ir::U64)})
                : external("__cf_eh_allocate", ir::Ptr, {bytes});
  }
  auto descriptor = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, info_symbol(type));
  b.emit(ir::Store, ir::Void, {frame, descriptor});
  int callback = type->object() ? b.emit(ir::Addr, ir::Ptr, {}, 0, 0,
                                         destructor_name(type))
                                : b.literal(0, ir::Ptr);
  b.emit(ir::Store, ir::Void, {offset(frame, disposer), b.literal(0, ir::Ptr)});
  partial_exceptions.push_back(frame);
  b.emit(ir::Store, ir::Void, {offset(frame, refs), b.literal(1)});
  auto slot = offset(frame, payload);
  if (operand)
    init(slot, type, operand);
  else {
    b.emit(ir::Fill, ir::Void, {slot, b.literal(0, ir::U8)}, type->size());
    if (type->object())
      set_dynamic_type(slot, type->record);
  }
  partial_exceptions.pop_back();
  b.emit(ir::Store, ir::Void, {offset(frame, disposer), callback});
  exception_point(ExceptionAction::Raise, type->name, loc);
  b.loc = loc;
  adjust_count(*this, offset(exception_state(), uncaught), 1);
  propagate(frame);
}
void Lower::throw_standard(string name, Loc loc) {
  if (!ctx.names.contains(name)) {
    terminate(*this);
    return;
  }
  throw_object(ctx.names.at(name), nullptr, loc);
}
int Lower::exception_operation(Expr e) {
  if (e->text == "get_terminate")
    return b.emit(ir::AtomicLoad, ir::Ptr,
                  {b.emit(ir::Addr, ir::Ptr, {}, 0, 0, terminate_name)});
  if (e->text == "set_terminate") {
    int handler = value(e->arg());
    return b.emit(
        ir::AtomicExchange, ir::Ptr,
        {b.emit(ir::Addr, ir::Ptr, {}, 0, 0, terminate_name), handler});
  }
  if (e->text == "count")
    return b.emit(ir::Load, ir::I32, {offset(exception_state(), uncaught)});
  if (e->text == "terminate") {
    terminate(*this);
    return 0;
  }
  int frame = e->text == "current" ? b.emit(ir::Load, ir::Ptr,
                                            {offset(exception_state(), active)})
                                   : value(e->arg());
  int valid = b.label(), done = b.label();
  b.branch(cast(frame, ir::Ptr, ir::Bool), valid, done);
  b.mark(valid);
  if (e->text == "rethrow") {
    adjust_references(*this, frame, 1, ExceptionAction::RethrowPointer);
    adjust_count(*this, offset(exception_state(), uncaught), 1);
    propagate(frame);
    b.mark(done);
    terminate(*this);
    return 0;
  }
  if (e->text == "release")
    release_exception(frame);
  else
    adjust_references(*this, frame, 1);
  b.jump(done);
  b.mark(done);
  return e->text == "current" ? frame : 0;
}
void Lower::throw_expression(Expr e) {
  if (!e->children.empty()) {
    throw_object(e->arg()->type->plain, e->arg(), e->loc);
    return;
  }
  int state = exception_state();
  int frame = b.emit(ir::Load, ir::Ptr, {offset(state, active)});
  int valid = b.label(), invalid = b.label();
  b.branch(cast(frame, ir::Ptr, ir::Bool), valid, invalid);
  b.mark(invalid);
  terminate(*this);
  b.mark(valid);
  adjust_references(*this, frame, 1, ExceptionAction::Rethrow);
  adjust_count(*this, offset(state, uncaught), 1);
  propagate(frame);
}

void Lower::contract(Expr e) {
  if (ctx.opt.contracts == ContractMode::Ignore)
    return;
  auto start = live.size();
  int dispatch = b.label(), done = b.label(), failed = b.label();
  // A predicate exception reaches an implicit local handler. The result
  // object and any completed constructor subobjects are still intact.
  auto outer = std::move(rollback);
  rollback.clear();
  handlers.push_back({dispatch, start});
  int ok = full_expression(e->arg());
  handlers.pop_back();
  rollback = std::move(outer);
  b.branch(ok, done, failed);
  b.mark(failed);
  violation(e, false);
  b.jump(done);

  // [basic.contract.eval] Make the escaping exception available to
  // current_exception and throw until the violation handler returns.
  b.mark(dispatch);
  int state = exception_state();
  int frame = b.emit(ir::Load, ir::Ptr, {state});
  b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
  int link = offset(state, active);
  int old = b.emit(ir::Load, ir::Ptr, {link});
  b.emit(ir::Store, ir::Void, {link, frame});
  adjust_count(*this, offset(state, uncaught), -1);
  live.push_back({frame, nullptr, nullptr, false, old});
  violation(e, true);
  cleanup(start);
  live.resize(start);
  b.jump(done);
  b.mark(done);
}

void Lower::try_block(Expr e) {
  int dispatch = b.label(), done = b.label();
  size_t start = live.size();
  bool constructor = e->text == "function" && source && source->ctor;
  handlers.push_back({dispatch, start, constructor});
  statement(e->arg());
  handlers.pop_back();
  // [except.ctor] An exception reaching a constructor handler has
  // already destroyed every completed subobject. Do not destroy them
  // again on a rethrow, a replacement exception or a failed match.
  vector<Subobject> completed;
  if (constructor)
    completed.swap(constructing);
  b.jump(done);
  b.mark(dispatch);
  int state = exception_state();
  int frame = b.emit(ir::Load, ir::Ptr, {state});
  b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
  int descriptor = b.emit(ir::Load, ir::Ptr, {frame});
  int value = offset(frame, payload);
  bool catch_all = false;
  for (size_t i = 1; i < e->children.size(); ++i) {
    auto handler = e->arg(i);
    auto var = handler->var;
    b.loc = handler->loc;
    int next = b.label(), matched = 0;
    if (var) {
      int hit = b.label();
      matched = external(".Lcf.rtti.find", ir::Ptr,
                         {descriptor, value, place(handler->arg(1))});
      if (pointer_handler(var->type))
        matched = convert_pointer_exception(*this, var->type, matched,
                                            descriptor, value, hit, next);
      else {
        b.branch(cast(matched, ir::Ptr, ir::Bool), hit, next);
        b.mark(hit);
      }
      auto caught = var->type->ref() ? var->type->elem : var->type;
      if (caught->object())
        matched = dynamic_target(matched, caught);
    } else
      catch_all = true;
    int dest = 0;
    if (var) {
      if (var->type->ref())
        locals[var] = matched;
      else {
        dest = allocate(var->type);
        locals[var] = dest;
        if (checked && var->indeterminate)
          external("__cf_indeterminate", ir::Void, {dest});
        if (var->type->object()) {
          // [except.terminate] A failure during parameter initialization
          // cannot reach a surrounding handler. Keep the original
          // exception uncaught until initialization succeeds.
          int failed = b.label(), ready = b.label();
          auto keep = temps.size();
          auto outer = std::move(rollback);
          rollback.clear();
          handlers.push_back({failed, start});
          bound[handler->arg(2)] = matched;
          init(dest, var->type, handler->arg(3));
          bound.erase(handler->arg(2));
          completed_part(dest, var->type);
          finish_temps(keep);
          handlers.pop_back();
          rollback = std::move(outer);
          b.jump(ready);
          b.mark(failed);
          int pending = b.emit(ir::Load, ir::Ptr, {state});
          b.emit(ir::Store, ir::Void, {state, b.literal(0, ir::Ptr)});
          terminate_exception(pending);
          b.mark(ready);
        } else
          store(dest, load(matched, var->type), var->type);
      }
    }
    // [except.handle] Activate the handler after its parameter is ready.
    auto link = offset(state, active);
    int old = b.emit(ir::Load, ir::Ptr, {link});
    b.emit(ir::Store, ir::Void, {link, frame});
    exception_point(ExceptionAction::Handle, var ? var->type->name : "...",
                    handler->loc);
    adjust_count(*this, offset(state, uncaught), -1);
    if (source && source->jumps)
      jump_depth[handler] = start;
    live.push_back({frame, nullptr, nullptr, false, old});
    if (dest)
      live.push_back({dest, var->type});
    // An exception that escapes the promise's handler suspends the
    // coroutine at its final suspend point. Keep the promise and parameter
    // copies alive until the owner destroys the frame.
    bool unhandled = coroutine.exceptional_final && source &&
                     source->coroutine->unhandled == handler->arg();
    if (unhandled)
      handlers.push_back({coroutine.exceptional_final, start});
    statement(handler->arg());
    if (unhandled)
      handlers.pop_back();
    cleanup(start);
    live.resize(start);
    b.jump(done);
    if (var)
      b.mark(next);
  }
  if (!catch_all)
    propagate(frame);
  if (constructor)
    completed.swap(constructing);
  b.mark(done);
}
} // namespace cf::front
