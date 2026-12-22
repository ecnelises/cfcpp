#include "front/pp.hpp"
#include "ir/ir.hpp"
#include "ir/vm.hpp"
#include "tools/link.hpp"
#include "tools/options.hpp"
#include <algorithm>
#include <charconv>
#include <iostream>
#include <unistd.h>

namespace cf {
namespace {
string usage() {
    return R"(cfcpp 0.1 (experimental)
  cfcpp [options] source.cpp... [-o file]
  cfcpp-fe [-std=c++20|c++23|c++26|future] [--target=arch-os] source.cpp
  cfcpp-opt [-O0|-O1|-O2|--verify|--analyze] [module.json|-]
  cfcpp-codegen [-c|-S] [module.json|-] -o file
  cfcpp-vm [--entry=name] [--arg=integer ...] [module.json|-] [-- program-args...]
  --stdin=file|-  --input=text  --argv0=name  --steps=n  --memory=bytes  --depth=n
  cfcpp-scan-deps [--format=p1689|full] source...
  cfcpp-check [-std=c++23] source...
  cfcpp-check --matrix source...
  cfcpp-check --headers [-std=c++23]
  --emit-ast  --emit-ir  --run  --target=vm  --entry=name  --arg=number
  -fsyntax-only  --tokens  --scan-deps  -I dir  -D key=value  -U key
  --sysroot=dir  --resource-dir=dir  --ld=path  -ffreestanding  -nostdlib
  --list-proposals  --proposal=PnnnnRn (requires -std=future)
  --list-targets  --version  --json  --pretty  --help
)";
}
} // namespace
void Options::parse(int argc, char** argv) {
    vector<string> requested;
    tool = fs::path(argv[0]).filename();
    if (tool == "cfcpp-opt") {
        action = Action::Optimize;
        level = 2;
    } else if (tool == "cfcpp-vm")
        action = Action::Vm;
    else if (tool == "cfcpp-codegen")
        action = Action::Codegen;
    else if (tool == "cfcpp-fe")
        action = Action::EmitIR;
    else if (tool == "cfcpp-scan-deps")
        action = Action::Scan;
    else if (tool == "cfcpp-check") {
        action = Action::Check;
        json = true;
    }
    for (int i = 1; i < argc && string_view(argv[i]) != "--"; ++i)
        if (string_view(argv[i]) == "--json" || string_view(argv[i]) == "-fdiagnostics-format=json")
            json = true;
    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        auto next = [&]() -> string {
            if (++i >= argc) fail("missing argument to '" + a + "'");
            return argv[i];
        };
        auto value = [&] { return a.substr(a.find('=') + 1); };
        if (a == "--") {
            auto& rest = action == Action::Vm && !inputs.empty() ? programArguments : inputs;
            while (++i < argc)
                rest.push_back(argv[i]);
            break;
        }
        if (a == "--run") {
            action = Action::Vm;
            if (!targetSet) target = Target::parse("vm");
        } else if (a == "--link")
            action = Action::Link;
        else if (a == "--help" || a == "-h")
            action = Action::Help;
        else if (a == "--version")
            action = Action::Version;
        else if (a == "--list-proposals")
            action = Action::Proposals;
        else if (a == "--proposal" || a.starts_with("--proposal="))
            requested.push_back(a == "--proposal" ? next() : value());
        else if (a == "--list-targets" || a == "--print-targets")
            action = Action::Targets;
        else if (a == "--json" || a == "-fdiagnostics-format=json")
            json = true;
        else if (a == "--pretty")
            pretty = true;
        else if (a == "-v" || a == "--verbose")
            verbose = true;
        else if (a == "-o")
            output = next();
        else if (a.starts_with("-o"))
            output = a.substr(2);
        else if (a == "-O0" || a == "-O1" || a == "-O2" || a == "-O3")
            level = a[2] - '0';
        else if (a == "-O")
            level = 1;
        else if (a.starts_with("-std=") || a.starts_with("--std=")) {
            dialect = Dialect::parse(value());
            stdSet = true;
        } else if (a.starts_with("--target=") || a == "-target" || a == "--target") {
            target = Target::parse(a.contains('=') ? value() : next());
            targetSet = true;
        } else if (a == "--verify")
            action = Action::Verify;
        else if (a == "--analyze")
            action = Action::Analyze;
        else if (a == "--emit-ir" || a == "-emit-ir")
            action = Action::EmitIR;
        else if (a == "--emit-ast")
            action = Action::EmitAST;
        else if (a == "--tokens")
            action = Action::Tokens;
        else if (a == "-fsyntax-only" || a == "--check")
            action = Action::Check;
        else if (a == "--matrix")
            action = Action::Matrix;
        else if (a == "--headers")
            action = Action::Headers;
        else if (a == "--scan-deps")
            action = Action::Scan;
        else if (a == "-E")
            action = Action::Preprocess;
        else if (a == "-S")
            action = Action::Assembly;
        else if (a == "-c")
            action = tool == "cfcpp-codegen" ? Action::Codegen : Action::Object;
        else if (a == "-ffreestanding")
            freestanding = true;
        else if (a == "-nostdlib")
            nostdlib = true;
        else if (a == "-nostdinc" || a == "-nostdinc++")
            nostdinc = true;
        else if (a.starts_with("--sysroot="))
            sysroot = value();
        else if (a.starts_with("--resource-dir="))
            resources = value();
        else if (a.starts_with("--ld="))
            linker = value();
        else if (a.starts_with("--format="))
            scanFormat = value();
        else if (a == "--entry" || a.starts_with("--entry="))
            entry = a == "--entry" ? next() : value();
        else if (a.starts_with("--input="))
            vmInput = value();
        else if (a.starts_with("--stdin="))
            vmInputFile = value();
        else if (a.starts_with("--argv0="))
            programName = value();
        else if (a.starts_with("--steps=") || a.starts_with("--memory=") ||
                 a.starts_with("--depth=")) {
            auto text = value();
            uint64_t n;
            auto end = text.data() + text.size();
            auto r = std::from_chars(text.data(), end, n);
            if (r.ec != std::errc{} || r.ptr != end || !n || n > INT64_MAX)
                fail("expected a positive VM limit");
            if (a.starts_with("--steps="))
                vmSteps = n;
            else if (a.starts_with("--memory="))
                vmMemory = n;
            else {
                if (n > 1024) fail("maximum VM call depth is 1024");
                vmDepth = int(n);
            }
        } else if (a.starts_with("--arg=")) {
            auto text = value();
            int64_t n;
            auto r = std::from_chars(text.data(), text.data() + text.size(), n);
            if (r.ec != std::errc{} || r.ptr != text.data() + text.size())
                fail("expected integer --arg");
            arguments.push_back(n);
        } else if (a.starts_with("-I"))
            include.emplace_back(a.size() == 2 ? next() : a.substr(2));
        else if (a.starts_with("-D") || a.starts_with("-U"))
            defines.emplace_back(a[1], a.size() == 2 ? next() : a.substr(2));
        else if (a.starts_with("-l") || a.starts_with("-L"))
            link.push_back(a.size() == 2 ? a + next() : a);
        else if (a != "-" && a.starts_with('-'))
            fail("unknown option '" + a + "'");
        else
            inputs.push_back(std::move(a));
    }
    for (auto& paper : requested)
        dialect.enable(paper);
    if (vmInput && vmInputFile) fail("choose either --stdin or --input");
    if (vmInputFile == "-" && (inputs.empty() || std::ranges::find(inputs, "-") != inputs.end()))
        fail("standard input cannot supply both VM input and source or IR");
    if (resources.empty()) {
        std::error_code ec;
        fs::path exe = fs::read_symlink("/proc/self/exe", ec);
        if (ec) exe = fs::absolute(argv[0]);
        auto prefix = exe.parent_path().parent_path();
        for (auto& base :
             {prefix / "lib/cfcpp", prefix.parent_path() / "lib", fs::current_path() / "lib"})
            if (fs::is_directory(base / "c++/include")) {
                resources = base;
                break;
            }
    }
}
void Options::send(string_view data) const {
    writeFile(output.empty() ? "-" : output, data);
}
void Options::sendJson(const Json& v) const {
    send(v.dump(pretty) + "\n");
}
int run(const Options& opt) {
    using enum Action;
    if (opt.action == Help) {
        opt.send(usage());
        return 0;
    }
    if (opt.action == Version) {
        if (opt.json)
            opt.sendJson({{"name", "cfcpp"},
                          {"version", "0.1"},
                          {"host", Target::host().name()},
                          {"ir", "cfcpp.ir/1"}});
        else
            opt.send("cfcpp 0.1 (experimental) " + Target::host().name() + "\n");
        return 0;
    }
    if (opt.action == Proposals) {
        opt.sendJson(Dialect::available());
        return 0;
    }
    if (opt.action == Targets) {
        Json::Array list;
        string text;
        for (auto& t : targets) {
            list.push_back({{"target", t.name()},
                            {"format", t.format()},
                            {"long_bytes", t.longSize()},
                            {"abi", t.os == Target::Virtual   ? "checked-lp64"
                                    : t.os == Target::Windows ? "mingw-ucrt"
                                    : t.os == Target::Darwin  ? "darwin"
                                                              : "sysv"}});
            text += t.name() + "\n";
        }
        if (opt.json)
            opt.sendJson(list);
        else
            opt.send(text);
        return 0;
    }
    if (opt.tool == "cfcpp-opt" || opt.tool == "cfcpp-codegen" || opt.tool == "cfcpp-vm") {
        if (opt.inputs.size() > 1) fail("expected one IR module");
        string entry = opt.entry;
        auto m =
            ir::loadImage(Json::parse(readFile(opt.inputs.empty() ? "-" : opt.inputs[0])), entry);
        if (opt.stdSet && m.dialect != opt.dialect)
            fail({}, "language mode does not match the module", "E.ir.dialect");
        if (opt.targetSet && m.target != opt.target) fail("target does not match the module");
        if (opt.action == Verify) {
            opt.sendJson({{"valid", true}});
            return 0;
        }
        if (opt.action == Analyze) {
            opt.sendJson(ir::analyze(m));
            return 0;
        }
        ir::optimize(m, opt.level);
        if (opt.action == Optimize) {
            opt.sendJson(m.json());
            return 0;
        }
        if (opt.action == Vm) return executeVM(opt, m, entry, true);
        if (opt.action == Link || opt.action == Codegen || opt.action == Assembly) {
            if (opt.action == Link && opt.entry.empty() &&
                (opt.sysroot.empty() || opt.freestanding || opt.nostdlib) &&
                (m.target.os == Target::Darwin || m.target.os == Target::Windows))
                ir::wrapMain(m);
            return emitNative(opt, {m});
        }
        fail("invalid IR action");
    }
    if (opt.action == Matrix || opt.action == Headers) return audit(opt);
    if (opt.action == Preprocess || opt.action == Tokens) return front::preprocessCommand(opt);
    if (opt.action == Scan) {
        opt.sendJson(front::scan(opt));
        return 0;
    }
    return compile(opt);
}
} // namespace cf
int main(int argc, char** argv) {
    cf::Options opt;
    auto diagnose = [&](const cf::Error& e) {
        if (opt.json)
            std::cerr << e.json().dump() << '\n';
        else {
            std::cerr << (e.loc ? e.loc.str() : "cfcpp") << ": error [" << e.code
                      << "]: " << e.what() << '\n';
            for (auto& [where, note] : e.notes)
                std::cerr << (where ? where.str() : "cfcpp") << ": note: " << note << '\n';
        }
        return 1;
    };
    try {
        opt.parse(argc, argv);
        return cf::run(opt);
    } catch (const cf::Error& e) {
        return diagnose(e);
    } catch (const std::exception& e) {
        return diagnose({{}, e.what(), "E.input"});
    }
}
