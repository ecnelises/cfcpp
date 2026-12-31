#include "engine/engine.hpp"
#include "front/modules.hpp"
#include "ir/vm.hpp"
#include <algorithm>

namespace cf {
namespace {
// Validation can reject a job before the frontend starts. In particular,
// a caller reusing an observer after an invalid analysis request must
// never see data from an earlier successful translation.
void reset_observers(const CompileRequest &request) {
  if (request.semantics)
    request.semantics->reset();
  if (request.overloads)
    request.overloads->reset();
  if (request.specializations)
    request.specializations->reset();
  if (request.lifetime)
    request.lifetime->reset();
  if (request.sites)
    *request.sites = {};
  if (request.choice_plan)
    *request.choice_plan = {};
}
} // namespace

Result<Compilation> Engine::compile(CompileRequest request, Product product,
                                    ModuleOutput output) const {
  bool emit_interface = output != ModuleOutput::None;
  reset_observers(request);
  if (request.target.arch != Target::VM || product != Product::IR) {
    if (request.choice_plan)
      return failure("argument order observations require checked VM lowering");
    if (request.lifetime)
      return failure("lifetime observations require checked VM lowering");
  }
  if (request.inputs.empty() &&
      (request.definition_files.empty() || product != Product::Check))
    return failure("expected a C++ source file");
  if (request.export_definitions &&
      (request.inputs.size() != 1 || !request.definition_files.empty()))
    return failure("a definition index requires a single source");
  if (request.inputs.size() > 1 &&
      (product == Product::Tree || product == Product::Interface ||
       emit_interface))
    return failure("expected one source for this output mode");
  if (request.level < 0 || request.level > 3 ||
      std::ranges::find(targets, request.target) == std::end(targets))
    return failure("unsupported compilation configuration");
  auto dialect = Dialect::parse(request.dialect.name());
  if (!dialect)
    return std::unexpected(std::move(dialect).error());
  for (const auto &paper : request.dialect.proposals)
    if (auto status = dialect->enable(paper); !status)
      return std::unexpected(std::move(status).error());
  for (const auto &id : request.dialect.resolutions)
    if (auto status = dialect->apply_resolution(id); !status)
      return std::unexpected(std::move(status).error());
  if (*dialect != request.dialect)
    return failure("invalid language profile");
  if (request.target.arch == Target::Wasm64)
    request.freestanding = true;
  Compilation result;
  request.eager_library |= product == Product::Tree;
  request.warning = [&,
                     sink = std::move(request.warning)](const Json &warning) {
    result.warnings.push_back(warning);
    if (sink)
      sink(warning);
  };
  try {
    poll(request.cancel, "preprocess");
    front::ModuleGraph graph(request);
    for (auto &path : request.definition_files) {
      poll(request.cancel, "definitions");
      graph.import_definitions(path);
    }
    for (auto &path : request.inputs)
      graph.add(path);
    vector<ir::Module> units;
    Json::Array checked;
    unsigned unit = 0;
    auto &plan = graph.plan();
    bool capture = product == Product::Interface || emit_interface;
    auto translate = [&](front::ModuleUnit &source) {
      front::Context ctx(request);
      ctx.observations.unit = ++unit;
      if (capture)
        graph.translate(ctx, source, true, output == ModuleOutput::Semantic);
      else
        graph.translate_once(ctx, source);
      poll(request.cancel, "parse");
      if (product == Product::Interface)
        return;
      if (product == Product::IR) {
        units.push_back(front::lower(ctx));
        return;
      }
      Json info = product == Product::Tree
                      ? ctx.json()
                      : Json{{"source", source.path},
                             {"status", "accepted"},
                             {"functions", int(ctx.functions.size())},
                             {"records", int(ctx.records.size())},
                             {"warnings", int(source.warnings.size())}};
      if (!source.directives.empty())
        info["module"] = source.summary();
      if (product == Product::Tree)
        result.report = std::move(info);
      else
        checked.push_back(std::move(info));
    };
    for (auto source : plan) {
      translate(*source);
      // CFIR owns its strings and locations. Free the semantic context
      // before allocating the optimizer's working sets.
      if (product == Product::IR)
        ir::optimize(units.back(), request.level);
    }
    // An interface has one input root, last in dependency order. The
    // graph owns its boundary and export indices. Release the parsing
    // context before building the transitive JSON token tables.
    if (capture && !plan.empty())
      result.interface_image =
          graph.image(*plan.back(), output == ModuleOutput::ImportOnly);
    if (product == Product::Check)
      result.report =
          request.dialect.describe({{"format", "cfcpp.check/1"},
                                    {"draft", request.dialect.draft()},
                                    {"target", request.target.name()},
                                    {"sources", std::move(checked)}});
    if (product == Product::IR)
      result.module = ir::merge(std::move(units));
    if (request.export_definitions)
      result.definition_image = graph.definition_image();
    poll(request.cancel, "compile");
  } catch (const Cancelled &c) {
    return failure(string(c.stage), "E.cancelled");
  } catch (const Error &e) {
    if (e.code == "E.driver" || e.code == "E.input" ||
        e.code == "E.project.path")
      return std::unexpected(e);
    result.rejection = e;
    result.interface_image = {};
  }
  return result;
}

Result<Execution> Engine::execute(const ir::Module &module, RunOptions options,
                                  LifetimeTrace *lifetime) const {
  return execute_path(module, std::move(options), lifetime, nullptr);
}
Result<Execution> Engine::execute_path(const ir::Module &module,
                                       RunOptions options,
                                       LifetimeTrace *lifetime,
                                       ir::ChoiceTrace *choices) const {
  if (options.entry.empty())
    options.entry = "main";
  if (!options.argv.empty() &&
      (!options.args.empty() || options.entry != "main"))
    return failure("main arguments cannot be combined with raw --arg or "
                   "alternate entry points");
  if (!options.memory || !options.steps || options.depth <= 0 ||
      options.depth > 1024)
    return failure("invalid VM limits", "E.vm.limit");
  if (options.input.size() > options.memory)
    return failure("VM input exceeds memory limit", "E.vm.limit");
  try {
    ir::VM vm(module, false, options.memory, options.services);
    vm.lifetime = lifetime;
    vm.choices = choices;
    vm.cancel = options.cancel;
    vm.limit = options.steps;
    vm.seed(options.seed);
    vm.depth_limit = options.depth;
    vm.output_limit = options.output_limit;
    vm.input = std::move(options.input);
    vm.program_arguments.push_back(options.program_name.value_or("cfcpp-vm"));
    for (auto &arg : options.argv)
      vm.program_arguments.push_back(std::move(arg));
    Execution result;
    if (auto it = std::ranges::find(module.functions, options.entry,
                                    &ir::Function::name);
        it != module.functions.end())
      result.type = it->result;
    try {
      result.value = vm.run(options.entry, options.args);
    } catch (const Error &e) {
      result.trap = e;
    }
    result.steps = vm.steps;
    result.output = std::move(vm.output);
    result.errors = std::move(vm.errors);
    poll(options.cancel, "vm");
    return result;
  } catch (const Cancelled &c) {
    return failure(string(c.stage), "E.cancelled");
  } catch (const Error &e) {
    return std::unexpected(e);
  }
}

Result<RunReport> Engine::run(CompileRequest request, RunOptions options,
                              const AnalysisOptions *analysis) const {
  if (analysis || request.target != Target{Target::VM, Target::Virtual})
    reset_observers(request);
  if (request.target != Target{Target::VM, Target::Virtual})
    return failure("checked runs require the vm target");
  if (!options.program_name && !request.inputs.empty())
    options.program_name = request.inputs.front();
  if (options.entry.empty())
    options.entry = request.entry;
  request.entry = options.entry;
  if (!options.cancel)
    options.cancel = request.cancel;
  ir::ChoicePlan plan;
  if (analysis) {
    if (auto status = analysis->validate(); !status)
      return std::unexpected(std::move(status).error());
    if (options.steps > 100000000)
      return failure("analysis exceeds the aggregate step limit",
                     "E.analysis.options");
    if (&options.services.get() != &GuestServices::fixed())
      return failure("analysis requires fixed guest services",
                     "E.analysis.options");
    request.choice_plan =
        analysis->model == AnalysisOptions::Model::Arguments ? &plan : nullptr;
  }
  auto lifetime = request.lifetime;
  auto compiled = compile(std::move(request), Product::IR);
  if (!compiled)
    return std::unexpected(std::move(compiled).error());
  RunReport report{std::move(compiled->warnings),
                   std::move(compiled->rejection)};
  if (!report.rejection && analysis) {
    auto paths = explore(*compiled->module, options, lifetime, plan, *analysis);
    if (!paths)
      return std::unexpected(std::move(paths).error());
    report.execution = paths->paths[paths->representative].execution;
    report.analysis = std::move(*paths);
  } else if (!report.rejection) {
    auto executed = execute(*compiled->module, std::move(options), lifetime);
    if (!executed)
      return std::unexpected(std::move(executed).error());
    report.execution = std::move(*executed);
  }
  return report;
}
} // namespace cf
