#pragma once
#include "base/base.hpp"
#include <optional>

namespace cf {
enum class ContractMode { Ignore = 1, Observe, Enforce, QuickEnforce };
enum class Action {
  Link,
  Object,
  Assembly,
  Tokens,
  Preprocess,
  Check,
  Matrix,
  Headers,
  Scan,
  EmitIR,
  EmitBMI,
  EmitAST,
  Optimize,
  Analyze,
  Verify,
  Vm,
  Codegen,
  Targets,
  Proposals,
  Version,
  Help
};
struct Options {
  string tool;
  Action action = Action::Link;
  vector<string> inputs;
  string output;
  bool json = false, pretty = false, verbose = false, freestanding = false,
       nostdinc = false, eager_library = false, stacktrace = false;
  bool target_set = false, std_set = false, nostdlib = false;
  int level = 0;
  ContractMode contracts = ContractMode::Enforce;
  string entry;
  vector<uint64_t> arguments;
  vector<string> program_arguments;
  std::optional<string> vm_input, vm_input_file, program_name;
  bool vm_batch = false;
  uint64_t vm_steps = 1000000, vm_memory = 64ull << 20;
  int vm_depth = 512;
  vector<fs::path> include, module_paths;
  vector<string> module_files;
  string module_output;
  vector<std::pair<char, string>> defines;
  fs::path resources, sysroot;
  vector<string> link;
  string linker;
  string scan_format = "p1689";
  Target target = Target::host();
  Dialect dialect;
  Result<void> parse(int argc, char **argv);
  Result<int> send(string_view data) const;
  Result<int> send_json(const Json &v) const;
};
Result<int> audit(const Options &opt);
Result<int> compile(const Options &opt);
Result<int> run(const Options &opt);
} // namespace cf
