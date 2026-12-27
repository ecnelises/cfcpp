#include "base/observe.hpp"
#include "base/utf8.hpp"
#include <algorithm>

namespace cf {
namespace {
// Site IDs and file indices share the width of Loc::site.
unsigned source_id(size_t n) {
  if (!std::in_range<unsigned>(n))
    fail("source map exceeds the 32-bit ID limit");
  return unsigned(n);
}
} // namespace
unsigned SourceMap::file(const string &path, string_view bytes) {
  auto [it, added] = ids.emplace(path, source_id(files.size()));
  if (added) {
    size_t bom = bytes.starts_with("\xef\xbb\xbf") ? 3 : 0;
    auto &file = files.emplace_back(File{path, string(bytes), {bom}});
    for (size_t i = bom; i < bytes.size(); ++i)
      if (bytes[i] == '\n' || bytes[i] == '\r') {
        if (bytes[i] == '\r' && i + 1 < bytes.size() && bytes[i + 1] == '\n')
          ++i;
        file.lines.push_back(i + 1);
      }
  }
  return it->second;
}
unsigned SourceMap::token(unsigned id, size_t begin, size_t end) {
  sites.push_back({id, begin, end});
  return source_id(sites.size());
}
unsigned SourceMap::expansion(unsigned call, unsigned spelling) {
  if (!call || !spelling)
    return call;
  auto site = sites.at(call - 1);
  site.parent = call;
  site.spelling = spelling;
  sites.push_back(site);
  return source_id(sites.size());
}
Json SourceMap::File::position(size_t offset) const {
  auto row =
      std::upper_bound(lines.begin(), lines.end(), offset) - lines.begin() - 1;
  int64_t character = 0;
  for (size_t p = lines[row]; p < offset;) {
    auto scalar = read_utf8(bytes, p);
    character += scalar && *scalar > 0xffff ? 2 : 1;
  }
  return {{"line", int64_t(row)}, {"character", character}};
}
Json SourceMap::span(unsigned id) const {
  auto &site = sites.at(id - 1);
  auto &file = files.at(site.file);
  return {{"file_id", int64_t(site.file) + 1},
          {"file", file.path},
          {"begin", int64_t(site.begin)},
          {"end", int64_t(site.end)},
          {"utf16", Json{{"start", file.position(site.begin)},
                         {"end", file.position(site.end)}}}};
}
void SourceMap::annotate(Json &report) const {
  if (auto array = std::get_if<Json::Array>(&report.data)) {
    for (auto &item : *array)
      annotate(item);
  } else if (auto obj = std::get_if<Json::Object>(&report.data)) {
    for (auto &[key, value] : *obj)
      annotate(value);
    if (!obj->contains("site_id"))
      return;
    auto id = unsigned(report.at("site_id").integer());
    report["span"] = span(id);
    Json::Array expansions;
    while (id) {
      auto &site = sites.at(id - 1);
      if (!site.spelling)
        break;
      expansions.push_back(span(site.spelling));
      id = site.parent;
    }
    if (!expansions.empty())
      report["macro_spellings"] = std::move(expansions);
  }
}
Json EventLog::describe(const Dialect &dialect, string_view format) const {
  return dialect.describe({{"format", format},
                           {"draft", dialect.draft()},
                           {"truncated", overflow},
                           {"events", events}});
}
unsigned SpecializationTrace::begin(const Loc &use, string_view instance,
                                    bool variable) {
  if (full())
    return 0;
  auto id = unsigned(events.size() + 1);
  events.push_back({{"kind", "specialization.begin"},
                    {"id", id},
                    {"location", use.json()},
                    {"entity", variable ? "variable" : "class"},
                    {"instance", instance}});
  return id;
}
void SpecializationTrace::candidate(unsigned attempt, const Loc &where,
                                    string_view outcome, const Error *reason,
                                    const Json *substitution) {
  if (!attempt || full())
    return;
  Json event{{"kind", "specialization.candidate"},
             {"id", unsigned(events.size() + 1)},
             {"attempt", attempt},
             {"location", where.json()},
             {"outcome", outcome}};
  if (substitution && !substitution->null())
    event["last_substitution"] = *substitution;
  if (reason)
    event["reason"] = Json{{"code", reason->code},
                           {"location", reason->loc.json()},
                           {"message", reason->what()}};
  events.push_back(std::move(event));
}
void SpecializationTrace::finish(unsigned attempt, string_view outcome,
                                 const Loc &where) {
  if (!attempt || full())
    return;
  Json event{{"kind", "specialization.end"},
             {"id", unsigned(events.size() + 1)},
             {"attempt", attempt},
             {"outcome", outcome}};
  if (where)
    event["location"] = where.json();
  events.push_back(std::move(event));
}
void SemanticTrace::abandon(size_t first) {
  // A retry can reuse a specialization formed by this probe. Preserve
  // identity and parent links, but distinguish its provisional uses.
  for (size_t i = first; i < events.size(); ++i)
    events[i]["tentative"] = true;
}
Json SemanticTrace::json(const Dialect &dialect) const {
  auto result = describe(dialect, "cfcpp.semantics/1");
  // The result of a query can become known only after nested queries on
  // the same entity. Number identities in entry order so that truncating
  // the log never changes the retained prefix or creates a forward link.
  struct History {
    unsigned first = 0, last = 0;
  };
  std::map<int, History> history;
  for (auto &row : std::get<Json::Array>(result["events"].data)) {
    if (row.get("entity_id").null())
      continue;
    auto &seen = history[row.at("entity_id").integer()];
    auto id = unsigned(row.at("id").integer());
    if (!seen.first)
      seen.first = id;
    row["entity_id"] = seen.first;
    if (seen.last)
      row["previous"] = seen.last;
    seen.last = id;
  }
  return result;
}
} // namespace cf
