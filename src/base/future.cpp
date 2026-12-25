#include "base/proposals.hpp"
#include <algorithm>

namespace cf {
namespace {
using experimental::Proposal;
// Only implemented, revision-pinned papers belong here. All entries
// target the future dialect's base draft. Selection is always explicit.
constexpr Proposal registry[] = {{"P1280R0",
                                  "Integer Width Literals",
                                  {},
                                  {},
                                  "constexpr exact-width integers",
                                  "tests/future.py"},
                                 {"P1280R1",
                                  "Integer Width Literals",
                                  {},
                                  {},
                                  "constexpr least-width integers",
                                  "tests/future.py"},
                                 {"P1280R2",
                                  "Integer Width Literals",
                                  {},
                                  {},
                                  "consteval least-width integers",
                                  "tests/future.py"}};

// Date-stamped issue text can be tried without silently changing the draft.
struct Resolution {
  string_view id, title, url, scope;
};
constexpr Resolution issues[] = {
    {"CWG3189-20260519", "Implicitly deleted destructors for union-like classes",
     "https://cplusplus.github.io/CWG/issues/3189.html",
     "variant subobjects and deletion of defaulted destructors"}};

void uppercase(string &id) {
  for (auto &c : id)
    if (c >= 'a' && c <= 'z')
      c = char(c - 'a' + 'A');
}

bool incompatible(const Proposal &a, const Proposal &b) {
  if (a.paper == b.paper)
    return false;
  return a.paper.substr(0, a.paper.find('R')) ==
             b.paper.substr(0, b.paper.find('R')) ||
         std::ranges::find(a.conflicts, b.paper) != a.conflicts.end() ||
         std::ranges::find(b.conflicts, a.paper) != b.conflicts.end();
}

struct Selection {
  std::span<const Proposal> catalog;
  vector<string> active;
  vector<string_view> resolving;

