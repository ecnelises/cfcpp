#include "base/lifetime.hpp"
#include "base/utf8.hpp"

namespace cf {
void LifetimeTrace::reset() {
  log.clear();
  storage.clear();
  changes.clear();
  exceptions.clear();
  propagating.clear();
  overflow = false;
}
bool LifetimeTrace::full() {
  if (log.size() < limit)
    return false;
  overflow = true;
  return true;
}
uint32_t LifetimeTrace::schedule(const Loc &loc, const string &type,
                                 bool extended) {
  if (full())
    return 0;
  log.push_back(
      {extended ? Kind::RangeScope : Kind::FullExpression, loc, type});
  return uint32_t(log.size());
}
void LifetimeTrace::ended(uint32_t site, uint64_t step) {
  if (!site || site > log.size() || full())
    return;
  const auto &decision = log[site - 1];
  log.push_back({Kind::End, decision.loc, decision.type, site, step});
}
void LifetimeTrace::return_read(const Loc &loc, uint64_t step, int32_t value) {
  if (!full())
    log.push_back({Kind::ReturnRead, loc, "i32", 0, step, value});
}
namespace {
string type_name(string_view id) {
  // A hand-written image can use another spelling. Observation must
  // never turn a guest result into a decoder failure.
  if (id.size() % 2 == 0 &&
      id.find_first_not_of("0123456789abcdef") == string_view::npos) {
    auto name = unhex(id);
    if (valid_utf8(name))
      return name;
  }
  return string(id);
}

void describe_exception(Json &row, const LifetimeTrace::Event &event) {
  auto &e = event.exception;
  using enum ExceptionAction;
  string_view kind, rule;
  switch (e.action) {
  case Raise:
    kind = "exception.throw";
    rule = "except.throw";
    break;
  case Rethrow:
    kind = "exception.rethrow";
    rule = "except.throw";
    break;
  case RethrowPointer:
    kind = "exception.rethrow-pointer";
    rule = "propagation";
    break;
  case Defer:
    kind = "exception.defer";
    rule = "except.ctor";
    break;
  case DeferredCleanup:
  case Unwind:
    kind = "exception.unwind";
    rule = "except.ctor";
    row["storage"] = event.object.storage;
    row["offset"] = to_string(event.object.offset);
    break;
  case Propagate:
    kind = "exception.propagate";
    rule = "except.throw";
    break;
  case Dispatch:
    kind = "exception.dispatch";
    rule = "except.handle";
    break;
  case Handle:
    kind = "exception.catch";
    rule = "except.handle";
    break;
  case Leave:
    kind = "exception.leave";
    rule = "except.handle";
    break;
  case Release:
    kind = "exception.release";
    rule = "except.throw";
    break;
  case Terminate:
    kind = "exception.terminate";
    rule = "except.terminate";
    break;
  }
  row["kind"] = kind;
  row["rule"] = rule;
  row["exception_id"] = e.identity;
  row["thread"] = int64_t(e.thread);
  row["depth"] = e.depth;
  row["function"] = e.function;
  if (!e.target.empty())
    row["target_type"] = e.target;
  if (event.cause)
    row["cause"] = event.cause;
}

void describe_object(Json &row, const LifetimeTrace::Object &object) {
  using enum LifetimeTrace::Action;
  string_view kind = "object.begin", rule = "basic.life", operation;
  switch (object.action) {
  case New:
    operation = "new";
    break;
  case Placement:
    operation = "placement-new";
    break;
  case Construct:
    operation = "construct-at";
    break;
  case Start:
    operation = "start-lifetime-as";
    rule = "obj.lifetime";
    break;
  case Destroy:
    kind = "object.end";
    operation = "destroy";
    break;
  case Reuse:
    kind = "object.end";
    operation = "storage-reuse";
    break;
  case Launder:
    kind = "pointer.launder";
    operation = "launder";
    rule = "ptr.launder";
    break;
  case Stale:
    kind = "pointer.stale";
    operation = "access";
    break;
  }
  row["kind"] = kind;
  row["operation"] = operation;
  row["rule"] = rule;
  row["storage"] = object.storage;
  row["offset"] = to_string(object.offset);
  row["bytes"] = to_string(object.bytes);
  row["generation"] = object.current;
  if (object.previous)
    row["previous_generation"] = object.previous;
  if (!object.previous_type.empty()) {
    row["previous_type"] = object.previous_type;
    row["transparent"] = object.previous == object.current;
  }
}
} // namespace

void LifetimeTrace::observe(const Loc &loc, uint64_t step, uint64_t owner,
                            string_view type, Object object,
                            string_view previous_type) {
  if (full())
    return;
  auto &slot = storage.try_emplace(owner, Storage{uint32_t(storage.size() + 1)})
                   .first->second;
  object.storage = slot.id;
  object.previous_type = type_name(previous_type);
  auto action = object.action;
  // Independent slots in the same allocation have separate histories.
  // A stale access points at the operation that invalidated its binding.
  auto before = object.previous, after = object.current;
  auto key = action == Action::Launder || !before ? after : before;
  auto cause = key ? changes[{owner, key}] : 0;
  auto name = type_name(type);
  if (name.empty() && cause)
    name = log[cause - 1].type;
  log.push_back(
      {Kind::Object, loc, std::move(name), cause, step, 0, std::move(object)});
  if (action != Action::Launder && action != Action::Stale) {
    auto id = uint32_t(log.size());
    if (before)
      changes[{owner, before}] = id;
    if (after)
      changes[{owner, after}] = id;
  }
}

void LifetimeTrace::exception(ExceptionAction action, const Loc &loc,
                              string_view type, string_view function,
                              unsigned depth, uint64_t thread, uint64_t step,
                              uint64_t owner, uint64_t offset) {
  using enum ExceptionAction;
  // Retained exceptions can be rethrown on a different thread. The
  // object ID follows the allocation, the stack follows propagation.
  // A destructor can throw and handle a second exception on that stack.
  if (overflow)
    return;
  auto &stack = propagating[thread];
  if (action == DeferredCleanup) {
    // Finishing the remaining siblings after a throwing destructor
    // can call another function with its own normal cleanup.
    if (stack.empty() || stack.back().deferred_depth != depth)
      return;
    action = Unwind;
  }
  if (action == Unwind && stack.empty())
    return;
  auto frame = action == Unwind ? stack.back().frame : owner;
  // A failed construction releases a slot before an exception exists.
  if (action != Raise && !exceptions.contains(frame))
    return;
  if (full())
    return;
  auto &slot = exceptions[frame];
  if (action == Raise)
    slot = {uint32_t(log.size() + 1)};
  if (action == Raise || action == Rethrow || action == RethrowPointer)
    stack.push_back({frame});
  if (!stack.empty() && stack.back().frame == frame) {
    if (action == Defer)
      stack.back().deferred_depth = depth;
    else if (action == Propagate || action == Dispatch)
      stack.back().deferred_depth = 0;
    else if (action == Handle || action == Terminate)
      stack.pop_back();
  }
  auto name = action == Raise ? string(type) : log[slot.id - 1].type;
  Event event{Kind::Exception, loc, std::move(name), slot.last, step};
  event.exception = {action, slot.id, depth, thread, string(function), {}};
  if (action == Handle || action == Unwind)
    event.exception.target = type;
  if (action == Unwind) {
    auto &object =
        storage.try_emplace(owner, Storage{uint32_t(storage.size() + 1)})
            .first->second;
    event.object.storage = object.id;
    event.object.offset = offset;
  }
  log.push_back(std::move(event));
  slot.last = uint32_t(log.size());
  if (action == Release)
    exceptions.erase(frame);
}

Json LifetimeTrace::json(const Dialect &dialect) const {
  Json::Array list;
  for (auto &event : log) {
    Json row{{"id", int64_t(list.size() + 1)},
             {"location", event.loc.json()},
             {"type", event.type}};
    if (event.step) {
      row["phase"] = "vm";
      row["step"] = to_string(event.step);
      if (event.kind == Kind::Exception)
        describe_exception(row, event);
      else if (event.kind == Kind::Object) {
        describe_object(row, event.object);
        if (event.cause)
          row["cause"] = event.cause;
      } else if (event.kind == Kind::End) {
        row["kind"] = "lifetime.end";
        row["cause"] = event.cause;
      } else {
        row["kind"] = "return.read";
        row["decimal"] = to_string(event.value);
      }
    } else {
      row["phase"] = "lower";
      row["kind"] = "range.temporary";
      row["rule"] = "class.temporary";
      row["cleanup"] =
          event.kind == Kind::RangeScope ? "range-scope" : "full-expression";
    }
    list.push_back(std::move(row));
  }
  return dialect.describe({{"format", "cfcpp.lifetime/1"},
                           {"draft", dialect.draft()},
                           {"target", "vm"},
                           {"truncated", overflow},
                           {"events", std::move(list)}});
}
} // namespace cf
