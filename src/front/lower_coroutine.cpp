#include "front/lower.hpp"
#include <climits>

namespace cf::front {
namespace {
// Keep these offsets in sync with std::__cf::CoroutineFrame.
constexpr int state_offset = 8, final_offset = 12, promise_offset = 16;
struct FrameLayout {
  uint64_t bytes = promise_offset;
  int reserve(int size, int alignment) {
    auto offset = align_up(bytes, alignment);
    bytes = offset + size;
    if (size <= 0 || alignment > 4096 || bytes > INT_MAX / 2)
      fail(Loc{}, "unsupported coroutine frame size or alignment",
           "E.coroutine.frame");
    return int(offset);
  }
};

// After adding resume and cancellation edges, a register used across a
// suspension no longer dominates every use. Save precisely those results
// in the frame. Addresses of automatic objects can escape, so all such
// objects receive persistent storage regardless of their direct uses.
void persist(Lower &lower, FrameLayout &layout) {
  auto &fn = lower.out;
  auto &b = lower.b;
  auto frame = lower.coroutine.frame;
  ir::Graph flow(fn);
  auto types = fn.types();
  vector<int> block(types.size()), saved(types.size());
  for (size_t i = 0; i < fn.code.size(); ++i)
    if (auto dst = fn.code[i].dst)
      block[dst] = flow.which[i];
  auto reload = [&](int id, size_t i) {
    return flow.blocks[flow.which[i]].live &&
           !flow.dominates(block[id], flow.which[i]);
  };
  for (size_t i = 0; i < fn.code.size(); ++i)
    for (int src : fn.code[i].args)
      if (!saved[src] && reload(src, i)) {
        int size = ir::size(types[src]);
        saved[src] = layout.reserve(size, size);
      }
  auto original = std::move(fn.code);
  fn.code.clear();
  for (size_t i = 0; i < original.size(); ++i) {
    auto &x = original[i];
    b.loc = x.loc;
    int dst = x.dst;
    for (int &src : x.args)
      if (saved[src] && reload(src, i)) {
        src = b.emit(ir::Load, types[src], {lower.offset(frame, saved[src])});
        // An internal spill restores the register including its byte state.
        if (lower.checked && fn.code.back().type == ir::U8)
          fn.code.back().byte_transfer = true;
      }
    if (x.op == ir::Alloc && !lower.coroutine.transient.contains(dst)) {
      if (lower.checked) {
        // Give each execution of a declaration a fresh guest identity.
        // Ending the lifetime of one slot must not invalidate its siblings.
        x.op = ir::Call;
        x.symbol = "__cf_coro_slot";
        x.args = {frame, b.literal(dst), b.literal(x.imm, ir::U64)};
      } else {
        x.op = ir::Add;
        x.args = {frame, b.literal(layout.reserve(x.imm, x.extra), ir::I64)};
      }
      x.imm = x.extra = 0;
    }
    fn.code.push_back(std::move(x));
    if (dst && saved[dst])
      b.emit(ir::Store, ir::Void, {lower.offset(frame, saved[dst]), dst});
  }
}
} // namespace

void Lower::free_coroutine() {
  auto deallocate = source->coroutine->deallocate;
  vector<int> args{coroutine.frame};
  if (deallocate && deallocate->params.size() == 2)
    args.push_back(b.emit(ir::Load, ir::U64,
                          {offset(coroutine.frame, coroutine.size_offset)}));
  if (checked)
    external("__cf_coro_detach", ir::Void, {coroutine.frame});
  if (deallocate)
    external(deallocate->symbol, ir::Void, std::move(args));
  else
    external(checked ? "__cf_delete" : "free", ir::Void, {coroutine.frame});
}

void Lower::coroutine_return(Expr e) {
  if (e->children.empty()) {
    // Falling off the end requires a return_void member.
    guard(2, e->loc);
    b.emit(ir::Trap);
    return;
  }
  for (auto op : e->children)
    full_expression(op);
  cleanup(coroutine.keep);
  b.jump(coroutine.final);
}

int Lower::await_expression(Expr e, bool address, int destination) {
  auto &state = coroutine;
  auto frame = state.frame;
  bool initial = e->text == "initial" && state.handle_initial;
  Destination handler{};
  if (initial) {
    // An exception before the initial await_resume propagates directly.
    handler = handlers.back();
    handlers.pop_back();
  }
  int awaiter = place(e->arg(0));
  locals[e->var] = awaiter;
  int ready = full_expression(e->arg(1));
  int suspend = b.label(), resume = b.label(), cancel = b.label();
  b.branch(ready, resume, suspend);
  b.mark(suspend);
  state.points.push_back({resume, cancel});
  b.loc = e->loc;
  b.emit(ir::Store, ir::Void,
         {offset(frame, state_offset), b.literal(state.points.size())});
  if (e->text == "final")
    b.emit(ir::Store, ir::Void, {offset(frame, final_offset), b.literal(1)});
  // await_suspend can synchronously resume or destroy this coroutine.
  // Argument temporaries and the handle returned to this invocation must
  // survive independently of the frame, even if another step re-enters
  // the same suspension point before this call returns.
  auto begin = out.code.size();
  int handle = locals[source->coroutine->handle] = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {handle, frame});
  int result = full_expression(e->arg(2));
  for (size_t i = begin; i < out.code.size(); ++i)
    if (out.code[i].op == ir::Alloc)
      state.transient.insert(out.code[i].dst);
  if (e->arg(2)->type->k == K::Bool) {
    int leave = b.label();
    b.branch(result, leave, resume);
    b.mark(leave);
  }
  // Returning the successor address unwinds the step invocation before
  // control reaches the successor. It may immediately destroy this frame.
  int successor = e->arg(2)->type->ptr() ? result : b.literal(0, ir::Ptr);
  if (checked && e->arg(2)->type->ptr())
    b.emit(ir::Guard, ir::Void, {cast(successor, ir::Ptr, ir::Bool)}, 3);
  b.emit(ir::Ret, ir::Void, {successor});

