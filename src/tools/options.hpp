#pragma once
#include "engine/options.hpp"
#include "tools/files.hpp"
#include <optional>

namespace cf {
enum class Action {
  Link,
  Request,
  Replay,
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
struct Options : CompileRequest {
  explicit Options(const Project &project) : CompileRequest{project} {
    target = Target::host();
  }
  string tool;
  Action action = Action::Link;
  bool cl_mode = false, force_cpp = false, ignore_env = false;
  bool omit_default_libraries = false;
  string cl_object, cl_image;
  vector<string> response_files;
  bool dep_generate = false, dep_only = false, dep_users = false;
  bool dep_phony = false, show_includes = false;
  string dep_file;
  vector<std::pair<string, bool>> dep_targets;
  string output;
  bool json = false, pretty = false, verbose = false;
  bool target_set = false, std_set = false;
  vector<uint64_t> arguments;
  vector<string> program_arguments;
  std::optional<string> vm_input, vm_input_file, program_name;
  bool vm_batch = false, trace_lifetime = false;
  bool trace_specializations = false;
  bool trace_semantics = false;
  uint64_t vm_steps = 1000000, vm_memory = 64ull << 20;
  int vm_depth = 512;
  string module_output, odr_output;
  bool import_only = false, semantic_only = false;
  vector<string> link;
  string linker;
  bool gc_ir = false;
  bool function_sections = false, data_sections = false;
  std::optional<bool> gc_sections;
  vector<string> keep_symbols;
  fs::path windows_imports;
  string windows_manifest;
  uint64_t stack_reserve = 0;
  bool shared = false;
  string implib;
  bool uses_windows_sdk(Target t) const {
    return t.os == Target::Windows && !freestanding && !nostdlib &&
           (sysroot.empty() ? Target::host().os == Target::Windows &&
                                  (t.abi == Target::MSVC || shared)
                            : t.abi == Target::MSVC);
  }
  string scan_format = "p1689";
  string scan_object;
  Result<void> parse(int argc, char **argv);
  Result<int> send(string_view data) const;
  Result<int> send_json(const Json &v) const;
};
Result<int> audit(const Options &opt);
Result<int> compile(const Options &opt);
Result<int> run(const Options &opt);
} // namespace cf
