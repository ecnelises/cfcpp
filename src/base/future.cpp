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
[[noreturn]] void invalid(string detail) {
    fail({}, std::move(detail), "E.driver.proposal");
}
} // namespace

void Dialect::enable(string paper) {
    if (!future) invalid("proposals require -std=future");
    for (auto& c : paper)
        if (c >= 'a' && c <= 'z') c = char(c - 'a' + 'A');
    if (paper.empty() || std::ranges::find(registry, paper, &Proposal::paper) == registry.end())
        invalid("unavailable proposal '" + paper + "' (see --list-proposals)");
    auto pos = std::ranges::lower_bound(proposals, paper);
    if (pos == proposals.end() || *pos != paper) proposals.insert(pos, std::move(paper));
}
bool Dialect::enabled(string_view paper) const {
    return future && std::ranges::find(proposals, paper) != proposals.end();
}
Json Dialect::available() {
    Json::Array proposals;
    for (const auto& p : registry)
        proposals.push_back({{"paper", p.paper},
                             {"title", p.title},
                             {"url", "https://wg21.link/" + string(p.paper)}});
    auto mode = parse("future");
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
        for (auto& paper : proposals)
            active.emplace_back(paper);
        info["proposals"] = std::move(active);
    }
    return info;
}
Dialect Dialect::fromIR(const Json& module) try {
    const auto& fields = module.object();
    Dialect mode;
    if (fields.contains("standard")) mode = parse(module.at("standard").str());
    if (!mode.future) {
        if (fields.contains("proposals") || fields.contains("base_standard") ||
            fields.contains("base_draft"))
            fail({}, "experimental metadata requires the future language mode", "E.ir.dialect");
        return mode;
    }
    if (module.at("base_standard").str() != mode.base() ||
        module.at("base_draft").str() != mode.draft())
        fail({}, "incompatible future language metadata", "E.ir.dialect");
    for (const auto& id : module.at("proposals").array()) {
        if (!mode.proposals.empty() && id.str() <= mode.proposals.back())
            fail({}, "expected unique proposals in canonical order", "E.ir.dialect");
        mode.enable(id.str());
        if (mode.proposals.back() != id.str())
            fail({}, "expected a canonical paper identifier", "E.ir.dialect");
    }
    return mode;
} catch (const std::runtime_error& e) {
    fail({}, e.what(), "E.ir.dialect");
}
} // namespace cf
