#include "front/parser.hpp"
#include "front/pp.hpp"
#include "ir/vm.hpp"
#include "tools/link.hpp"
#include <iostream>

namespace cf {
int executeVM(const Options& opt, const ir::Module& m, string entry, bool json) {
    ir::VM vm(m, false, opt.vmMemory);
    vm.limit = opt.vmSteps;
    vm.depthLimit = opt.vmDepth;
    if (opt.vmInput) vm.input = *opt.vmInput;
    if (opt.vmInputFile) vm.input = readFile(*opt.vmInputFile);
    if (vm.input.size() > vm.memoryLimit) fail({}, "VM input exceeds memory limit", "E.vm.limit");
    if (entry.empty()) entry = "main";
    if (!opt.programArguments.empty() && (!opt.arguments.empty() || entry != "main"))
        fail("main arguments cannot be combined with raw --arg or alternate entry points");
    vm.programArguments.push_back(
        opt.programName.value_or(opt.inputs.empty() ? "cfcpp-vm" : opt.inputs.front()));
    for (auto& arg : opt.programArguments)
        vm.programArguments.push_back(arg);
    auto result = vm.run(entry, opt.arguments);
    if (json) {
        opt.sendJson(m.dialect.describe({{"result", int64_t(result)},
                                         {"stdout", vm.output},
                                         {"stderr", vm.errors},
                                         {"steps", int64_t(vm.steps)}}));
        return 0;
    }
    std::cout << vm.output;
    std::cerr << vm.errors;
    return result & 255;
}
int compile(const Options& opt) {
    using enum Action;
    if (opt.inputs.empty()) fail("expected a C++ source file");
    if (opt.inputs.size() != 1 && opt.action != Link && opt.action != Check && opt.action != Vm)
        fail("expected one source for this output mode");
    vector<ir::Module> units;
    string entryName = opt.entry;
    vector<string> objects;
    Json::Array checked;
    for (auto& path : opt.inputs) {
        if (path.ends_with(".o") || path.ends_with(".obj") || path.ends_with(".a") ||
            path.ends_with(".lib")) {
            if (opt.action != Link) fail("object input requires linking");
            objects.push_back(path);
            continue;
        }
        if (path.ends_with(".cfvm") || path.ends_with(".cfir")) {
            string entry;
            auto m = ir::loadImage(Json::parse(readFile(path)), entry);
            if (opt.stdSet && m.dialect != opt.dialect)
                fail({}, "language mode does not match the module", "E.ir.dialect");
            if (opt.targetSet && m.target != opt.target)
                fail("input target does not match command line");
            if (entryName.empty() && !entry.empty()) entryName = entry;
            units.push_back(std::move(m));
            continue;
        }
        auto pp = front::Preprocessor(opt).run(path);
        front::Context ctx(opt);
        front::Parser parser(ctx, pp.parserTokens());
        parser.translationUnit();
        if (opt.action == EmitAST) {
            opt.sendJson(ctx.json());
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
            opt.sendJson(module.json());
            return 0;
        }
        if (opt.action == Analyze) {
            opt.sendJson(ir::analyze(module));
            return 0;
        }
        units.push_back(std::move(module));
    }
    if (opt.action == Check) {
        if (opt.json)
            opt.sendJson(opt.dialect.describe({{"format", "cfcpp.check/1"},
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
        if (units.size() != 1) fail("execution needs one module");
        return executeVM(opt, units.front(), entryName, opt.json);
    }
    if (opt.action == Link && !units.empty() && opt.entry.empty() &&
        (opt.sysroot.empty() || opt.freestanding || opt.nostdlib) &&
        (units.front().target.os == Target::Darwin || units.front().target.os == Target::Windows))
        ir::wrapMain(units.front());
    return emitNative(opt, units, objects);
}
} // namespace cf
