#include "front/parser.hpp"
#include "front/pp.hpp"
#include "ir/vm.hpp"
#include "tools/link.hpp"
#include <iostream>

namespace cf {
int execute_vm(const Options &opt, const ir::Module &m, string entry,
               bool json) {
  ir::VM vm(m, false, opt.vm_memory);
  vm.limit = opt.vm_steps;
  vm.depth_limit = opt.vm_depth;
  if (opt.vm_input)
    vm.input = *opt.vm_input;
  if (opt.vm_input_file)
    vm.input = read_file(*opt.vm_input_file);
  if (vm.input.size() > vm.memory_limit)
    fail({}, "VM input exceeds memory limit", "E.vm.limit");
  if (entry.empty())
    entry = "main";
  if (!opt.program_arguments.empty() &&
      (!opt.arguments.empty() || entry != "main"))
    fail("main arguments cannot be combined with raw --arg or alternate entry "
         "points");
  vm.program_arguments.push_back(opt.program_name.value_or(
      opt.inputs.empty() ? "cfcpp-vm" : opt.inputs.front()));
  for (auto &arg : opt.program_arguments)
    vm.program_arguments.push_back(arg);
  auto result = vm.run(entry, opt.arguments);
  if (json) {
    opt.send_json(m.dialect.describe({{"result", int64_t(result)},
                                      {"stdout", vm.output},
                                      {"stderr", vm.errors},
                                      {"steps", int64_t(vm.steps)}}));
    return 0;
  }
  std::cout << vm.output;
  std::cerr << vm.errors;
  return result & 255;
}
int compile(const Options &opt) {
  using enum Action;
  if (opt.inputs.empty())
    fail("expected a C++ source file");
  if (opt.inputs.size() != 1 && opt.action != Link && opt.action != Check &&
      opt.action != Vm)
    fail("expected one source for this output mode");
  vector<ir::Module> units;
  string entry_name = opt.entry;
  vector<string> objects;
  Json::Array checked;
  for (auto &path : opt.inputs) {
    if (path.ends_with(".o") || path.ends_with(".obj") ||
        path.ends_with(".a") || path.ends_with(".lib")) {
      if (opt.action != Link)
        fail("object input requires linking");
      objects.push_back(path);
      continue;
    }
    if (path.ends_with(".cfvm") || path.ends_with(".cfir")) {
      string entry;
      auto m = ir::load_image(Json::parse(read_file(path)), entry);
      if (opt.std_set && m.dialect != opt.dialect)
        fail({}, "language mode does not match the module", "E.ir.dialect");
      if (opt.target_set && m.target != opt.target)
        fail("input target does not match command line");
      if (entry_name.empty() && !entry.empty())
        entry_name = entry;
      units.push_back(std::move(m));
      continue;
    }
    auto pp = front::Preprocessor(opt).run(path);
    front::Context ctx(opt);
    front::Parser parser(ctx, pp.parser_tokens());
    parser.translation_unit();
    if (opt.action == EmitAST) {
      opt.send_json(ctx.json());
      return 0;
    }
    if (opt.action == Check) {
      checked.push_back({{"source", path},
                         {"status", "accepted"},
                         {"functions", int(ctx.functions.size())},
                         {"records", int(ctx.records.size())},
                         {"warnings", int(pp.warnings.size())}});
      continue;
    }
    auto module = front::lower(ctx);
    ir::optimize(module, opt.level);
    if (opt.action == EmitIR) {
      opt.send_json(module.json());
      return 0;
    }
    if (opt.action == Analyze) {
      opt.send_json(ir::analyze(module));
      return 0;
    }
    units.push_back(std::move(module));
  }
  if (opt.action == Check) {
    if (opt.json)
      opt.send_json(opt.dialect.describe({{"format", "cfcpp.check/1"},
                                          {"draft", opt.dialect.draft()},
                                          {"target", opt.target.name()},
                                          {"sources", std::move(checked)}}));
    return 0;
  }
  if (units.size() > 1) {
    auto merged = ir::merge(std::move(units));
    units.clear();
    units.push_back(std::move(merged));
  }
  if (opt.action == Vm) {
    if (units.size() != 1)
      fail("execution needs one module");
    return execute_vm(opt, units.front(), entry_name, opt.json);
  }
  if (opt.action == Link && !units.empty() && opt.entry.empty() &&
      (opt.sysroot.empty() || opt.freestanding || opt.nostdlib) &&
      (units.front().target.os == Target::Darwin ||
       units.front().target.os == Target::Windows))
    ir::wrap_main(units.front());
  return emit_native(opt, units, objects);
}
} // namespace cf
