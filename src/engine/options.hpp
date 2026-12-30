#pragma once
#include "base/lifetime.hpp"
#include "base/observe.hpp"
#include "base/project.hpp"
#include <functional>

namespace cf {
namespace ir {
struct ChoicePlan;
}
enum class ContractMode { Ignore = 1, Observe, Enforce, QuickEnforce };
struct CompileRequest {
  const Project &project;
  vector<string> inputs;
  Target target{Target::VM, Target::Virtual};
  Dialect dialect;
  vector<fs::path> include, system_include, after_include, module_paths;
  vector<string> module_files;
  vector<std::pair<char, string>> defines;
  struct ForcedInclude {
    string name;
    // CL /FI follows quoted lookup from the primary source. GNU
    // -include starts from the project's working directory.
    bool source_relative = false;
  };
  vector<ForcedInclude> forced_includes;
  fs::path resources, sysroot;
  bool freestanding = false, nostdinc = false, nostdlib = false;
  bool eager_library = false, stacktrace = false, scanning = false;
  bool ms_extensions = false;
  bool cross_linux = false;
  // The driver or embedding application selects the link runtime.
  // Core compilation never queries the host process or installed SDK.
  bool windows_sdk = false;
  int level = 0;
  ContractMode contracts = ContractMode::Enforce;
  string entry;
  std::optional<int64_t> epoch = 0;
  SourceMap *sites = nullptr;
  const CancelCheck *cancel = nullptr;
  LifetimeTrace *lifetime = nullptr;
  std::function<void(const Json &)> warning;
  SpecializationTrace *specializations = nullptr;
  OverloadTrace *overloads = nullptr;
  ir::ChoicePlan *choice_plan = nullptr;
  SemanticTrace *semantics = nullptr;
  vector<string> definition_files;
  bool export_definitions = false;
  // Source-only VM execution controls both sides of a virtual call and
  // can link complete replay dependencies even for a native data layout.
  bool source_run = false;
  // An optional, borrowed log of physical input files, independent of
  // presumed #line names. Depth is nonzero only for opened headers.
  struct Dependency {
    fs::path path;
    bool system = false;
    size_t depth = 0;
  };
  vector<Dependency> *dependencies = nullptr;
  bool track_definitions() const {
    return inputs.size() > 1 || export_definitions || !definition_files.empty();
  }
};
} // namespace cf
