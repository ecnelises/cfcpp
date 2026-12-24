#include "base/lifetime.hpp"

namespace cf {
void LifetimeTrace::reset() {
  log.clear();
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
Json LifetimeTrace::json(const Dialect &dialect) const {
  Json::Array list;
  for (auto &event : log) {
    Json row{{"id", int64_t(list.size() + 1)},
             {"location", event.loc.json()},
             {"type", event.type}};
    if (event.step) {
      row["phase"] = "vm";
      row["step"] = to_string(event.step);
      if (event.kind == Kind::End) {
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
