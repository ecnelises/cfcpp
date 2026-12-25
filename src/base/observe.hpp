#pragma once
#include "base/base.hpp"
#include <functional>
#include <map>

namespace cf {
// Cancellation must unwind tentative parsing and constant evaluation too.
// Those phases can legitimately catch and discard ordinary source errors.
struct Cancelled {
  string_view stage;
};
using CancelCheck = std::function<bool(string_view)>;
inline void poll(const CancelCheck *check, string_view stage) {
  if (check && (*check)(stage))
    throw Cancelled{stage};
}

// Transient site IDs belong to one compilation. They never borrow a token
// buffer or a compiler object. The physical file survives #line remapping.
class SourceMap {
  struct File {
    string path, bytes;
    vector<size_t> lines;
    Json position(size_t offset) const;
  };
  struct Site {
    unsigned file;
    size_t begin, end;
    unsigned spelling = 0, parent = 0;
  };
  std::map<string, unsigned> ids;
  vector<File> files;
  vector<Site> sites;
  Json span(unsigned id) const;

public:
  unsigned file(const string &path, string_view bytes);
  unsigned token(unsigned file, size_t begin, size_t end);
  unsigned expansion(unsigned call, unsigned spelling);
  void annotate(Json &report) const;
};

// Observations of the actual selection pass, including tentative queries.
// A nested match can append events between a candidate and its decision.
class EventLog {
public:
  explicit EventLog(unsigned limit = 1000) : limit(limit) {}
  void reset() {
    events.clear();
    overflow = false;
  }
  bool full() {
    if (events.size() < limit)
      return false;
    overflow = true;
    return true;
  }
  size_t remaining() const { return limit - events.size(); }
  bool truncated() const { return overflow; }
  unsigned record(Json event) {
    if (full())
      return 0;
    auto id = unsigned(events.size() + 1);
    event["id"] = id;
    events.push_back(std::move(event));
    return id;
  }

protected:
  unsigned limit;
  bool overflow = false;
  Json::Array events;
  Json describe(const Dialect &dialect, string_view format) const;
};

class OverloadTrace : public EventLog {
public:
  using EventLog::EventLog;
  string name;
  void definition(unsigned id, unsigned begin, unsigned end) {
    auto &row = events.at(id - 1);
    row["defined"] = true;
    row["start"] = Json{{"site_id", begin}};
    row["end"] = Json{{"site_id", end}};
  }
  Json json(const Dialect &dialect) const {
    return describe(dialect, "cfcpp.overloads/1");
  }
};

class SpecializationTrace : public EventLog {
public:
  using EventLog::EventLog;
  unsigned begin(const Loc &use, string_view instance, bool variable);
  void candidate(unsigned attempt, const Loc &where, string_view outcome,
                 const Error *reason = nullptr,
                 const Json *substitution = nullptr);
  void finish(unsigned attempt, string_view outcome, const Loc &where = {});
  Json json(const Dialect &dialect) const {
    return describe(dialect, "cfcpp.specializations/1");
  }
};

// Only owned data crosses the request boundary. Nested observations can
// append events, so refer to an unfinished decision by ID until it closes.
class SemanticTrace : public EventLog {
public:
  using EventLog::EventLog;
  Json &at(unsigned id) { return events.at(id - 1); }
  size_t checkpoint() const { return events.size(); }
  void abandon(size_t first);
  Json json(const Dialect &dialect) const;
};
} // namespace cf
