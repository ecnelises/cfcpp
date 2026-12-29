#include "engine/engine.hpp"
#include "ir/link.hpp"
#include "ir/vm.hpp"
#include "tools/dependencies.hpp"
#include "tools/link.hpp"
#include <algorithm>

namespace cf {
Result<int> compile(const Options &opt) {
  using enum Action;
  if (opt.inputs.empty())
    return failure("expected a C++ source file");
  if (!opt.windows_manifest.empty()) {
    if (!opt.project.contains(opt.windows_manifest))
      return failure("cannot open manifest '" + opt.windows_manifest + "'",
                     "E.driver.pe");
    if (same_path(opt.project, opt.windows_manifest,
                  native_output(opt, opt.target)) ||
        same_path(opt.project, opt.windows_manifest, opt.module_output))
      return failure("use distinct manifest and output paths", "E.driver.pe");
  }
  if ((opt.action == Object || opt.action == Assembly) &&
      opt.inputs.size() > 1 && opt.output.empty() &&
      opt.module_output.empty() && !opt.export_definitions && !opt.gc_ir &&
      opt.tool == "cfcpp") {
    // -c and /c compile each translation unit independently. Check the
    // complete output set before writing even the first object.
    vector<string> outputs;
    for (auto &src : opt.inputs) {
      if (src == "-")
        return failure("use a single source with standard input");
      auto unit = opt;
      unit.inputs = {src};
      auto path = native_output(unit, unit.target);
      if (!unit.cl_object.empty())
        path = (fs::path(unit.cl_object) / path).string();
      auto same = [&](const string &other) {
        return same_path(opt.project, path, other);
      };
      if (std::ranges::any_of(outputs, same) ||
          std::ranges::any_of(opt.response_files, same) ||
          std::ranges::any_of(opt.inputs, same))
        return failure("conflicting output '" + path + "'", "E.driver.output");
      outputs.push_back(std::move(path));
    }
    for (size_t i = 0; i < opt.inputs.size(); ++i) {
      auto unit = opt;
      unit.inputs = {opt.inputs[i]};
      unit.output = outputs[i];
      auto status = compile(unit);
      if (!status || *status)
        return status;
    }
    return 0;
  }
  if (opt.inputs.size() != 1 && opt.action != Link && opt.action != Check &&
      opt.action != Vm && opt.action != EmitIR && opt.action != Analyze)
    return failure("expected one source for this output mode");
  if (opt.action == Object || opt.action == Assembly ||
      (opt.action == Link && !opt.shared)) {
    auto output = native_output(opt, opt.target);
    if (output != "-") {
      auto same = [&](const string &src) {
        return same_path(opt.project, output, src);
      };
      if (std::ranges::any_of(opt.inputs, same) ||
          std::ranges::any_of(opt.response_files, same))
        return failure("conflicting output '" + output + "'",
                       "E.driver.output");
    }
  }
  if (!opt.module_output.empty() || opt.export_definitions) {
    auto output =
        opt.action == Object ? native_output(opt, opt.target) : opt.output;
    auto same = [&](const string &a, const string &b) {
      return same_path(opt.project, a, b);
    };
    if (!opt.module_output.empty() &&
        (opt.inputs.size() != 1 || opt.action == EmitBMI ||
         same(opt.module_output, output) ||
         (opt.inputs.front() != "-" &&
          same(opt.module_output, opt.inputs.front()))))
      return failure("use distinct object and module outputs with one source");
    if (opt.export_definitions &&
        (opt.inputs.size() != 1 || same(opt.odr_output, opt.module_output) ||
         same(opt.odr_output, output) ||
         same(opt.odr_output, opt.inputs.front())))
      return failure("use distinct outputs with one source for --odr-output");
    // An interface is written before the linker is invoked.
    if (opt.shared)
      if (auto result = import_library(opt, opt.target); !result)
        return std::unexpected(std::move(result).error());
  }
  vector<ir::Module> units;
  CompileRequest request = opt;
  DependencyOutput deps(opt);
  deps.observe(request);
  request.inputs.clear();
  string entry_name = opt.entry;
  vector<string> objects;
  for (auto &path : opt.inputs) {
    if (path.ends_with(".o") || path.ends_with(".obj") ||
        path.ends_with(".a") || path.ends_with(".lib")) {
      if (opt.action != Link)
        return failure("object input requires linking");
      objects.push_back(path);
      continue;
    }
    if (path.ends_with(".cfodr")) {
      if (opt.action != Check && opt.action != Link)
        return failure("a definition index requires checking or linking");
      request.definition_files.push_back(path);
      continue;
    }
    if (path.ends_with(".cfvm") || path.ends_with(".cfir")) {
      string entry;
      auto image = opt.project.json(path);
      if (!image)
        return std::unexpected(std::move(image).error());
      auto m = ir::load_image(*image, entry);
      if (opt.std_set && m.dialect != opt.dialect)
        return failure("language mode does not match the module",
                       "E.ir.dialect");
      if (opt.target_set && m.target != opt.target)
        return failure("input target does not match command line");
      if (entry_name.empty() && !entry.empty())
        entry_name = entry;
      units.push_back(std::move(m));
      continue;
    }
    request.inputs.push_back(path);
  }
  Json index;
  auto finish = [&](Result<int> status) -> Result<int> {
    if (status && *status == 0 && opt.export_definitions) {
      auto data = index.dump(opt.pretty);
      if (auto written = write_file(opt.odr_output, data + "\n"); !written)
        return std::unexpected(std::move(written).error());
    }
    return status;
  };
  bool sources = !request.inputs.empty();
  request.source_run =
      opt.action == Vm && units.empty() && opt.module_output.empty();
  if (!sources && (opt.export_definitions || !opt.module_output.empty() ||
                   opt.action == EmitBMI))
    return failure("module or definition output requires a C++ source file");
  if (sources || !request.definition_files.empty()) {
    Product product = !sources || opt.action == Check ? Product::Check
                      : opt.action == EmitAST         ? Product::Tree
                      : opt.action == EmitBMI         ? Product::Interface
                                                      : Product::IR;
    auto output = opt.semantic_only            ? ModuleOutput::Semantic
                  : opt.import_only            ? ModuleOutput::ImportOnly
                  : !opt.module_output.empty() ? ModuleOutput::Replay
                                               : ModuleOutput::None;
    auto compiled = Engine{}.compile(std::move(request), product, output);
    if (!compiled)
      return std::unexpected(std::move(compiled).error());
    if (compiled->rejection)
      return std::unexpected(std::move(*compiled->rejection));
    if (auto status = deps.emit(); !status)
      return std::unexpected(std::move(status).error());
    if (opt.action == EmitBMI)
      return opt.send_json(compiled->interface_image);
    if (!opt.module_output.empty()) {
      auto data = compiled->interface_image.dump(opt.pretty);
      if (auto status = write_file(opt.module_output, data + "\n"); !status)
        return std::unexpected(std::move(status).error());
    }
    if (opt.export_definitions)
      index = std::move(compiled->definition_image);
    if (opt.action == EmitAST || opt.action == Check)
      return finish(opt.action == Check && !opt.json
                        ? Result<int>(0)
                        : opt.send_json(compiled->report));
    if (sources)
      units.push_back(std::move(*compiled->module));
  } else if (opt.action == Check) {
    if (!opt.json)
      return 0;
    return opt.send_json(opt.dialect.describe({{"format", "cfcpp.check/1"},
                                               {"draft", opt.dialect.draft()},
                                               {"target", opt.target.name()},
                                               {"sources", Json::Array{}}}));
  }
  if (units.size() > 1) {
    auto merged = ir::merge(std::move(units));
    units.clear();
    units.push_back(std::move(merged));
  }
  // Check and merge every definition first. An unused duplicate strong
  // definition is still an ODR error, even with whole-program selection.
  if (opt.gc_ir) {
    if (units.empty())
      return failure("--gc-ir requires source or IR input", "E.driver.gc");
    auto &module = units.front();
    auto roots = opt.keep_symbols;
    auto entry = entry_name.empty() ? "main" : entry_name;
    if (std::ranges::none_of(module.functions,
                             [&](const auto &f) { return f.name == entry; }))
      return failure("missing IR entry function '" + entry + "'",
                     "E.link.root");
    roots.push_back(entry);
    ir::select_definitions(module, ir::DefinitionScope::Program, roots);
    module.verify();
  }
  if (opt.action == EmitIR || opt.action == Analyze) {
    if (units.empty())
      return failure("expected an input module");
    auto &module = units.front();
    return opt.send_json(opt.action == EmitIR ? module.json()
                                              : ir::analyze(module));
  }
  if (opt.action == Vm) {
    if (units.size() != 1)
      return failure("execution needs one module");
    return execute_vm(opt, units.front(), entry_name, opt.json);
  }
  return finish(emit_native(opt, std::move(units), objects));
}
} // namespace cf
