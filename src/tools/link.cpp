#include "tools/link.hpp"
#include "backend/backend.hpp"
#include "backend/wasm.hpp"
#include "ir/vm.hpp"
#include "tools/process.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <random>
#else
#include <unistd.h>
#endif

namespace cf {
namespace {
// Both the driver and a standalone MSVC object need the /MD startup
// libraries. The linker may receive only cfcpp objects or an archive.
constexpr const char *windows_libraries[] = {"/defaultlib:msvcrt",
                                             "/defaultlib:vcruntime",
                                             "/defaultlib:ucrt",
                                             "/defaultlib:kernel32",
                                             "/defaultlib:synchronization",
                                             "/defaultlib:oldnames"};

string windows_linker() {
#ifdef CFCPP_WINDOWS_LINKER
  std::error_code ec;
  if (fs::is_regular_file(CFCPP_WINDOWS_LINKER, ec))
    return CFCPP_WINDOWS_LINKER;
#endif
  return Target::host().os == Target::Windows ? "link.exe" : "lld-link";
}

// The installed driver may have been moved without its imports. Use
// a prebuilt archive only for the exact definitions used to create it.
// Explicit --resource-dir and --ld keep control of import generation.
std::optional<fs::path> windows_import(const Options &opt, Target target,
                                       const fs::path &def) {
  if (opt.windows_imports.empty() || !opt.linker.empty())
    return {};
  auto dir =
      opt.windows_imports / (target.arch == Target::X64 ? "x64" : "arm64");
  auto source = dir / def.filename();
  auto lib = source;
  lib.replace_extension(".lib");
  std::error_code ec;
  if (!fs::is_regular_file(lib, ec))
    return {};
  auto original = read_file(source);
  auto current = read_file(def);
  if (!original || !current || *original != *current)
    return {};
  return lib;
}

struct Temporary {
  fs::path path;
  Temporary() = default;
  Temporary(const Temporary &) = delete;
  Temporary &operator=(const Temporary &) = delete;

