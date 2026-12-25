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
class OverloadTrace {
public:
  explicit OverloadTrace(unsigned limit = 1000) : limit(limit) {}
  string name;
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
  unsigned record(Json event) {
    if (full())
      return 0;
    auto id = unsigned(events.size() + 1);
    event["id"] = id;
    events.push_back(std::move(event));
    return id;
  }
  void definition(unsigned id, unsigned begin, unsigned end) {
    auto &row = events.at(id - 1);
    row["defined"] = true;
    row["start"] = Json{{"site_id", begin}};
    row["end"] = Json{{"site_id", end}};
  }
  bool truncated() const { return overflow; }
  Json json(const Dialect &dialect) const {
    return dialect.describe({{"format", "cfcpp.overloads/1"},
                             {"draft", dialect.draft()},
                             {"truncated", overflow},
                             {"events", events}});
  }

private:
  unsigned limit;
  bool overflow = false;
  Json::Array events;
};

class SpecializationTrace {
public:
  explicit SpecializationTrace(unsigned limit = 1000) : limit(limit) {}
  void reset();
  unsigned begin(const Loc &use, string_view instance, bool variable);
  void candidate(unsigned attempt, const Loc &where, string_view outcome,
                 const Error *reason = nullptr,
                 const Json *substitution = nullptr);
  void finish(unsigned attempt, string_view outcome, const Loc &where = {});
  Json json(const Dialect &dialect) const;
  bool truncated() const { return overflow; }

private:
  unsigned limit;
  bool overflow = false;
  Json::Array events;
  bool full();
};
} // namespace cf
