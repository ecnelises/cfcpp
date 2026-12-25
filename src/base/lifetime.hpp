#pragma once
#include "base/base.hpp"
#include <map>

namespace cf {
// An observer can identify an exception by its storage while it is live.
// Only log-local IDs cross the request boundary.
enum class ExceptionAction {
  Raise,
  Rethrow,
  RethrowPointer,
  Unwind,
  Defer,
  DeferredCleanup,
  Propagate,
  Dispatch,
  Handle,
  Leave,
  Release,
  Terminate
};

// One checked source run. A static decision may have zero or many dynamic
// observations. IDs refer only to this log, never to compiler addresses.
class LifetimeTrace {
public:
  enum class Kind {
    FullExpression,
    RangeScope,
    End,
    ReturnRead,
    Object,
    Exception
  };
  enum class Action {
    New,
    Placement,
    Construct,
    Start,
    Destroy,
    Reuse,
    Launder,
    Stale
  };
  struct Object {
    Action action;
    uint32_t previous, current;
    uint64_t offset, bytes;
    uint32_t storage = 0;
    string previous_type;
  };
  struct Exception {
    ExceptionAction action;
    uint32_t identity, depth;
    uint64_t thread;
    string function, target;
  };
  struct Event {
    Kind kind;
    Loc loc;
    string type;
    uint32_t cause = 0;
    uint64_t step = 0;
    int32_t value = 0;
    Object object{};
    Exception exception{};
  };
  explicit LifetimeTrace(uint32_t limit = 1000) : limit(limit) {}
  void reset();
  uint32_t schedule(const Loc &loc, const string &type, bool extended);
  void ended(uint32_t site, uint64_t step);
  void observe(const Loc &loc, uint64_t step, uint64_t owner, string_view type,
               Object object, string_view previous_type = {});
  void exception(ExceptionAction action, const Loc &loc, string_view type,
                 string_view function, unsigned depth, uint64_t thread,
                 uint64_t step, uint64_t owner, uint64_t offset);
  void return_read(const Loc &loc, uint64_t step, int32_t value);
  const auto &events() const { return log; }
  bool truncated() const { return overflow; }
  Json json(const Dialect &dialect) const;

private:
  uint32_t limit;
  bool overflow = false;
  vector<Event> log;
  struct Storage {
    uint32_t id, last = 0;
  };
  std::map<uint64_t, Storage> storage, exceptions;
  std::map<std::pair<uint64_t, uint32_t>, uint32_t> changes;
  struct Propagation {
    uint64_t frame;
    unsigned deferred_depth = 0;
  };
  std::map<uint64_t, vector<Propagation>> propagating;
  bool full();
};
} // namespace cf
