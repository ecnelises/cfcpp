#include "engine/engine.hpp"
#include <set>

namespace cf {
// Keep only the most recent prefix. Try the next alternative at the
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
  if (analysis.objects())
    report.object_edition = module.dialect.year;
  if (analysis.threads()) {
    report.quantum = analysis.quantum;
    report.conflicts =
        ir::ConflictRule::select(module.dialect, analysis.draft_conflicts);
  }
  report.max_paths = analysis.max_paths;
  report.max_choices = analysis.max_choices;
  auto next = analysis.choices;
  std::set<unsigned> observed;
  std::map<unsigned, uint64_t> exclusions;
  uint64_t bytes = 0;
  // A rejected set of implicit objects is evidence about one candidate.
  // Keep the first returning path and its log together. Preserve any
  // lowering observations when a later interpretation is selected.
  std::optional<LifetimeTrace> initial;
  if (analysis.objects() && lifetime)
    initial = *lifetime;
  for (;;) {
    ir::ChoiceTrace trace{plan, analysis, next, exclusions};
    trace.detector.track_lifetimes = report.conflicts.lifetimes;
    std::optional<LifetimeTrace> trial;
    auto log = report.paths.empty() ? lifetime : nullptr;
    if (initial && !report.paths.empty()) {
      trial = *initial;
      log = &*trial;
    }
    auto result = execute_path(module, options, log, &trace);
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
    if (analysis.objects() && !result->trap &&
        (report.paths.empty() ||
         report.paths[report.representative].execution.trap)) {
      report.representative = report.paths.size();
      if (trial)
        *lifetime = std::move(*trial);
      initial.reset();
    }
    auto &races = trace.detector.report;
    if (analysis.threads() && !result->trap && races.limit.empty() &&
        races.threads != races.finished + 1)
      races.limit = "unfinished-threads";
    report.paths.push_back({std::move(trace.choices), std::move(*result),
                            trace.beyond_bound, trace.excluded_calls,
                            std::move(trace.switches), std::move(races),
                            std::move(trace.creations)});
    const auto &path = report.paths.back();
    bool explore = analysis.mode == AnalysisOptions::Mode::Explore;
    report.remaining = 0;
    for (const auto &decision : path.choices)
      report.remaining += decision.remaining(explore);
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
    while (!next.back().advance())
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
