#pragma once
#include "ir/ir.hpp"
#include <map>

namespace cf {
// An occurrence is local to a dynamic path and one static call site.
struct Decision {
  string site;
  unsigned occurrence;
  // One-based parameter positions in evaluation order.
  vector<unsigned> order;
};
vector<unsigned> source_order(size_t count);

struct AnalysisOptions {
  static constexpr unsigned max_arguments = 4;
  enum class Mode { Record, Replay, Explore };
  Mode mode = Mode::Record;
  unsigned max_paths = 1, max_choices = 64;
  vector<Decision> choices;
  [[nodiscard]] Result<void> validate() const;
};

namespace ir {
// Live metadata, like range_site. There are no new guest operations,
// allocations or registers, and serialized CFIR has no analysis hooks.
struct ArgumentRegion {
  Loc location;
  size_t offset;
};
struct ArgumentSite {
  string id, callee;
  Loc location;
  vector<ArgumentRegion> arguments;
  size_t size;
  // A nested call can begin on exactly the same CFIR instruction.
  unsigned inner;
  size_t end(size_t i) const {
    return i + 1 < arguments.size() ? arguments[i + 1].offset : size;
  }
  size_t translate(const Decision &choice, size_t offset) const;
};
struct ExcludedCall {
  string callee;
  Loc location;
  size_t arguments;
  string reason;
  uint64_t executions = 0;
};

struct ChoicePlan {
  vector<ArgumentSite> sites;
  vector<ExcludedCall> excluded;
  unsigned exclude(ExcludedCall call);
  // Return an exclusion index for the final call, or attach an order
  // site to the first argument instruction and return zero.
  unsigned add(Function &fn, size_t first, vector<ArgumentRegion> arguments,
               string callee, Loc loc);
  void verify(const Module &module) const;
};

struct ArgumentOrder {
  struct Active {
    const ArgumentSite *site;
    size_t start, original, decision;
  };
  vector<Active> reordered;
};
struct ChoiceTrace {
  const ChoicePlan &plan;
  const AnalysisOptions &options;
  const vector<Decision> &prefix;
  // Shared across paths. Later sites still contribute to the count.
  static constexpr size_t max_exclusions = 64;
  std::map<unsigned, uint64_t> &exclusions;
  uint64_t excluded_calls = 0, unlisted = 0;
  vector<Decision> choices;
  std::map<unsigned, unsigned> occurrences;
  uint64_t beyond_bound = 0;

  size_t instruction(const Function &fn, size_t pc, ArgumentOrder &frame);
  [[nodiscard]] Result<void> finish() const;

private:
  bool select(unsigned index, const ArgumentSite &site);
};
} // namespace ir
} // namespace cf