  [[nodiscard]] Result<void> create() {
    std::error_code ec;
    const auto root = fs::temp_directory_path(ec);
    if (ec)
      return failure("cannot locate temporary directory: " + ec.message());
#ifdef _WIN32
    std::random_device random;
    for (int i = 0; i < 32; ++i) {
      auto candidate = root / ("cfcpp-" + to_string(random()));
      if (fs::create_directory(candidate, ec)) {
        path = std::move(candidate);
        return {};
      }
      if (ec && ec != std::errc::file_exists)
        return failure("cannot create temporary directory: " + ec.message());
    }
    return failure("cannot create temporary directory");
#else
    auto pattern = (root / "cfcpp-XXXXXX").string();
    if (!mkdtemp(pattern.data()))
      return failure("cannot create temporary directory");
    path = pattern;
    return {};
#endif
  }
  ~Temporary() {
    std::error_code ec;
    if (!path.empty())
      fs::remove_all(path, ec);
  }
  [[nodiscard]] Result<void> add(vector<string> &arguments, const string &name,
                                 string_view contents) const {
    auto p = path / name;
    return write_file(p, contents).transform([&] {
      arguments.push_back(p.string());
    });
  }
};
// Keep SDK discovery on the linker side. The frontend searches cfcpp's
// own target headers unless the caller explicitly selects a sysroot.
fs::path macos_sdk() {
#ifdef __APPLE__
  if (auto root = std::getenv("SDKROOT")) {
    std::error_code ec;
    fs::path path = root;
    if (path.is_absolute() && path != path.root_path() &&
        fs::is_directory(path, ec))
      return path;
  }
  auto pipe = popen("/usr/bin/xcrun --sdk macosx --show-sdk-path", "r");
  if (!pipe)
    return {};
  char buf[1024];
  string path;
  while (std::fgets(buf, sizeof(buf), pipe))
    path += buf;
  if (pclose(pipe) || path.empty() || path.front() != '/')
    return {};
  if (path.back() == '\n')
    path.pop_back();
  return path;
#else
  return {};
#endif
}
// Mach-O's __mod_term_func is ignored by modern dyld. Register the
// translation unit's cleanup with libSystem before running initializers.
// This also works when the caller links the object without our driver.
void darwin_termination(ir::Module &module) {
  ir::Function init;
  init.name = ".Lcf.register_fini";
  init.local = true;
  init.startup = 1;
  ir::Builder b{init};
  for (auto &f : module.functions) {
    if (f.startup != -1)
      continue;
    f.startup = 0;
    int fn = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, f.name);
    b.emit(ir::Call, ir::I32, {fn}, 0, 0, "atexit");
  }
  if (!init.code.empty()) {
    b.emit(ir::Ret);
    module.functions.insert(module.functions.begin(), std::move(init));
  }
}
// Override the TLS lowering's executable default at final link. DLL
// selection is independent of how individual objects were compiled.
string windows_dll_support(Target t) {
  ir::Module support;
  support.target = t;
  auto &fn = support.functions.emplace_back();
  fn.name = "__cf_tls_is_dll";
  fn.result = ir::Bool;
  ir::Builder b{fn};
  b.emit(ir::Ret, ir::Void, {b.literal(1, ir::Bool)});
  return backend::generate(support).object();
}
// The hosted ELF driver links glibc's startup files directly, without
// GCC's crtbegin.o. libc_nonshared.a can reference the main executable's
// null DSO handle from atexit(). Supply pointer storage, not an absolute
// zero symbol. A caller-provided CRT definition takes precedence.
string linux_executable_support(Target t) {
  ir::Module support;
  support.target = t;
  support.data.push_back(
      {"__dso_handle", string(8, 0), 8, false, false, {}, true});
  return backend::generate(support).object();
}
string triple(Target t) {
  auto arch = t.name().substr(0, t.name().find('-'));
  return arch + "-linux-gnu";
}
} // namespace
string native_output(const Options &opt, Target t) {
  if (!opt.output.empty())
    return opt.output;
  if (opt.shared)
    return "a.dll";
  if (t.arch == Target::VM)
    return "a.cfvm";
  if (t.arch == Target::Wasm64)
    return "a.wasm";
  if (opt.action == Action::Link)
    return t.os == Target::Windows ? "a.exe" : "a.out";
  auto stem = opt.inputs.empty() || opt.inputs[0] == "-"
                  ? "a"
                  : fs::path(opt.inputs[0]).stem().string();
  return stem + (opt.action == Action::Assembly ? ".s"
                 : t.os == Target::Windows      ? ".obj"
                                                : ".o");
}
Result<string> import_library(const Options &opt, Target target) {
  fs::path output(native_output(opt, target));
  fs::path archive(opt.implib);
  if (archive.empty()) {
    auto stem = output.stem().string();
    if (target.abi != Target::MSVC && !stem.starts_with("lib"))
      stem = "lib" + stem;
    archive = output.parent_path() /
              (stem + (target.abi == Target::MSVC ? ".lib" : ".a"));
  }
  // LINK also writes an export file alongside the import library.
  vector<string> outputs{output.string(), archive.string(),
                         fs::path(archive).replace_extension(".exp").string()};
  for (size_t i = 0; i < outputs.size(); ++i) {
    auto aliases = [&](const string &other) {
      return same_path(opt.project, outputs[i], other);
    };
    if (outputs[i] == "-" || std::ranges::any_of(opt.inputs, aliases) ||
        std::ranges::any_of(opt.response_files, aliases) ||
        std::any_of(outputs.begin(), outputs.begin() + i, aliases) ||
        aliases(opt.module_output) || aliases(opt.odr_output))
      return failure("use distinct DLL, import library, export and input paths",
                     "E.driver.shared");
  }
  return archive.string();
}

