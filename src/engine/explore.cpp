#include "engine/engine.hpp"
#include <algorithm>
#include <set>

namespace cf {
// Keep only the most recent prefix. Try the next permutation at the
// innermost unfinished decision, then run from the same initial state.
// A branch can change subsequent sites entirely.
Result<AnalysisReport> Engine::explore(const ir::Module &module,
                                       const RunOptions &options,
                                       LifetimeTrace *lifetime,
                                       const ir::ChoicePlan &plan,
                                       const AnalysisOptions &analysis) const {
  try {
    plan.verify(module);
  } catch (const Error &error) {
    return std::unexpected(error);
  }
  AnalysisReport report;
  report.mode = analysis.mode;
  report.max_paths = analysis.max_paths;
  report.max_choices = analysis.max_choices;
  auto next = analysis.choices;
  std::set<unsigned> observed;
  std::map<unsigned, uint64_t> exclusions;
  uint64_t bytes = 0;
  for (;;) {
    ir::ChoiceTrace trace{plan, analysis, next, exclusions};
    auto result = execute_path(
        module, options, report.paths.empty() ? lifetime : nullptr, &trace);
    if (!result)
      return std::unexpected(std::move(result).error());
    if (result->trap && result->trap->code == "E.analysis.replay")
      return std::unexpected(std::move(*result->trap));
    if (auto status = trace.finish(); !status)
      return std::unexpected(std::move(status).error());
    for (auto &seen : trace.occurrences)
      observed.insert(seen.first);
    report.steps += result->steps;
    bytes += result->output.size() + result->errors.size();
    report.unrecorded += trace.beyond_bound;
    report.unlisted += trace.unlisted;
    report.paths.push_back({std::move(trace.choices), std::move(*result),
                            trace.beyond_bound, trace.excluded_calls});
    const auto &path = report.paths.back();
    bool explore = analysis.mode == AnalysisOptions::Mode::Explore;
    report.remaining = 0;
    for (const auto &decision : path.choices) {
      auto order =
          explore ? decision.order : source_order(decision.order.size());
      while (std::next_permutation(order.begin(), order.end()))
        ++report.remaining;
    }
    if (!explore || !report.remaining)
      break;
    if (report.paths.size() == analysis.max_paths) {
      report.stop = "path-bound";
      break;
    }
    // Keep the per-path instruction budget unchanged for exact replay.
    // Bound the aggregate cost of a single request independently.
    if (report.steps >= 100000000 || options.steps > 100000000 - report.steps ||
        bytes >= (8u << 20)) {
      report.stop = "aggregate-limit";
      break;
    }
    next = path.choices;
    while (!std::next_permutation(next.back().order.begin(),
                                  next.back().order.end()))
      next.pop_back();
  }
  for (auto index : observed)
    report.sites.push_back(plan.sites[index - 1]);
  for (auto [index, count] : exclusions) {
    report.excluded.push_back(plan.excluded[index - 1]);
    report.excluded.back().executions = count;
  }
  return report;
}
} // namespace cf
