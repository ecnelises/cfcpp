#include "engine/protocol.hpp"
#include "front/pp.hpp"
#include "ir/ir.hpp"
#include "ir/vm.hpp"
#include "tools/arguments.hpp"
#include "tools/dependencies.hpp"
#include "tools/link.hpp"
#include "tools/options.hpp"
#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace cf {
namespace {
// In a mixed C/C++ build CMake propagates the C linker's target and
// incremental linking settings to the C++ driver. Do not infer an ABI or
// enable CL argument parsing. Paths containing a directory remain inputs.
bool pe_option(string_view arg, string_view key) {
  if (arg.size() < key.size() || arg[0] != '/' ||
      arg.find_first_of("/\\", 1) != string_view::npos)
    return false;
  for (size_t i = 1; i < key.size(); ++i) {
    char c = arg[i];
    if (c >= 'A' && c <= 'Z')
      c += 'a' - 'A';
    if (c != key[i])
      return false;
  }
  return true;
}

string usage() {
  return R"(cfcpp 0.1 (experimental)
  cfcpp [options] source.cpp... [-o file]
  cfcpp-cl or cfcpp --driver-mode=cl  Windows x64 /MD option subset
    /std:c++20|c++23preview|c++latest /Od /O1 /O2 /c /Fo /Fe /Zs /I /FI /D /U
    /w /W0 /Zl /showIncludes /LD /link /LIBPATH:dir /OUT:file /IMPLIB:file
  @file  text response file (CL quoting in CL mode)
  --rsp-quoting=posix|windows  override host quoting for following @files
  -M|-MM|-MD|-MMD [-MF file] [-MT target] [-MQ target] [-MP]
  -w  suppress warning output
  cfcpp --request [job.json|-]  read one cfcpp.request/1, write cfcpp.result/1
  cfcpp --replay [result.json|-]  rerun and compare a saved check or run
  cfcpp-fe [-std=c++20|c++23|c++26|future] [--target=arch-os] source.cpp...
  cfcpp-opt [-O0|-O1|-O2|--verify|--analyze] [module.json|-]
  cfcpp-codegen [-c|-S] [module.json|-] -o file
  cfcpp-vm [--entry=name] [--arg=integer ...] [module.json|-] [-- program-args...]
  cfcpp-vm --batch module.json  read one JSON request per line from stdin
  --stdin=file|-  --input=text  --argv0=name  --steps=n  --memory=bytes  --depth=n
  --trace-lifetime  observe range temporaries with --run --json
  cfcpp-scan-deps [--format=p1689|full] source...
  --scan-object path  set the primary object for a single dependency scan
  cfcpp-check [-std=c++23] source...
  cfcpp-check --matrix [--trace-specializations] [--trace-semantics] source...
  cfcpp-check --headers [-std=c++23]
  --eager-library  check unused inline definitions in target C++ headers
  -fstacktrace     record call sites even in units without <stacktrace>
  -fms-extensions  enable Windows x64 SDK declarations and _MSC_EXTENSIONS
  -fcontracts=ignore|observe|enforce|quick-enforce  (default enforce)
  --precompile [-o name.cfmi]  --module-file=[name=]file.cfmi
  --module-path=dir  --module-output=name.cfmi
  --module-import-only  --module-semantic-only
  --odr-output=file.cfodr  write definition index with -c or -fsyntax-only
  -fsyntax-only a.cfodr b.cfodr  compare previously compiled definitions
  --target=x86_64-windows-gnu | --target=x86_64-windows-msvc
  --target=wasm64  emit a freestanding WebAssembly Memory64 module
  --emit-ast  --emit-ir  --run  --target=vm  --entry=name  --arg=number
  --gc-ir [--keep-symbol=name]  keep definitions reachable from the program entry
  -ffunction-sections  -fdata-sections  package individual COFF definitions
  -Wl,--gc-sections  -Wl,--no-gc-sections  choose section retention at link time
  -fsyntax-only  --tokens  --scan-deps  -D key=value  -U key
  -include file  -I dir  -isystem dir  -idirafter dir  -nostdinc
  --sysroot=dir  --resource-dir=dir  --ld=path  -ffreestanding  -nostdlib
  -shared [--implib=path]  build a Windows x64 DLL and import library
  --windows-manifest=path  --stack-reserve=bytes  Windows executable options
  /machine:x64  require an x64 Windows link (both Windows ABIs)
  /incremental:no  link the complete Windows image
  --list-proposals  --proposal=PnnnnRn  --resolution=CWGnnnn-YYYYMMDD
                    (selections require -std=future)
  --list-targets  --version  --json  --pretty  --help
)";
}
} // namespace
Result<void> Options::parse(int count, char **raw) {
  vector<string> requested, resolutions;
  bool pe_link = false;
  tool = fs::path(raw[0]).filename().string();
#ifdef _WIN32
  for (char &c : tool)
    if (c >= 'A' && c <= 'Z')
      c += 'a' - 'A';
  if (tool.ends_with(".exe"))
    tool.resize(tool.size() - 4);
#endif
  string_view first = count >= 2 ? raw[1] : "";
  if (tool == "cfcpp" && (first == "--request" || first == "--replay")) {
    if (count > 3)
      return failure("expected one JSON file or standard input");
    action = first == "--replay" ? Action::Replay : Action::Request;
    inputs.push_back(count == 3 ? raw[2] : "-");
    return {};
  }
  auto normalized = driver_arguments(*this, count, raw);
  if (!normalized)
    return std::unexpected(std::move(normalized).error());
  auto &argv = *normalized;
  auto argc = argv.size();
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
  for (size_t i = 1; i < argc && string_view(argv[i]) != "--"; ++i)
    if (string_view(argv[i]) == "--json" || string_view(argv[i]) == "--batch" ||
        string_view(argv[i]) == "-fdiagnostics-format=json")
      json = true;
  bool suppress_warnings = false;
  for (size_t i = 1; i < argc; ++i) {
    string a = argv[i];
    // Normalize options taking a separate argument before dispatch. This
    // keeps a missing argument on the ordinary diagnostic path.
    if (a == "-MF" || a == "-MT" || a == "-MQ" || a == "-o" || a == "-x" ||
        a == "-include" || a == "--include" || a == "-I" || a == "-isystem" ||
        a == "-idirafter" || a == "-D" || a == "-U" || a == "-L" || a == "-l" ||
        a == "--entry" || a == "--proposal" || a == "--resolution" ||
        a == "--target" || a == "--module-file" || a == "--module-path" ||
        a == "--module-output" || a == "--odr-output" || a == "--implib" ||
        a == "--scan-object" || a == "-target") {
      if (++i >= argc)
        return failure("missing argument to '" + a + "'");
      if (a == "-target")
        a = "--target";
      if (a == "-include")
        a = "--include";
      if (a.starts_with("--"))
        a += '=';
      a += argv[i];
    }
    auto value = [&] { return a.substr(a.find('=') + 1); };
    if (a == "--") {
      auto &rest =
          action == Action::Vm && !inputs.empty() ? program_arguments : inputs;
      while (++i < argc)
        rest.push_back(argv[i]);
      break;
    }
    if (a == "--run") {
      action = Action::Vm;
      if (!target_set)
        target = {Target::VM, Target::Virtual};
    } else if (a == "--link")
      action = Action::Link;
    else if (a == "--help" || a == "-h")
      action = Action::Help;
    else if (a == "--version")
      action = Action::Version;
    else if (a == "--list-proposals")
      action = Action::Proposals;
    else if (a.starts_with("--proposal="))
      requested.push_back(value());
    else if (a.starts_with("--resolution="))
      resolutions.push_back(value());
    else if (a == "--list-targets" || a == "--print-targets")
      action = Action::Targets;
    else if (a == "--json" || a == "-fdiagnostics-format=json")
      json = true;
    else if (a == "-w")
      suppress_warnings = true;
    else if (a == "--trace-lifetime")
      trace_lifetime = true;
    else if (a == "--trace-specializations")
      trace_specializations = true;
    else if (a == "--trace-semantics")
      trace_semantics = true;
    else if (a == "--pretty")
      pretty = true;
    else if (a == "-v" || a == "--verbose")
      verbose = true;
    else if (a == "-M" || a == "-MM" || a == "-MD" || a == "-MMD") {
      dep_generate = true;
      dep_only = a == "-M" || a == "-MM";
      dep_users = a == "-MM" || a == "-MMD";
    } else if (a == "-MP")
      dep_phony = true;
    else if (a.starts_with("-MF") || a.starts_with("-MT") ||
             a.starts_with("-MQ")) {
      if (a.size() == 3)
        return failure("missing argument to '" + a + "'");
      if (a[2] == 'F')
        dep_file = a.substr(3);
      else
        dep_targets.emplace_back(a.substr(3), a[2] == 'Q');
    } else if (a == "-xc++" || a == "-xc++-module" || a == "-xnone")
      force_cpp = a != "-xnone";
    else if (a.starts_with("-o"))
      output = a.substr(2);
    else if (a == "-O0" || a == "-O1" || a == "-O2" || a == "-O3")
      level = a[2] - '0';
    else if (a == "-O")
      level = 1;
    else if (a.starts_with("-std=") || a.starts_with("--std=")) {
      auto parsed = Dialect::parse(value());
      if (!parsed)
        return std::unexpected(std::move(parsed).error());
      dialect = std::move(*parsed);
      std_set = true;
    } else if (a.starts_with("--target=") || a.starts_with("-target=")) {
      auto parsed = Target::parse(value());
      if (!parsed)
        return std::unexpected(std::move(parsed).error());
      target = *parsed;
      target_set = true;
    } else if (a == "--verify")
      action = Action::Verify;
    else if (a == "--analyze")
      action = Action::Analyze;
    else if (a == "--precompile" || a == "--emit-bmi")
      action = Action::EmitBMI;
    else if (a == "--module-import-only")
      import_only = true;
    else if (a == "--module-semantic-only")
      semantic_only = true;
    else if (a.starts_with("--module-file=") ||
             a.starts_with("-fmodule-file=")) {
      if (value().empty())
        return failure("missing module interface file");
      module_files.push_back(value());
    } else if (a.starts_with("--module-path=") ||
               a.starts_with("-fprebuilt-module-path=")) {
      if (value().empty())
        return failure("missing module search path");
      module_paths.emplace_back(value());
    } else if (a.starts_with("--module-output=") ||
               a.starts_with("-fmodule-output=")) {
      if (value().empty())
        return failure("missing module output path");
      module_output = value();
    } else if (a.starts_with("--odr-output=")) {
      if (!value().ends_with(".cfodr"))
        return failure("expected a .cfodr output file");
      odr_output = value();
      export_definitions = true;
    } else if (a == "-ffunction-sections" || a == "-fno-function-sections") {
      function_sections = a == "-ffunction-sections";
    } else if (a == "-fdata-sections" || a == "-fno-data-sections") {
      data_sections = a == "-fdata-sections";
    } else if (a == "-Wl,--gc-sections" || a == "-Wl,--no-gc-sections") {
      gc_sections = a == "-Wl,--gc-sections";
    } else if (a == "--gc-ir") {
      gc_ir = true;
    } else if (a.starts_with("--keep-symbol=")) {
      if (value().empty())
        return failure("expected a symbol name", "E.driver.gc");
      keep_symbols.push_back(value());
    } else if (a == "--emit-ir" || a == "-emit-ir")
      action = Action::EmitIR;
    else if (a == "--emit-ast")
      action = Action::EmitAST;
    else if (a == "--tokens")
      action = Action::Tokens;
    else if (a == "-fsyntax-only" || a == "--check")
      action = Action::Check;
    else if (a == "--matrix")
      action = Action::Matrix;
    else if (a == "--eager-library")
      eager_library = true;
    else if (a == "-fms-extensions" || a == "-fno-ms-extensions")
      ms_extensions = a == "-fms-extensions";
    else if (a == "-fstacktrace")
      stacktrace = true;
    else if (a.starts_with("-fcontracts=")) {
      auto mode = value();
      if (mode == "ignore")
        contracts = ContractMode::Ignore;
      else if (mode == "observe")
        contracts = ContractMode::Observe;
      else if (mode == "enforce")
        contracts = ContractMode::Enforce;
      else if (mode == "quick-enforce")
        contracts = ContractMode::QuickEnforce;
      else
        return failure("unknown contract evaluation semantic '" + mode + "'");
    } else if (a == "--headers")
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
    else if (a == "-shared")
      shared = true;
    else if (a.starts_with("--implib=")) {
      implib = value();
      if (implib.empty())
        return failure("expected an import library path", "E.driver.shared");
    } else if (a.starts_with("--windows-manifest=")) {
      windows_manifest = value();
      if (windows_manifest.empty() || windows_manifest == "-")
        return failure("expected a Windows manifest path", "E.driver.pe");
    } else if (a.starts_with("--stack-reserve=")) {
      auto text = value();
      auto end = text.data() + text.size();
      auto r = std::from_chars(text.data(), end, stack_reserve);
      if (r.ec != std::errc{} || r.ptr != end || !stack_reserve ||
          stack_reserve > INT64_MAX)
        return failure("expected a positive stack reserve in bytes",
                       "E.driver.pe");
    } else if (a == "-nostdinc" || a == "-nostdinc++")
      nostdinc = true;
    else if (a.starts_with("--sysroot="))
      sysroot = value();
    else if (a.starts_with("--resource-dir="))
      resources = value();
    else if (a.starts_with("--ld="))
      linker = value();
    else if (a.starts_with("--format="))
      scan_format = value();
    else if (a.starts_with("--scan-object=")) {
      if (value().empty() || value() == "-" || !scan_object.empty())
        return failure("expected one scan object path",
                       "E.driver.dependencies");
      scan_object = value();
    } else if (a.starts_with("--entry="))
      entry = value();
    else if (a == "--batch")
      vm_batch = true;
    else if (a.starts_with("--input="))
      vm_input = value();
    else if (a.starts_with("--stdin="))
      vm_input_file = value();
    else if (a.starts_with("--argv0="))
      program_name = value();
    else if (a.starts_with("--steps=") || a.starts_with("--memory=") ||
             a.starts_with("--depth=")) {
      auto text = value();
      uint64_t n;
      auto end = text.data() + text.size();
      auto r = std::from_chars(text.data(), end, n);
      if (r.ec != std::errc{} || r.ptr != end || !n || n > INT64_MAX)
        return failure("expected a positive VM limit");
      if (a.starts_with("--steps="))
        vm_steps = n;
      else if (a.starts_with("--memory="))
        vm_memory = n;
      else {
        if (n > 1024)
          return failure("maximum VM call depth is 1024");
        vm_depth = int(n);
      }
    } else if (a.starts_with("--arg=")) {
      auto text = value();
      int64_t n;
      auto r = std::from_chars(text.data(), text.data() + text.size(), n);
      if (r.ec != std::errc{} || r.ptr != text.data() + text.size())
        return failure("expected integer --arg");
      arguments.push_back(n);
    } else if (a.starts_with("--include=") ||
               (a.starts_with("-include") && !a.starts_with("-include-")) ||
               (cl_mode && a.starts_with("-FI"))) {
      bool from_source = a.starts_with("-FI");
      auto path = a.starts_with("--") ? value() : a.substr(from_source ? 3 : 8);
      if (path.empty())
        return failure("missing forced include file name");
      forced_includes.push_back({std::move(path), from_source});
    } else if (a.starts_with("-I"))
      include.emplace_back(a.substr(2));
    else if (a.starts_with("-isystem") || a.starts_with("-idirafter")) {
      bool after = a.starts_with("-idirafter");
      auto path =
          a.substr(after ? sizeof("-idirafter") - 1 : sizeof("-isystem") - 1);
      if (path.empty())
        return failure("missing argument to '" + a + "'");
      (after ? after_include : system_include).emplace_back(path);
    } else if (a.starts_with("-D") || a.starts_with("-U"))
      defines.emplace_back(a[1], a.substr(2));
    else if (a.starts_with("-l") || a.starts_with("-L"))
      link.push_back(a);
    else if (pe_option(a, "/machine:")) {
      auto arch = a.substr(string_view("/machine:").size());
      if (arch != "x64" && arch != "X64")
        return failure("unsupported Windows link machine '" + arch + "'",
                       "E.driver.pe");
      pe_link = true;
    } else if (pe_option(a, "/incremental:")) {
      if (a.size() != string_view("/incremental:no").size() ||
          !pe_option(a, "/incremental:no"))
        return failure("only /incremental:no is supported", "E.driver.pe");
      pe_link = true;
    } else if (a != "-" && a.starts_with('-'))
      return failure("unknown option '" + a + "'");
    else
      inputs.push_back(std::move(a));
  }
  if (!scan_object.empty() && (action != Action::Scan || inputs.size() != 1))
    return failure("--scan-object requires a single source dependency scan",
                   "E.driver.dependencies");
  if (dep_only && action == Action::Scan)
    return failure("use -MD or -MMD to write dependencies alongside a scan",
                   "E.driver.dependencies");
  if (dep_only)
    action = Action::Preprocess;
  for (auto &paper : requested)
    if (auto result = dialect.enable(std::move(paper)); !result)
      return result;
  for (auto &id : resolutions)
    if (auto result = dialect.apply_resolution(std::move(id)); !result)
      return result;
  if (export_definitions && action != Action::Check && action != Action::Object)
    return failure("--odr-output requires -c or -fsyntax-only");
  if (semantic_only && import_only)
    return failure(
        "choose either --module-import-only or --module-semantic-only");
  if (semantic_only && action != Action::EmitBMI && module_output.empty())
    return failure(
        "--module-semantic-only requires --precompile or --module-output");
  if (import_only && action != Action::EmitBMI && module_output.empty())
    return failure(
        "--module-import-only requires --precompile or --module-output");
  if (gc_sections && (action != Action::Link || (target.os != Target::Windows &&
                                                 target.os != Target::Linux)))
    return failure("section retention requires a Windows or Linux link",
                   "E.driver.sections");
  if (pe_link && (action != Action::Link || !target.windows_x64()))
    return failure("PE linker options require a Windows x64 link",
                   "E.driver.pe");
  if (ms_extensions && !target.windows_x64())
    return failure("-fms-extensions requires Windows x64", "E.driver.windows");
  if (!gc_ir && !keep_symbols.empty())
    return failure("--keep-symbol requires --gc-ir", "E.driver.gc");
  if (gc_ir && (shared || (tool != "cfcpp" && tool != "cfcpp-fe") ||
                (action != Action::Link && action != Action::EmitIR &&
                 action != Action::Vm && action != Action::Analyze &&
                 action != Action::Object && action != Action::Assembly)))
    return failure(
        "--gc-ir requires a program input and IR, execution or native output",
        "E.driver.gc");
  if (shared && action != Action::Link)
    return failure("-shared requires linking", "E.driver.shared");
  if (!shared && !implib.empty())
    return failure("--implib requires -shared", "E.driver.shared");
  if ((stack_reserve || !windows_manifest.empty()) &&
      (action != Action::Link || shared || target.os != Target::Windows))
    return failure("manifest and stack reserve require a Windows executable",
                   "E.driver.pe");
  if (vm_input && vm_input_file)
    return failure("choose either --stdin or --input");
  if (vm_batch && action != Action::Help && action != Action::Version) {
    if (action != Action::Vm)
      return failure("--batch requires cfcpp-vm or --run");
    if (inputs.empty() || std::ranges::find(inputs, "-") != inputs.end())
      return failure(
          "--batch reads requests from stdin and requires a named input");
    if (vm_input || vm_input_file || !arguments.empty() ||
        !program_arguments.empty())
      return failure("supply input and arguments in each --batch request");
    if (pretty || (!output.empty() && output != "-"))
      return failure("--batch writes compact JSON lines to stdout");
  }
  if (vm_input_file == "-" &&
      (inputs.empty() || std::ranges::find(inputs, "-") != inputs.end()))
    return failure(
        "standard input cannot supply both VM input and source or IR");
  if (trace_semantics && action != Action::Matrix)
    return failure("--trace-semantics requires --matrix");
  if (trace_specializations && action != Action::Matrix)
    return failure("--trace-specializations requires --matrix");
  if (trace_lifetime && (tool != "cfcpp" || action != Action::Vm || !json ||
                         vm_batch || target.arch != Target::VM ||
                         std::ranges::any_of(inputs, [](const auto &p) {
                           return p.ends_with(".cfir") || p.ends_with(".cfvm");
                         })))
    return failure(
        "--trace-lifetime requires cfcpp --run --json on VM source input");
  if (target.arch == Target::Wasm64)
    freestanding = true;
  scanning = action == Action::Scan;
  eager_library |= action == Action::EmitAST || action == Action::Headers;
  cross_linux =
      target.os == Target::Linux && target != Target::host() && sysroot.empty();
  // Explicitly selecting a native data layout for --run does not link
  // the image against VCRuntime or supply its startup and RTTI hooks.
  windows_sdk = action != Action::Vm && uses_windows_sdk(target);
  // The engine still collects warnings for check and audit reports.
  if (!suppress_warnings)
    warning = [as_json = json](const Json &j) {
      if (as_json)
        std::cerr << j.dump() << '\n';
      else {
        const auto &at = j.at("location");
        Loc loc{at.at("file").str(), at.at("line").integer(),
                at.at("column").integer()};
        std::cerr << loc.str() << ": warning: " << j.at("message").str()
                  << '\n';
      }
    };
  epoch = std::time(nullptr);
  if (auto env = std::getenv("SOURCE_DATE_EPOCH")) {
    string_view text = env;
    auto r = std::from_chars(text.data(), text.data() + text.size(), *epoch);
    if (r.ec != std::errc{} || r.ptr != text.data() + text.size())
      epoch.reset(); // Diagnose only if a source is preprocessed.
  }
  if (resources.empty()) {
    std::error_code ec;
    fs::path exe;
#ifdef _WIN32
    vector<wchar_t> buffer(32768);
    auto length =
        GetModuleFileNameW(nullptr, buffer.data(), DWORD(buffer.size()));
    if (length && length < buffer.size()) {
      exe = buffer.data();
      windows_imports = exe.parent_path() / "cfcpp-imports";
    }
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    vector<char> buffer(size);
    if (_NSGetExecutablePath(buffer.data(), &size) == 0)
      exe = fs::canonical(buffer.data(), ec);
#else
    exe = fs::read_symlink("/proc/self/exe", ec);
#endif
    if (ec || exe.empty())
      exe = fs::absolute(argv[0]);
    auto prefix = exe.parent_path().parent_path();
    for (auto &base : {prefix / "lib/cfcpp", prefix.parent_path() / "lib",
                       fs::current_path() / "lib"})
      if (fs::is_directory(base / "c++/include")) {
        resources = base;
        break;
      }
  }
  if (auto result = finish_arguments(*this); !result)
    return result;
  return check_dependencies(*this);
}
Result<int> Options::send(string_view data) const {
  return write_file(output.empty() ? "-" : output, data).transform([] {
    return 0;
  });
}
Result<int> Options::send_json(const Json &v) const {
  return send(v.dump(pretty) + "\n");
}
namespace {
Result<int> preprocess_command(const Options &opt) {
  if (opt.inputs.size() != 1)
    return failure("expected one source file");
  CompileRequest request = opt;
  DependencyOutput deps(opt);
  deps.observe(request);
  auto unit = front::Preprocessor(request).primary(opt.inputs.front());
  if (auto status = deps.emit(); !status)
    return std::unexpected(std::move(status).error());
  if (opt.dep_only)
    return 0;
  if (opt.action == Action::Tokens) {
    Json::Array list;
    for (auto &t : unit.parser_tokens())
      list.push_back(t.json());
    return opt.send_json({{"format", "cfcpp.tokens/1"}, {"tokens", list}});
  } else
    return opt.send(unit.text());
}
} // namespace
Result<int> run(const Options &opt) {
  using enum Action;
  if (opt.action == Request || opt.action == Replay) {
    size_t maximum =
        opt.action == Replay ? wire::result_bytes + 1 : wire::request_bytes;
    auto &path = opt.inputs.front();
    std::ifstream file;
    if (path != "-") {
      file.open(path, std::ios::binary);
      if (!file)
        return failure("cannot open input '" + path + "'");
    }
    std::istream &in = path == "-" ? std::cin : file;
    string bytes;
    char chunk[16384];
    while (bytes.size() <= maximum && in.read(chunk, sizeof(chunk)))
      bytes.append(chunk, sizeof(chunk));
    if (in.bad())
      return failure("cannot read input");
    if (bytes.size() <= maximum)
      bytes.append(chunk, in.gcount());
    if (opt.action == Replay) {
      auto replayed = wire::replay(Engine{}, bytes);
      if (!replayed)
        return std::unexpected(std::move(replayed).error());
      return opt.send(*replayed + "\n");
    }
    return opt.send(wire::submit(Engine{}, bytes) + "\n");
  }
  if (opt.action == Help) {
    return opt.send(usage());
  }
  if (opt.action == Version) {
    if (opt.json)
      return opt.send_json({{"name", "cfcpp"},
                            {"version", "0.1"},
                            {"host", Target::host().name()},
                            {"ir", "cfcpp.ir/1"}});
    else
      return opt.send("cfcpp 0.1 (experimental) " + Target::host().name() +
                      "\n");
  }
  if (opt.action == Proposals) {
    return opt.send_json(Dialect::available());
  }
  if (opt.action == Targets) {
    Json::Array list;
    string text;
    for (auto &t : targets) {
      list.push_back({{"target", t.name()},
                      {"format", t.format()},
                      {"long_bytes", t.long_size()},
                      {"abi", t.arch == Target::Wasm64  ? "freestanding-lp64"
                              : t.os == Target::Virtual ? "checked-lp64"
                              : t.abi == Target::MSVC   ? "msvc-ucrt"
                              : t.os == Target::Windows ? "mingw-ucrt"
                              : t.os == Target::Darwin  ? "darwin"
                                                        : "sysv"}});
      text += t.name() + "\n";
    }
    if (opt.json)
      return opt.send_json(list);
    else
      return opt.send(text);
  }
  if (opt.tool == "cfcpp-opt" || opt.tool == "cfcpp-codegen" ||
      opt.tool == "cfcpp-vm") {
    if (opt.inputs.size() > 1)
      return failure("expected one IR module");
    string entry = opt.entry;
    auto image =
        opt.project.json(opt.inputs.empty() ? "-" : opt.inputs.front());
    if (!image)
      return std::unexpected(std::move(image).error());
    auto m = ir::load_image(*image, entry);
    if (opt.std_set && m.dialect != opt.dialect)
      return failure("language mode does not match the module", "E.ir.dialect");
    if (opt.target_set && m.target != opt.target)
      return failure("target does not match the module");
    if (opt.action == Verify) {
      return opt.send_json({{"valid", true}});
    }
    if (opt.action == Analyze) {
      return opt.send_json(ir::analyze(m));
    }
    ir::optimize(m, opt.level);
    if (opt.action == Optimize) {
      return opt.send_json(m.json());
    }
    if (opt.action == Vm)
      return execute_vm(opt, m, entry, true);
    if (opt.action == Link || opt.action == Codegen || opt.action == Assembly) {
      vector<ir::Module> units;
      units.push_back(std::move(m));
      return emit_native(opt, std::move(units));
    }
    return failure("invalid IR action");
  }
  if (opt.action == Matrix || opt.action == Headers)
    return audit(opt);
  if (opt.action == Preprocess || opt.action == Tokens)
    return preprocess_command(opt);
  if (opt.action == Scan) {
    CompileRequest request = opt;
    DependencyOutput deps(opt);
    deps.observe(request);
    auto report = front::scan(request, opt.scan_format, opt.scan_object);
    if (auto status = deps.emit(); !status)
      return std::unexpected(std::move(status).error());
    return opt.send_json(report);
  }
  return compile(opt);
}
} // namespace cf
int main(int argc, char **argv) {
#ifdef _WIN32
  // Object files, embedded resources and VM input pass through these streams.
  _setmode(_fileno(stdin), _O_BINARY);
  _setmode(_fileno(stdout), _O_BINARY);
  _setmode(_fileno(stderr), _O_BINARY);
#endif
  cf::DiskProject project;
  cf::Options opt(project);
  auto diagnose = [&](const cf::Error &e) {
    if (opt.json)
      std::cerr << e.json().dump() << '\n';
    else {
      std::cerr << (e.loc ? e.loc.str() : "cfcpp") << ": error [" << e.code
                << "]: " << e.what() << '\n';
      for (auto &[where, note] : e.notes)
        std::cerr << (where ? where.str() : "cfcpp") << ": note: " << note
                  << '\n';
    }
    return 1;
  };
  try {
    cf::LifetimeTrace lifetime;
    auto result = opt.parse(argc, argv).and_then([&] {
      if (opt.trace_lifetime)
        opt.lifetime = &lifetime;
      return cf::run(opt);
    });
    return result ? *result : diagnose(result.error());
  } catch (const cf::Error &e) {
    return diagnose(e);
  } catch (const std::exception &e) {
    return diagnose({{}, e.what(), "E.input"});
  }
}
