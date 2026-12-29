#pragma once
#include "tools/options.hpp"

namespace cf {
// One sink per translation unit. No second preprocessing pass and no
// ambient file log shared with the next source in a multi-input command.
class DependencyOutput {
  const Options &opt;
  vector<CompileRequest::Dependency> inputs;

public:
  explicit DependencyOutput(const Options &options) : opt(options) {}
  void observe(CompileRequest &request);
  Result<void> emit() const;
};
Result<void> check_dependencies(Options &opt);
} // namespace cf
