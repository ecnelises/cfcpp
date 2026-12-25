#include "engine/engine.hpp"
#include "ir/vm.hpp"
#include "tools/link.hpp"

namespace cf {
Result<int> compile(const Options &opt) {
  using enum Action;
  if (opt.inputs.empty())
    return failure("expected a C++ source file");
  if (opt.inputs.size() != 1 && opt.action != Link && opt.action != Check &&
      opt.action != Vm && opt.action != EmitIR && opt.action != Analyze)
    return failure("expected one source for this output mode");
  if (!opt.module_output.empty() &&
      (opt.inputs.size() != 1 || opt.action == EmitBMI ||
       opt.module_output == opt.output))
    return failure("use distinct object and module outputs with one source");
  vector<ir::Module> units;
  CompileRequest request = opt;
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
  if (!request.inputs.empty()) {
    Product product = opt.action == Check     ? Product::Check
                      : opt.action == EmitAST ? Product::Tree
                      : opt.action == EmitBMI ? Product::Interface
                                              : Product::IR;
    auto output = opt.import_only              ? ModuleOutput::ImportOnly
                  : !opt.module_output.empty() ? ModuleOutput::Replay
                                               : ModuleOutput::None;
    auto compiled = Engine{}.compile(std::move(request), product, output);
    if (!compiled)
      return std::unexpected(std::move(compiled).error());
    if (compiled->rejection)
      return std::unexpected(std::move(*compiled->rejection));
    if (opt.action == EmitBMI)
      return opt.send_json(compiled->interface_image);
    if (!opt.module_output.empty()) {
      auto data = compiled->interface_image.dump(opt.pretty);
      if (auto status = write_file(opt.module_output, data + "\n"); !status)
        return std::unexpected(std::move(status).error());
    }
    if (opt.action == EmitAST || opt.action == Check)
      return opt.action == Check && !opt.json ? Result<int>(0)
                                              : opt.send_json(compiled->report);
    units.push_back(std::move(*compiled->module));
  } else if (opt.action == EmitBMI || !opt.module_output.empty()) {
    return failure("module output requires a C++ source file");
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
  return emit_native(opt, std::move(units), objects);
}
} // namespace cf
