#pragma once
#include "base/base.hpp"

namespace cf {
// One checked source run. A static decision may have zero or many dynamic
// observations. IDs refer only to this log, never to compiler addresses.
class LifetimeTrace {
public:
  enum class Kind { FullExpression, RangeScope, End, ReturnRead };
  struct Event {
    Kind kind;
    Loc loc;
    string type;
    uint32_t cause = 0;
    uint64_t step = 0;
    int32_t value = 0;
  };
  explicit LifetimeTrace(uint32_t limit = 1000) : limit(limit) {}
  void reset();
  uint32_t schedule(const Loc &loc, const string &type, bool extended);
  void ended(uint32_t site, uint64_t step);
  void return_read(const Loc &loc, uint64_t step, int32_t value);
  const auto &events() const { return log; }
  bool truncated() const { return overflow; }
  Json json(const Dialect &dialect) const;

private:
  uint32_t limit;
  bool overflow = false;
  vector<Event> log;
  bool full();
};
} // namespace cf
