#pragma once
#include "base/base.hpp"
#include <span>

namespace cf::experimental {
struct Proposal {
  string_view paper;
  string_view title;
  std::span<const string_view> dependencies;
  std::span<const string_view> conflicts;
  string_view scope;
  string_view evidence;
};

// Resolve a request against a fixed catalog. A failed addition must not
// leave dependencies from a rejected proposal enabled in the profile.
[[nodiscard]] Result<vector<string>> resolve(std::span<const Proposal> catalog,
                                             vector<string> active,
                                             string_view paper);
} // namespace cf::experimental