  // Destroying a suspended frame leaves the full-expression without
  // evaluating await_resume. Its partially evaluated temporaries precede
  // the enclosing local variables in destruction order.
  b.mark(cancel);
  auto pending = temps;
  finish_temps();
  cleanup(0);
  temps = std::move(pending);
  b.jump(state.release);

  b.mark(resume);
  b.emit(ir::Store, ir::Void, {offset(frame, state_offset), b.literal(0)});
  if (initial)
    handlers.push_back(handler);
  auto expression = e->arg(3);
  if (destination) {
    init(destination, e->type, expression);
    return destination;
  }
  return address ? place(expression) : value(expression);
}

void Lower::outline_coroutine(Function &f) {
  auto &info = *f.coroutine;
  auto &state = coroutine;
  auto body = f.body;
  auto promise = info.promise->type;
  FrameLayout layout;
  layout.reserve(promise->size(), promise->align());

  // Emit two ordinary CFIR functions. The public entry allocates the
  // state, passes argument values, and returns the result of get_return_object.
  // The private step function runs initialization, resumption and destruction.
  ir::Module separate;
  separate.target = module.target;
  separate.dialect = module.dialect;
  Lower wrapper(ctx, separate);
  wrapper.source = &f;
  auto &entry = wrapper.out;
  entry.name = out.name;
  entry.result = out.result;
  entry.local = out.local;
  entry.weak = out.weak;
  entry.library = out.library;
  auto &start = wrapper.b;
  start.loc = f.loc;
  out.name += ".coro.step";
  out.local = true;
  out.weak = false;
  out.result = ir::Ptr;
  out.params = {ir::Ptr, ir::I32};
  state.frame = b.emit(ir::Arg, ir::Ptr, {}, 0);
  state.action = b.emit(ir::Arg, ir::I32, {}, 1);
  state.final = b.label();
  state.release = b.label();
  int dispatch = b.label(), begin = b.label();
  b.jump(dispatch);
  b.mark(begin);

  auto arg = [&](ir::Type type) {
    int number = entry.params.size();
    entry.params.push_back(type);
    return start.emit(ir::Arg, type, {}, number);
  };
  int result_slot = 0;
  if (f.result->indirect_value())
    result_slot = arg(ir::Ptr);
  else if (entry.result != ir::Void) {
    auto size = ir::size(entry.result);
    result_slot = start.alloc(size, size);
    start.emit(ir::Store, ir::Void,
               {result_slot, start.literal(0, entry.result)});
  }
  wrapper.result_address = f.result->indirect_value() ? result_slot : 0;
  if (f.implicit_object()) {
    wrapper.object = arg(ir::Ptr);
    auto self = wrapper.locals[f.self] = start.alloc(8, 8);
    start.emit(ir::Store, ir::Void, {self, wrapper.object});
  }
  for (auto param : f.params) {
    auto type = param->type;
    if (checked && type->indirect_value() && param->indeterminate)
      entry.indeterminate_params.push_back(int(entry.params.size()));
    int incoming = arg(type->ir_type());
    if (type->ref() || type->indirect_value())
      wrapper.locals[param] = incoming;
    else {
      int slot = wrapper.locals[param] = wrapper.allocate(type);
      wrapper.store(slot, incoming, type);
    }
  }
  // Check the original parameters before allocating the coroutine
  // frame. Resumptions and cancellation do not re-enter this wrapper.
  wrapper.preconditions();
  size_t patch = entry.code.size();
  int bytes = start.literal(0, ir::U64);
  int frame;
  if (info.allocate) {
    auto size = wrapper.locals[info.frame_size] = start.alloc(8, 8);
    start.emit(ir::Store, ir::Void, {size, bytes});
    frame = wrapper.full_expression(info.allocate);
  } else
    frame = start.emit(ir::Call, ir::Ptr, {bytes}, 0, 0,
                       checked ? "__cf_new" : "malloc");
  int ok = start.label(), failure = start.label();
  start.branch(start.emit(ir::Cast, ir::Bool, {frame}), ok, failure);
  start.mark(failure);
  if (info.failure)
    wrapper.statement(info.failure);
  else if (ctx.exceptions && ctx.names.contains("std::bad_alloc"))
    wrapper.throw_standard("std::bad_alloc", f.loc);
  else
    start.emit(ir::Trap);
  start.mark(ok);
  if (checked)
    wrapper.external("__cf_coro_attach", ir::Void, {frame, bytes});
  auto save = [&](int at, int value) {
    int dest =
        at ? start.emit(ir::Add, ir::Ptr, {frame, start.literal(at, ir::I64)})
           : frame;
    start.emit(ir::Store, ir::Void, {dest, value});
  };
  save(0, start.emit(ir::Addr, ir::Ptr, {}, 0, 0, out.name));
  save(state_offset, start.literal(0));
  save(final_offset, start.literal(0));
  if (info.deallocate && info.deallocate->params.size() == 2) {
    state.size_offset = layout.reserve(8, 8);
    save(state.size_offset, bytes);
  }
  auto pass = [&](ir::Type type, int value) {
    int at = layout.reserve(ir::size(type), ir::size(type));
    save(at, value);
    return b.emit(ir::Load, type, {offset(state.frame, at)});
  };
  if (result_slot)
    result_address = pass(ir::Ptr, result_slot);
  if (f.implicit_object()) {
    object = pass(ir::Ptr, wrapper.object);
    locals[f.self] = b.alloc(8, 8);
    b.emit(ir::Store, ir::Void, {locals.at(f.self), object});
  }
  for (auto param : f.params) {
    auto type = param->type;
    int incoming = wrapper.locals.at(param);
    if (!type->ref() && !type->indirect_value())
      incoming = wrapper.load(incoming, type);
    auto value = pass(type->ir_type(), incoming);
    if (checked && transfer_byte(type))
      out.code.back().byte_transfer = true;
    if (type->ref()) {
      locals[param] = value;
      continue;
    }
    auto dst = locals[param] = allocate(type);
    if (checked && param->indeterminate)
      external("__cf_indeterminate", ir::Void, {dst});
    if (type->object())
      transfer(dst, value, type, false, true, type->is_const, false, info.body);
    else
      store(dst, value, type);
    live.push_back({dst, type});
  }
  state.promise = locals[info.promise] = offset(state.frame, promise_offset);
  init(state.promise, promise, info.promise->init);
  live.push_back({state.promise, promise});
  finish_temps();
  state.keep = live.size();
  if (result_address)
    init(result_address, f.result, info.result);
  else
    value(info.result);
  finish_temps();

  auto fallthrough = info.fallthrough;
  Node missing{N::CoReturn, body->loc};
  if (fallthrough->kind == N::Empty)
    fallthrough = &missing;
  Node execution{
      N::Block, body->loc, nullptr, {info.initial, info.body, fallthrough}};
  if (ctx.exceptions) {
    Node handler{N::Handler, body->loc, nullptr, {info.unhandled}};
    Node attempt{N::Try, body->loc, nullptr, {&execution, &handler}};
    state.handle_initial = true;
    state.exceptional_final = b.label();
    try_block(&attempt);
  } else
    statement(&execution);
  b.jump(state.final);
  b.mark(state.final);
  full_expression(info.final);
  cleanup(0);
  b.jump(state.release);
  if (state.exceptional_final) {
    b.mark(state.exceptional_final);
    int invalid = b.label(), cancel = b.label();
    state.points.push_back({invalid, cancel});
    b.emit(ir::Store, ir::Void,
           {offset(state.frame, state_offset), b.literal(state.points.size())});
    b.emit(ir::Store, ir::Void,
           {offset(state.frame, final_offset), b.literal(1)});
    b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Ptr)});
    b.mark(invalid);
    b.emit(ir::Trap);
    b.mark(cancel);
    cleanup(0);
    b.jump(state.release);
  }
  b.mark(state.release);
  free_coroutine();
  b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Ptr)});
  for (auto &[label, id] : labels)
    if (!defined.contains(label))
      fail(f.loc, "undefined label '" + label + "'", "E.jump");

  b.mark(dispatch);
  int index = b.emit(ir::Load, ir::I32, {offset(state.frame, state_offset)});
  int step = b.label();
  b.branch(b.emit(ir::Eq, ir::Bool, {state.action, b.literal(0)}), begin, step);
  b.mark(step);
  int destroy = b.emit(ir::Eq, ir::Bool, {state.action, b.literal(2)});
  b.emit(ir::Store, ir::Void,
         {offset(state.frame, state_offset), b.literal(0)});
  for (size_t i = 0; i < state.points.size(); ++i) {
    int hit = b.label(), next = b.label();
    b.branch(b.emit(ir::Eq, ir::Bool, {index, b.literal(i + 1)}), hit, next);
    b.mark(hit);
    b.branch(destroy, state.points[i].cancel, state.points[i].resume);
    b.mark(next);
  }
  b.emit(ir::Trap);

  persist(*this, layout);
  entry.code.at(patch).imm = layout.bytes;
  // An eager coroutine can transfer from its initial invocation, too.
  int next_slot = start.alloc(8, 8);
  int successor =
      start.emit(ir::Call, ir::Ptr, {frame, start.literal(0)}, 0, 0, out.name);
  start.emit(ir::Store, ir::Void, {next_slot, successor});
  int test = start.label(), advance = start.label(), done = start.label();
  start.mark(test);
  int next = start.emit(ir::Load, ir::Ptr, {next_slot});
  start.branch(start.emit(ir::Cast, ir::Bool, {next}), advance, done);
  start.mark(advance);
  if (checked) {
    auto field = [&](int offset) {
      auto addr =
          start.emit(ir::Add, ir::Ptr, {next, start.literal(offset, ir::I64)});
      return start.emit(ir::Load, ir::I32, {addr});
    };
    start.emit(
        ir::Guard, ir::Void,
        {start.emit(ir::Gt, ir::Bool, {field(state_offset), start.literal(0)})},
        3);
    start.emit(
        ir::Guard, ir::Void,
        {start.emit(ir::Eq, ir::Bool, {field(final_offset), start.literal(0)})},
        3);
  }
  int target = start.emit(ir::Load, ir::Ptr, {next});
  int following =
      start.emit(ir::Indirect, ir::Ptr, {target, next, start.literal(1)});
  start.emit(ir::Store, ir::Void, {next_slot, following});
  start.jump(test);
  start.mark(done);
  if (ctx.exceptions && f.has_postconditions())
    wrapper.check_exception();
  int result = entry.result == ir::Void
                   ? 0
                   : start.emit(ir::Load, entry.result, {result_slot});
  if (wrapper.result_address)
    wrapper.completed_part(wrapper.result_address, f.result);
  wrapper.postconditions(result);
  if (!result)
    start.emit(ir::Ret);
  else
    start.emit(ir::Ret, ir::Void, {result});
  for (auto &data : separate.data)
    module.data.push_back(std::move(data));
  // Appending may invalidate the current output reference.
  module.functions.push_back(std::move(entry));
}
} // namespace cf::front
