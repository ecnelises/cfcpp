#pragma once
#include "base/base.hpp"
#include <optional>

namespace cf {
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
       nostdinc = false;
  bool target_set = false, std_set = false, nostdlib = false;
  int level = 0;
  string entry;
  vector<uint64_t> arguments;
  vector<string> program_arguments;
  std::optional<string> vm_input, vm_input_file, program_name;
  uint64_t vm_steps = 1000000, vm_memory = 64ull << 20;
  int vm_depth = 512;
  vector<fs::path> include;
  vector<std::pair<char, string>> defines;
  fs::path resources, sysroot;
  vector<string> link;
  string linker;
  string scan_format = "p1689";
  Target target = Target::host();
  Dialect dialect;
  void parse(int argc, char **argv);
  void send(string_view data) const;
  void send_json(const Json &v) const;
};
int audit(const Options &opt);
int compile(const Options &opt);
int run(const Options &opt);
} // namespace cf