  Result<void> add(string_view paper) {
    auto it = std::ranges::find(catalog, paper, &Proposal::paper);
    if (it == catalog.end())
      return failure("unavailable proposal '" + string(paper) +
                         "' (see --list-proposals)",
                     "E.driver.proposal");
    if (std::ranges::find(active, paper) != active.end())
      return {};
    if (std::ranges::find(resolving, paper) != resolving.end())
      return failure("cyclic dependency on " + string(paper),
                     "E.driver.proposal");
    resolving.push_back(paper);
    for (auto dependency : it->dependencies)
      if (auto result = add(dependency); !result)
        return result;
    resolving.pop_back();
    for (auto &id : active) {
      auto other = std::ranges::find(catalog, id, &Proposal::paper);
      if (other == catalog.end() || incompatible(*it, *other))
        return failure(string(paper) + " conflicts with " + id,
                       "E.driver.proposal");
    }
    active.insert(std::ranges::lower_bound(active, paper), string(paper));
    return {};
  }
};
} // namespace

Result<vector<string>> experimental::resolve(std::span<const Proposal> catalog,
                                             vector<string> active,
                                             string_view paper) {
  Selection selection{catalog, std::move(active)};
  if (auto status = selection.add(paper); !status)
    return std::unexpected(std::move(status).error());
  return std::move(selection.active);
}

Result<void> Dialect::enable(string paper) {
  if (!future)
    return failure("proposals require -std=future", "E.driver.proposal");
  uppercase(paper);
  auto resolved = experimental::resolve(registry, proposals, paper);
  if (!resolved)
    return std::unexpected(std::move(resolved).error());
  proposals = std::move(*resolved);
  return {};
}
bool Dialect::enabled(string_view paper) const {
  return future && std::ranges::find(proposals, paper) != proposals.end();
}
Result<void> Dialect::apply_resolution(string id) {
  if (!future)
    return failure("issue resolutions require -std=future",
                   "E.driver.resolution");
  uppercase(id);
  if (std::ranges::find(issues, id, &Resolution::id) == std::end(issues))
    return failure("unavailable resolution '" + id +
                       "' (see --list-proposals)",
                   "E.driver.resolution");
  auto position = std::ranges::lower_bound(resolutions, id);
  if (position == resolutions.end() || *position != id)
    resolutions.insert(position, std::move(id));
  return {};
}
bool Dialect::applies(string_view id) const {
  return future && std::ranges::find(resolutions, id) != resolutions.end();
}
Json Dialect::available() {
  Json::Array proposals, resolutions;
  for (const auto &issue : issues)
    resolutions.push_back({{"id", issue.id},
                           {"title", issue.title},
                           {"url", issue.url},
                           {"scope", issue.scope},
                           {"evidence", "tests/future.py"}});
  for (const auto &p : registry) {
    Json::Array dependencies, conflicts;
    for (auto id : p.dependencies)
      dependencies.emplace_back(id);
    for (auto &other : registry)
      if (incompatible(p, other))
        conflicts.emplace_back(other.paper);
    proposals.push_back({{"paper", p.paper},
                         {"title", p.title},
                         {"url", "https://wg21.link/" + string(p.paper)},
                         {"dependencies", std::move(dependencies)},
                         {"conflicts", std::move(conflicts)},
                         {"scope", p.scope},
                         {"evidence", p.evidence}});
  }
  const Dialect mode{26, true};
  return {{"format", "cfcpp.proposals/1"},
          {"standard", mode.name()},
          {"base_standard", mode.base()},
          {"base_draft", mode.draft()},
          {"resolutions", std::move(resolutions)},
          {"proposals", std::move(proposals)}};
}
Json Dialect::describe(Json info) const {
  info["standard"] = name();
  if (future) {
    info["base_standard"] = base();
    info["base_draft"] = draft();
    Json::Array active;
    for (auto &paper : proposals)
      active.emplace_back(paper);
    info["proposals"] = std::move(active);
    if (!resolutions.empty()) {
      Json::Array selected;
      for (const auto &id : resolutions)
        selected.emplace_back(id);
      info["resolutions"] = std::move(selected);
    }
  }
  return info;
}
Result<Dialect> Dialect::from_ir(const Json &module) {
  auto invalid = [](string why) {
    return failure(std::move(why), "E.ir.dialect");
  };
  const auto &fields = module.object();
  auto text = [&](string_view key) {
    return std::get_if<string>(&module.get(key).data);
  };
  Dialect mode;
  if (fields.contains("standard")) {
    auto name = text("standard");
    if (!name)
      return invalid("expected a language name");
    auto parsed = parse(*name);
    if (!parsed)
      return invalid(parsed.error().what());
    mode = std::move(*parsed);
  }
  if (!mode.future) {
    if (fields.contains("proposals") || fields.contains("resolutions") ||
        fields.contains("base_standard") ||
        fields.contains("base_draft"))
      return invalid("experimental metadata requires the future language mode");
    return mode;
  }
  auto base = text("base_standard"), draft = text("base_draft");
  auto active = std::get_if<Json::Array>(&module.get("proposals").data);
  if (!base || !draft || !active || *base != mode.base() ||
      *draft != mode.draft())
    return invalid("incompatible or incomplete future language metadata");
  vector<string> requested;
  for (const auto &value : *active) {
    auto id = std::get_if<string>(&value.data);
    if (!id || (!requested.empty() && *id <= requested.back()))
      return invalid("expected unique proposals in canonical order");
    requested.push_back(*id);
    if (auto status = mode.enable(*id); !status)
      return invalid(status.error().what());
  }
  if (requested != mode.proposals)
    return invalid("expected canonical proposal identifiers and dependencies");
  if (fields.contains("resolutions")) {
    auto selected = std::get_if<Json::Array>(&module.get("resolutions").data);
    if (!selected || selected->empty())
      return invalid("expected a nonempty list of issue resolutions");
    for (const auto &value : *selected) {
      auto id = std::get_if<string>(&value.data);
      if (!id || (!mode.resolutions.empty() && *id <= mode.resolutions.back()))
        return invalid("expected unique resolutions in canonical order");
      if (auto status = mode.apply_resolution(*id); !status)
        return invalid(status.error().what());
      if (mode.resolutions.back() != *id)
        return invalid("expected canonical resolution identifiers");
    }
  }
  return mode;
}
} // namespace cf
