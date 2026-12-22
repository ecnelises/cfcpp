#include "base/base.hpp"
#include <algorithm>
#include <array>

namespace cf {
namespace {
struct Proposal {
  string_view paper;
  string_view title;
};
// Only implemented, revision-pinned papers belong here. Registering a paper
// does not enable it. Each language or library extension tests its own gate.
constexpr std::array<Proposal, 0> registry{};
} // namespace

Result<void> Dialect::enable(string paper) {
  auto invalid = [](string why) {
    return failure(std::move(why), "E.driver.proposal");
  };
  if (!future)
    return invalid("proposals require -std=future");
  for (auto &c : paper)
    if (c >= 'a' && c <= 'z')
      c = char(c - 'a' + 'A');
  if (paper.empty() ||
      std::ranges::find(registry, paper, &Proposal::paper) == registry.end())
    return invalid("unavailable proposal '" + paper +
                   "' (see --list-proposals)");
  auto pos = std::ranges::lower_bound(proposals, paper);
  if (pos == proposals.end() || *pos != paper)
    proposals.insert(pos, std::move(paper));
  return {};
}
bool Dialect::enabled(string_view paper) const {
  return future && std::ranges::find(proposals, paper) != proposals.end();
}
Json Dialect::available() {
  Json::Array proposals;
  for (const auto &p : registry)
    proposals.push_back({{"paper", p.paper},
                         {"title", p.title},
                         {"url", "https://wg21.link/" + string(p.paper)}});
  const Dialect mode{26, true};
  return {{"format", "cfcpp.proposals/1"},
          {"standard", mode.name()},
          {"base_standard", mode.base()},
          {"base_draft", mode.draft()},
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
    if (fields.contains("proposals") || fields.contains("base_standard") ||
        fields.contains("base_draft"))
      return invalid("experimental metadata requires the future language mode");
    return mode;
  }
  auto base = text("base_standard"), draft = text("base_draft");
  auto active = std::get_if<Json::Array>(&module.get("proposals").data);
  if (!base || !draft || !active || *base != mode.base() ||
      *draft != mode.draft())
    return invalid("incompatible or incomplete future language metadata");
  for (const auto &value : *active) {
    auto id = std::get_if<string>(&value.data);
    if (!id || (!mode.proposals.empty() && *id <= mode.proposals.back()))
      return invalid("expected unique proposals in canonical order");
    if (auto status = mode.enable(*id); !status)
      return invalid(status.error().what());
    if (mode.proposals.back() != *id)
      return invalid("expected a canonical paper identifier");
  }
  return mode;
}
} // namespace cf
