#pragma once
#include "base/services.hpp"
#include "engine/options.hpp"
#include "ir/choices.hpp"
#include "ir/ir.hpp"

namespace cf {
enum class Product { Check, Tree, Interface, IR };
enum class ModuleOutput { None, Replay, ImportOnly, Semantic };

struct Compilation {
  vector<Json> warnings;
  std::optional<Error> rejection;
  Json report, interface_image, definition_image;
  std::optional<ir::Module> module;
};

struct RunOptions {
  string entry;
  vector<uint64_t> args;
  vector<string> argv;
  string input;
  std::optional<string> program_name;
  uint64_t steps = 1000000, memory = 64ull << 20;
  int depth = 512;
  uint32_t seed = 1;
  uint64_t output_limit = UINT64_MAX;
  const CancelCheck *cancel = nullptr;
  std::reference_wrapper<const GuestServices> services = GuestServices::fixed();
};

struct Execution {
  std::optional<Error> trap;
  std::optional<uint64_t> value;
  ir::Type type = ir::Void;
  uint64_t steps = 0;
  string output, errors;
};

struct AnalysisPath {
  vector<Decision> choices;
  Execution execution;
  uint64_t unrecorded = 0, excluded_calls = 0;
  vector<Loc> switches;
  ir::RaceReport races;
  ir::CreationReport creations;
};
struct AnalysisReport {
  AnalysisOptions::Mode mode;
  unsigned max_paths, max_choices;
  // Object analysis retains the first normally returning interpretation,
  // or the initial path if none returned. Zero for the other models.
  size_t representative = 0;
  unsigned object_edition = 0;
  // Nonzero only for a thread schedule.
  unsigned quantum = 0;
  ir::ConflictRule conflicts{};
  vector<ir::ArgumentSite> sites;
  vector<ir::ExcludedCall> excluded;
  uint64_t unlisted = 0;
  vector<AnalysisPath> paths;
  size_t remaining = 0;
  uint64_t unrecorded = 0, steps = 0;
  string stop;
};
struct RunReport {
  vector<Json> warnings;
  std::optional<Error> rejection;
  std::optional<Execution> execution;
  std::optional<AnalysisReport> analysis;
};

// Synchronous calls borrow the input project. Nothing in a returned report
// refers to it, the frontend contexts or the VM.
class Engine {
public:
  Result<Compilation> compile(CompileRequest request, Product product,
                              ModuleOutput output = ModuleOutput::None) const;
  Result<Compilation> compile(CompileRequest request, Product product,
                              bool emit_interface) const {
    return compile(std::move(request), product,
                   emit_interface ? ModuleOutput::Replay : ModuleOutput::None);
  }
  Result<Compilation> check(CompileRequest request) const {
    return compile(std::move(request), Product::Check);
  }
  Result<RunReport> run(CompileRequest request, RunOptions options = {},
                        const AnalysisOptions *analysis = nullptr) const;
  // Like cfcpp-vm, this lower-level operation can also interpret native CFIR.
  Result<Execution> execute(const ir::Module &module, RunOptions options,
                            LifetimeTrace *lifetime = nullptr) const;

private:
  Result<Execution> execute_path(const ir::Module &module, RunOptions options,
                                 LifetimeTrace *lifetime,
                                 ir::ChoiceTrace *choices) const;
  Result<AnalysisReport> explore(const ir::Module &module,
                                 const RunOptions &options,
                                 LifetimeTrace *lifetime,
                                 const ir::ChoicePlan &plan,
                                 const AnalysisOptions &analysis) const;
};
} // namespace cf
