#include "ir/vm.hpp"
#include <algorithm>

namespace cf::ir {
// CFIR frames remain in a deque while calls are suspended. va_list cursors
// can therefore retain the identity of their argument vector across calls,
// context switches and other threads entering the same function.
void VM::enter(Thread &thread, const Function &f, vector<Value> args,
               int destination, const vector<string> *types) {
  if (int(thread.calls.size()) >= depth_limit)
    error("evaluation call depth exceeded", "E.vm.limit");
  if (strict && !f.constant && !thread.calls.empty())
    error("call to non-constexpr function '" + f.name + "'");
  if (args.size() < f.params.size() ||
      (!f.variadic && args.size() != f.params.size()))
    error("argument count mismatch for '" + f.name + "'");
  thread.trace.emplace_back(thread.calls.empty() ? Loc{} : loc, f.name);
  auto [it, fresh] = plans.try_emplace(&f);
  auto &plan = it->second;
  registers += fresh ? size_t(f.max_id()) + 1 : plan.types.size();
  if (registers > memory_limit / sizeof(Value))
    error("evaluation register limit exceeded", "E.vm.limit");
  if (fresh)
    plan = {f.types(), f.labels()};
  static const vector<string> empty;
  auto &frame = thread.calls.emplace_back();
  frame.function = &f;
  frame.plan = &plan;
  frame.args = std::move(args);
  frame.values.resize(plan.types.size());
  frame.slots.resize(plan.types.size());
  frame.variadic_types = types ? types : &empty;
  frame.destination = destination;
  frame.serial = next_serial++;
  if (evaluation_calls && thread.calls.size() > 1) {
    auto &calls = *evaluation_calls;
    auto depth = unsigned(thread.calls.size() - 1);
    calls.max_depth = std::max(calls.max_depth, depth);
    if (++calls.total <= EvaluationCalls::limit) {
      frame.observed_call = uint8_t(calls.total);
      calls.entries.push_back({loc, f.name, depth, steps});
    }
  }
}

VM::Value VM::invoke(const string &name, vector<Value> args) {
  if (!fns.contains(name))
    return builtin(name, args);
  // An exit callback may run on a worker with suspended caller frames.
  auto *caller = current;
  size_t depth = caller->calls.size();
  enter(*current, *fns.at(name), std::move(args));
  for (;;) {
    if (current == caller && current->calls.size() == depth)
      return current->result;
    if (current->calls.empty()) {
      finish_thread();
      switch_reason = current->finished ? "finish" : "finalize";
      schedule();
    } else if (steps >= slice)
      schedule();
    else
      execute_frame();
  }
}

void VM::join_result(Thread &thread, Value value) {
  if (thread.join_result.bits) {
    // The child may complete a blocked join. The result store belongs
    // to the joiner after it has acquired the child's clock.
    ServiceScope scope(service, thread.join_site);
    resolve(thread.join_result, 8, true, 8);
    put(thread.join_result, pack(value.bits, 8), value.origin);
    thread.join_result = {};
  }
  thread.waiting_for = 0;
}

void VM::finish_thread() {
  auto &thread = *current;
  if (!thread.finalizing && fns.contains("__cf_tls_fini")) {
    thread.finalizing = true;
    enter(thread, *fns.at("__cf_tls_fini"), {Value{0}});
    return;
  }
  for (auto &[name, base] : thread.locals)
    release(base);
  thread.locals.clear();
  if (thread.exception_state.bits)
    release(thread.exception_state.bits);
  if (thread.error_buffer.bits)
    release(thread.error_buffer.bits);
  thread.finished = true;
  if (auto detector = race_detector()) {
    ++detector->report.finished;
    if (thread.joined_by)
      detector->join(thread.joined_by, thread.id);
  }
  if (thread.joined_by)
    join_result(threads.at(thread.joined_by), thread.result);
}

void VM::pause_thread(string_view reason) {
  switch_reason = reason;
  slice = steps;
}

// Use round-robin as the default policy. Never sleep the host process on
// behalf of a guest. Advance a virtual offset to the next timeout if all
// runnable work is asleep, or by a bounded tick while a peer can run.
void VM::schedule() {
  auto previous = current->id;
  bool discard = current->finished && (current->joined_by || current->detached);
  bool runnable = false;
  uint64_t earliest = UINT64_MAX;
  for (auto &[id, t] : threads) {
    if (t.finished || t.waiting_for)
      continue;
    if (t.wake > time_offset)
      earliest = std::min(earliest, t.wake);
    else
      runnable = true;
  }
  if (earliest != UINT64_MAX)
    time_offset =
        runnable
            ? time_offset + std::min<uint64_t>(100000, earliest - time_offset)
            : earliest;
  // On creation, the parent would normally continue its time slice.
  // Present it first, then the runnable peers in round-robin order.
  auto reason = switch_reason;
  switch_reason = "quantum";
  bool observe = race_detector() != nullptr;
  auto it = reason == "create" ? threads.lower_bound(previous)
                               : threads.upper_bound(previous);
  vector<unsigned> ready;
  uint64_t next = 0;
  for (size_t i = 0; i < threads.size(); ++i, ++it) {
    if (it == threads.end())
      it = threads.begin();
    auto &t = it->second;
    if (t.finished || t.waiting_for || t.wake > time_offset)
      continue;
    if (!observe) {
      next = it->first;
      break;
    }
    ready.push_back(unsigned(it->first));
  }
  if (!ready.empty())
    next = choices->select_thread(reason, unsigned(previous), unsigned(steps),
                                  std::move(ready), loc);
  if (next) {
    current = &threads.at(next);
    current->wait_address = 0;
    if (discard)
      threads.erase(previous);
    auto quantum = observe ? choices->options.quantum : 256;
    slice = threads.size() == 1 ? UINT64_MAX : steps + quantum;
    return;
  }
  // Attribute a deadlock to the oldest thread still waiting for a
  // notification, then to a joiner if only joins remain. The last
  // thread to exhaust its quantum need not own the blocked operation.
  Thread *blocked = nullptr;
  for (auto &[id, thread] : threads) {
    if (thread.finished)
      continue;
    if (thread.wait_address) {
      blocked = &thread;
      break;
    }
    if (!blocked && thread.waiting_for)
      blocked = &thread;
  }
  if (blocked && blocked->blocked_at) {
    current = blocked;
    loc = current->blocked_at;
  }
  error("all guest threads are blocked", "E.vm.deadlock");
}

std::optional<VM::Value> VM::thread_call(const string &name,
                                         const vector<Value> &args) {
  if (name == "pthread_self" && args.empty())
    return current->id;
  if (name == "__cf_guard_owner" && args.empty()) {
    // The 32-bit guard reserves 0 and 2 for the empty and ready states.
    if (current->id > UINT32_MAX - 2)
      error("static initializer thread limit exceeded", "E.vm.limit");
    return current->id + 2;
  }
  if (name == "get_nprocs" && args.empty())
    return 1;
  if (name == "sched_yield" && args.empty()) {
    pause_thread("yield");
    return 0;
  }
  if (name == "__cf_wait_word" && args.size() == 3) {
    // The comparison and suspension are one guest operation. Rechecking
    // here handles a notification just before the OS wait would begin.
    resolve(args[0], 4, false, 4);
    auto delay = args[2].bits;
    if (!delay || unpack(args[0], 4) != uint32_t(args[1].bits))
      return 0;
    if (delay != UINT64_MAX && delay > uint64_t(INT64_MAX) - time_offset)
      error("timeout exceeds virtual clock range", "E.vm.limit");
    current->blocked_at = loc;
    current->wait_address = args[0].bits;
    current->wake = delay == UINT64_MAX ? delay : time_offset + delay;
    pause_thread("wait");
    return 0;
  }
  if (name == "__cf_wake_word" && args.size() == 1) {
    resolve(args[0], 4, false, 4);
    for (auto &[id, thread] : threads)
      if (thread.wait_address == args[0].bits) {
        thread.wait_address = 0;
        thread.wake = 0;
      }
    return 0;
  }
  if (name == "nanosleep" && args.size() == 2) {
    resolve(args[0], 16, false, 8);
    auto ns = args[0];
    ns.bits += 8;
    auto sec = unpack(args[0], 8), nano = unpack(ns, 8);
    if (nano >= 1000000000 || sec > uint64_t(INT64_MAX) / 1000000000) {
      file_error(22);
      return uint32_t(-1);
    }
    uint64_t delta = sec * 1000000000 + nano;
    if (delta > uint64_t(INT64_MAX) - time_offset)
      error("sleep exceeds virtual clock range", "E.vm.limit");
    current->wake = time_offset + delta;
    pause_thread("sleep");
    return 0;
  }
  if (name == "pthread_create" && args.size() == 4) {
    if (args[1].bits)
      return 22;
    if (threads.size() >= 128)
      return 11;
    auto start = args[2];
    if (!indirect.contains(start.bits) ||
        (checked && start.origin.owner != start.bits))
      ub("function-pointer", "invalid thread entry address");
    auto &fn = *indirect.at(start.bits);
    if (!fns.contains(fn.name) || fn.result != Ptr ||
        fn.params != vector<Type>{Ptr} || fn.variadic)
      ub("call-type", "thread entry must take and return a pointer");
    resolve(args[0], 8, true, 8);
    auto id = next_thread++;
    auto &child = threads[id];
    child.id = id;
    child.environment = current->environment;
    for (auto &d : mod.data)
      if (d.thread_storage) {
        auto base = template_data(d);
        child.locals.emplace(d.name, base);
        relocate(d, base);
      }
    enter(child, fn, {args[3]});
    put(args[0], pack(id, 8), {});
    if (auto detector = race_detector()) {
      detector->fork(current->id, id);
      pause_thread("create");
    } else
      slice = std::min(slice, steps + 256);
    return 0;
  }
  if ((name == "pthread_join" && args.size() == 2) ||
      (name == "pthread_detach" && args.size() == 1)) {
    auto id = args[0].bits;
    if (!threads.contains(id))
      return 3;
    auto &other = threads.at(id);
    if (other.detached || other.joined_by)
      return 22;
    if (name == "pthread_detach") {
      if (other.finished)
        threads.erase(id);
      else
        other.detached = true;
      return 0;
    }
    if (id == current->id)
      return 35;
    current->join_result = args[1];
    current->join_site = service;
    if (other.finished) {
      if (auto detector = race_detector())
        detector->join(current->id, id);
      join_result(*current, other.result);
      threads.erase(id);
    } else {
      other.joined_by = current->id;
      current->blocked_at = loc;
      current->waiting_for = id;
      pause_thread("join");
    }
    return 0;
  }
  // Native CFIR may be passed to cfcpp-vm. Its exit hook is already
  // invoked by the guest scheduler before the thread's data is released.
  if (((name == "__cxa_thread_atexit_impl" && args.size() == 3) ||
       (name == "_tlv_atexit" && args.size() == 2)) &&
      fns.contains("__cf_tls_fini") && args[0].bits == address("__cf_tls_fini"))
    return 0;
  return {};
}
} // namespace cf::ir