Result<int> emit_native(const Options &opt, vector<ir::Module> modules,
                        const vector<string> &objects) {
  Target t = modules.empty() ? opt.target : modules.front().target;
  auto path = native_output(opt, t);
  if ((opt.function_sections || opt.data_sections) &&
      (t.os != Target::Windows || opt.action == Action::Assembly))
    return failure("per-definition sections require COFF object output",
                   "E.driver.sections");
  auto generate = [&](const ir::Module &module, bool listing = false) {
    auto image = backend::generate(module, listing);
    image.function_sections = opt.function_sections;
    image.data_sections = opt.data_sections;
    return image;
  };
  if (t.os != Target::Windows &&
      (opt.stack_reserve || !opt.windows_manifest.empty()))
    return failure("manifest and stack reserve require a Windows executable",
                   "E.driver.pe");
  if (opt.shared && !t.windows_x64())
    return failure("-shared requires a Windows x64 target", "E.driver.shared");
  if (t.arch == Target::Wasm64) {
    if (modules.size() != 1 || !objects.empty() || !opt.link.empty() ||
        !opt.linker.empty() || opt.action == Action::Assembly ||
        opt.action == Action::Object)
      return failure(
          "wasm64 emits a complete module, without -c, -S or external linking",
          "E.wasm.output");
    return write_file(path,
                      backend::wasm(std::move(modules.front()), opt.entry))
        .transform([] { return 0; });
  }
  if (t.arch == Target::VM) {
    if (!objects.empty() || modules.size() != 1)
      return failure("expected one VM translation unit");
    return write_file(path, ir::vm_image(modules.front(),
                                         opt.entry.empty() ? "main" : opt.entry)
                                    .dump(opt.pretty) +
                                "\n")
        .transform([] { return 0; });
  }
  bool hosted = !opt.freestanding && !opt.nostdlib;
  for (auto &module : modules) {
    // Cross-target Mach-O emulation enters main directly, bypassing dyld.
    bool direct = t.os == Target::Darwin
                      ? !hosted || (opt.sysroot.empty() && t != Target::host())
                      : t.os == Target::Windows && opt.nostdlib;
    if (opt.action == Action::Link && opt.entry.empty() && direct &&
        !opt.shared)
      ir::wrap_main(module);
    if (t.os == Target::Darwin && hosted)
      darwin_termination(module);
  }
  if (opt.action != Action::Link) {
    if (!objects.empty() || modules.size() != 1)
      return failure("expected one translation unit");
    bool listing = opt.action == Action::Assembly;
    auto im = generate(modules[0], listing);
    // Only the hosted source driver selects a CRT. Leave bare CFIR
    // code generation and the GNU Windows ABI independent of this choice.
    if (hosted && t.windows_x64() && t.abi == Target::MSVC &&
        opt.tool != "cfcpp-codegen" && !opt.omit_default_libraries)
      for (auto library : windows_libraries) {
        im.directives += ' ';
        im.directives += library;
      }
    return write_file(path, listing ? im.assembly() : im.object())
        .transform([] { return 0; });
  }
  Temporary tmp;
  if (auto status = tmp.create(); !status)
    return std::unexpected(std::move(status).error());
  vector<string> inputs;
  for (size_t i = 0; i < modules.size(); ++i) {
    if (modules[i].target != t)
      return failure("cannot link modules for different targets");
    if (auto status =
            tmp.add(inputs, to_string(i) + ".o", generate(modules[i]).object());
        !status)
      return std::unexpected(std::move(status).error());
  }
  for (auto &file : objects) {
    // A bare Windows library name participates in LINK's /LIBPATH and
    // LIB search. Keep explicit paths and response-file spellings literal.
    bool search = t.os == Target::Windows && file.ends_with(".lib") &&
                  !file.starts_with('@') && !file.starts_with('-') &&
                  file.find_first_of("/\\:") == string::npos;
    inputs.push_back(search ? file : fs::absolute(file).string());
  }
  vector<string> args, tail;
  auto linker = [&](string fallback) {
    return opt.linker.empty() ? fallback : opt.linker;
  };
  auto entry = [&](string fallback) {
    return opt.entry.empty() ? fallback : opt.entry;
  };
  bool tls =
      !objects.empty() || std::ranges::any_of(modules, [](const auto &m) {
        return std::ranges::any_of(m.data, &ir::Data::thread_storage);
      });
  if (t.os == Target::Linux) {
    bool cross = t != Target::host();
    args = {linker(cross ? "ld.lld" : "ld"),
            "-o",
            path,
            "-e",
            entry("_start"),
            "-z",
            "noexecstack"};
    if (opt.gc_sections)
      args.push_back(*opt.gc_sections ? "--gc-sections" : "--no-gc-sections");
    if (!opt.sysroot.empty())
      args.push_back("--sysroot=" + opt.sysroot.string());
    if (hosted && (!cross || !opt.sysroot.empty())) {
      auto root =
          opt.sysroot.empty() ? fs::path("/") : fs::absolute(opt.sysroot);
      vector<fs::path> dirs = {root / "usr/lib" / triple(t),
                               root / "lib" / triple(t),
                               root / "usr" / triple(t) / "lib",
                               root / "usr/lib64",
                               root / "lib64",
                               root / "usr/lib",
                               root / "lib",
                               root / triple(t) / "lib"};
      auto lookup = [&](string_view name) -> std::optional<string> {
        for (auto &dir : dirs)
          if (fs::is_regular_file(dir / name))
            return (dir / name).string();
        return std::nullopt;
      };
      std::map<string, string> crt;
      for (string name : {"crt1.o", "crti.o", "crtn.o"}) {
        auto file = lookup(name);
        if (!file)
          return failure("missing " + name + " for " + t.name() +
                         " (select a libc sysroot or use -ffreestanding)");
        crt.emplace(name, std::move(*file));
      }
      string loader = t.arch == Target::X64 ? "/lib64/ld-linux-x86-64.so.2"
                      : t.arch == Target::ARM64
                          ? "/lib/ld-linux-aarch64.so.1"
                          : "/lib/ld-linux-riscv64-lp64d.so.1";
      args.insert(args.end(), {"-dynamic-linker", loader, crt.at("crt1.o"),
                               crt.at("crti.o")});
      if (auto status =
              tmp.add(inputs, "exe-support.o", linux_executable_support(t));
          !status)
        return std::unexpected(std::move(status).error());
      for (auto &dir : dirs)
        if (fs::is_directory(dir))
          args.push_back("-L" + dir.string());
      tail = {"-lc", crt.at("crtn.o")};
      // A relocated Debian cross prefix can be used as its own sysroot.
      // Its glibc script still names /usr/<triple>/lib. Reproduce that
      // group inside this root without rewriting the user's files.
      if (!opt.sysroot.empty()) {
        auto lib = root / "lib";
        auto script = lib / "libc.so";
        auto dynamic = lib / fs::path(loader).filename();
        if (fs::is_regular_file(script) && fs::file_size(script) < 8192 &&
            fs::is_regular_file(lib / "libc.so.6") &&
            fs::is_regular_file(dynamic) &&
            fs::is_regular_file(lib / "libc_nonshared.a")) {
          auto contents = read_file(script);
          if (!contents)
            return std::unexpected(std::move(contents).error());
          if (contents->contains("/usr/" + triple(t) + "/lib/libc.so.6"))
            tail = {"--start-group",
                    (lib / "libc.so.6").string(),
                    (lib / "libc_nonshared.a").string(),
                    "--push-state",
                    "--as-needed",
                    dynamic.string(),
                    "--pop-state",
                    "--end-group",
                    crt.at("crtn.o")};
        }
      }
    } else if (!opt.nostdlib && opt.entry.empty()) {
      if (auto status =
              tmp.add(args, "crt0.o", backend::startup(t, tls).object());
          !status)
        return std::unexpected(std::move(status).error());
    }
  } else if (t.os == Target::Darwin) {
    bool native = t == Target::host();
    auto version = to_string(backend::macos_major) + ".0";
    args = {linker(native ? "ld" : "ld64.lld"),
            "-arch",
            "arm64",
            "-platform_version",
            "macos",
            version,
            version,
            "-e",
            entry("_main"),
            "-o",
            path};
    if (fs::path(args.front()).filename() == "lld")
      args.insert(args.begin() + 1, {"-flavor", "darwin"});
    auto sdk = opt.sysroot;
    if (native && hosted && sdk.empty())
      sdk = macos_sdk();
    if (!sdk.empty()) {
      args.insert(args.end(), {"-syslibroot", sdk.string()});
      if (hosted)
        tail.push_back("-lSystem");
    } else if (hosted) {
      // An interface-only text stub. The executable imports the
      // system's actual libSystem at load time.
      tail.push_back((opt.resources / "runtime/darwin/libSystem.tbd").string());
    }
    if (!hosted && !opt.nostdlib && (native || tls)) {
      // Apple ld requires a libSystem dependency even for a freestanding
      // dynamic executable. Only expose the TLV bootstrap to guest code.
      if (!native)
        args.push_back("-dead_strip_dylibs");
      tail.push_back((opt.resources / "runtime/darwin/tlv.tbd").string());
    }
  } else {
    // Folding byte-identical COMDATs also merges the observable addresses
    // of distinct template specializations. Keep their C++ identities.
    auto pe_linker = linker(windows_linker());
    bool sdk = opt.uses_windows_sdk(t);
    args = {pe_linker,
            "/nologo",
            "/incremental:no",
            "/opt:noicf",
            opt.shared ? "/dll" : "/subsystem:console",
            fs::path(pe_linker).stem() == "link" ? "/Brepro" : "/timestamp:0",
            t.arch == Target::X64 ? "/machine:x64" : "/machine:arm64",
            "/out:" + path};
    if (opt.gc_sections)
      args.push_back(*opt.gc_sections ? "/opt:ref" : "/opt:noref");
    if (opt.stack_reserve)
      args.push_back("/stack:" + to_string(opt.stack_reserve));
    if (!opt.windows_manifest.empty()) {
      args.push_back("/manifest:embed");
      args.push_back("/manifestinput:" +
                     fs::absolute(opt.windows_manifest).string());
    }
    if (opt.shared) {
      auto archive = import_library(opt, t);
      if (!archive)
        return std::unexpected(std::move(archive).error());
      args.push_back("/implib:" + *archive);
      if (hosted && !sdk && opt.sysroot.empty())
        return failure("a hosted DLL requires a Windows SDK or target sysroot",
                       "E.driver.shared");
      if (hosted)
        if (auto status =
                tmp.add(inputs, "dll-support.obj", windows_dll_support(t));
            !status)
          return std::unexpected(std::move(status).error());
    }
    if (!sdk)
      args.push_back("/nodefaultlib");
    if (sdk) {
      // Let the SDK select the console or DLL entry and consume .drectve
      // from cl objects. Search an explicit target sysroot first.
      if (!opt.sysroot.empty()) {
        auto lib = opt.sysroot / "lib";
        for (auto subdir : {"", "x64", "ucrt/x64", "um/x64"})
          args.push_back("/libpath:" + (lib / subdir).string());
      } else {
#ifdef CFCPP_MSVCRT_DIR
        args.push_back("/libpath:" CFCPP_MSVCRT_DIR);
#endif
#ifdef CFCPP_UCRT_DIR
        args.push_back("/libpath:" CFCPP_UCRT_DIR);
#endif
#ifdef CFCPP_KERNEL32_DIR
        args.push_back("/libpath:" CFCPP_KERNEL32_DIR);
#endif
      }
      if (!opt.entry.empty())
        args.push_back("/entry:" + opt.entry);
      for (auto library : windows_libraries)
        tail.emplace_back(library);
    } else if (hosted && !opt.sysroot.empty()) {
      auto lib = opt.sysroot / "lib";
      args.push_back("/libpath:" + lib.string());
      args.push_back("/entry:" + entry(opt.shared ? "DllMainCRTStartup"
                                                  : "mainCRTStartup"));
      args.push_back((lib / (opt.shared ? "dllcrt2.o" : "crt2.o")).string());
      tail = {"libmingw32.a", "libmingwex.a", "libucrt.a", "libkernel32.a"};
    } else if (opt.shared) {
      if (opt.entry.empty())
        for (auto &m : modules)
          if (std::ranges::any_of(m.functions, &ir::Function::startup))
            return failure("a freestanding DLL with initializers needs --entry",
                           "E.driver.shared");
      args.push_back(opt.entry.empty() ? "/noentry" : "/entry:" + opt.entry);
    } else if (!opt.nostdlib) {
      args.push_back("/entry:" + entry("__cf_start"));
      if (opt.entry.empty()) {
        bool arguments = !objects.empty();
        for (auto &module : modules)
          for (auto &f : module.functions)
            if (f.name == "main")
              arguments = !f.params.empty();
        if (auto status = tmp.add(
                inputs, "entry.obj",
                backend::windows_startup(t, hosted, arguments).object());
            !status)
          return std::unexpected(std::move(status).error());
      }
    } else
      args.push_back("/entry:" + entry("main"));
    if (hosted && !sdk) {
      for (string library : {"ucrtbase", "kernel32", "synchronization"}) {
        if (!opt.sysroot.empty() && library != "synchronization")
          continue;
        auto def = opt.resources / "runtime/windows" / (library + ".def");
        if (auto lib = windows_import(opt, t, def)) {
          tail.push_back(lib->string());
          continue;
        }
        string archive = (tmp.path / (library + ".lib")).string();
        auto rc =
            spawn({pe_linker, "/lib", "/nologo", "/def:" + def.string(),
                   t.arch == Target::X64 ? "/machine:x64" : "/machine:arm64",
                   "/out:" + archive},
                  opt.verbose);
        if (!rc || *rc != 0)
          return rc;
        tail.push_back(archive);
      }
    }
  }
  args.insert(args.end(), inputs.begin(), inputs.end());
  for (auto &flag : opt.link) {
    if (t.os != Target::Windows) {
      args.push_back(flag);
      continue;
    }
    if (flag.starts_with("-L")) {
      args.push_back("/libpath:" + flag.substr(2));
      continue;
    }
    // CMake can spell an SDK import as -lfoo.lib even for a GNU-style
    // driver. Preserve explicit COFF archive names and -l:filename on
    // either Windows ABI. Only a stem needs the ABI's prefix and suffix.
    auto library = flag.substr(2);
    bool exact = library.starts_with(':');
    if (exact)
      library.erase(0, 1);
    if (library.empty() || library.find_first_of("/\\:") != string::npos ||
        library.starts_with('-') || library.starts_with('@'))
      return failure("expected a library name after '-l'");
    auto suffix = fs::path(library).extension().string();
    for (auto &ch : suffix)
      if (ch >= 'A' && ch <= 'Z')
        ch += 'a' - 'A';
    if (exact || suffix == ".lib" || suffix == ".a")
      args.push_back(library);
    else
      args.push_back(t.abi == Target::MSVC ? library + ".lib"
                                           : "lib" + library + ".a");
  }
  args.insert(args.end(), tail.begin(), tail.end());
  // Apple's /usr/bin/ld shim consults SDKROOT before it can read
  // -syslibroot. Pass the selected SDK once, even with a stale environment.
  return spawn(args, opt.verbose, t.os == Target::Darwin ? "SDKROOT" : "");
}
} // namespace cf
