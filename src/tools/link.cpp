#include "tools/link.hpp"
#include "backend/backend.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <cstdlib>

namespace cf {
namespace {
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
    auto pattern = (root / "cfcpp-XXXXXX").string();
    if (!mkdtemp(pattern.data()))
      return failure("cannot create temporary directory");
    path = pattern;
    return {};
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
string default_output(const Options &opt, Target t) {
  if (!opt.output.empty())
    return opt.output;
  if (opt.action == Action::Link)
    return t.os == Target::Windows ? "a.exe" : "a.out";
  auto stem = opt.inputs.empty() || opt.inputs[0] == "-"
                  ? "a"
                  : fs::path(opt.inputs[0]).stem().string();
  return stem + (opt.action == Action::Assembly ? ".s"
                 : t.os == Target::Windows      ? ".obj"
                                                : ".o");
}
// The UCRT DLL performs its own process initialization. A no-SDK PE
// entry point prepares argv if needed and exits through the CRT so that
// buffered I/O and registered exit callbacks are processed.
string ucrt_entry(Target t, bool arguments) {
  using namespace ir;
  Module module;
  module.target = t;
  auto &f = module.functions.emplace_back();
  f.name = "__cf_start";
  f.result = Void;
  Builder b{f};
  vector<int> args;
  if (arguments) {
    b.emit(Call, I32, {b.literal(1)}, 0, 0, "_configure_narrow_argv");
    b.emit(Call, I32, {}, 0, 0, "_initialize_narrow_environment");
    int argc = b.emit(Call, Ptr, {}, 0, 0, "__p___argc");
    int argv = b.emit(Call, Ptr, {}, 0, 0, "__p___argv");
    args = {b.emit(Load, I32, {argc}), b.emit(Load, Ptr, {argv})};
  }
  int status = b.emit(Call, I32, std::move(args), 0, 0, "main");
  b.emit(Call, Void, {status}, 0, 0, "exit");
  b.emit(Trap);
  module.verify();
  return backend::generate(module).object();
}
string triple(Target t) {
  auto arch = t.name().substr(0, t.name().find('-'));
  return arch + "-linux-gnu";
}
} // namespace
Result<int> emit_native(const Options &opt, const vector<ir::Module> &modules,
                        const vector<string> &objects) {
  Target t = modules.empty() ? opt.target : modules.front().target;
  auto path = default_output(opt, t);
  if (t.arch == Target::VM) {
    if (!objects.empty() || modules.size() != 1)
      return failure("expected one VM translation unit");
    if (opt.output.empty())
      path = "a.cfvm";
    return write_file(path, ir::vm_image(modules.front(),
                                         opt.entry.empty() ? "main" : opt.entry)
                                    .dump(opt.pretty) +
                                "\n")
        .transform([] { return 0; });
  }
  if (opt.action != Action::Link) {
    if (!objects.empty() || modules.size() != 1)
      return failure("expected one translation unit");
    bool listing = opt.action == Action::Assembly;
    auto im = backend::generate(modules[0], listing);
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
    if (auto status = tmp.add(inputs, to_string(i) + ".o",
                              backend::generate(modules[i]).object());
        !status)
      return std::unexpected(std::move(status).error());
  }
  for (auto &file : objects)
    inputs.push_back(fs::absolute(file).string());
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
  bool hosted = !opt.freestanding && !opt.nostdlib;
  if (t.os == Target::Linux) {
    bool cross = t != Target::host();
    args = {linker(cross ? "ld.lld" : "ld"),
            "-o",
            path,
            "-e",
            entry("_start"),
            "-z",
            "noexecstack"};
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
    args = {linker("ld64.lld"),
            "-arch",
            "arm64",
            "-platform_version",
            "macos",
            "11.0",
            "11.0",
            "-e",
            entry("_main"),
            "-o",
            path};
    if (!opt.sysroot.empty()) {
      args.insert(args.end(), {"-syslibroot", opt.sysroot.string()});
      if (hosted)
        tail.push_back("-lSystem");
    } else if (hosted) {
      // An interface-only text stub. The executable imports the
      // system's actual libSystem at load time.
      tail.push_back((opt.resources / "runtime/darwin/libSystem.tbd").string());
    }
    if (!hosted && !opt.nostdlib && tls) {
      // Even freestanding Mach-O programs use dyld to resolve TLVs.
      // Expose only the bootstrap symbol required by the descriptor.
      args.push_back("-dead_strip_dylibs");
      tail.push_back((opt.resources / "runtime/darwin/tlv.tbd").string());
    }
  } else {
    // Folding byte-identical COMDATs also merges the observable addresses
    // of distinct template specializations. Keep their C++ identities.
    args = {linker("lld-link"),
            "/opt:noicf",
            "/nodefaultlib",
            "/subsystem:console",
            "/timestamp:0",
            t.arch == Target::X64 ? "/machine:x64" : "/machine:arm64",
            "/out:" + path};
    if (hosted && !opt.sysroot.empty()) {
      auto lib = opt.sysroot / "lib";
      args.push_back("/libpath:" + lib.string());
      args.push_back("/entry:" + entry("mainCRTStartup"));
      args.push_back((lib / "crt2.o").string());
      tail = {"libmingw32.a", "libmingwex.a", "libucrt.a", "libkernel32.a"};
    } else if (hosted) {
      args.push_back("/entry:" + entry("__cf_start"));
      if (opt.entry.empty()) {
        bool arguments = !objects.empty();
        for (auto &module : modules)
          for (auto &f : module.functions)
            if (f.name == "main")
              arguments = !f.params.empty();
        if (auto status =
                tmp.add(inputs, "entry.obj", ucrt_entry(t, arguments));
            !status)
          return std::unexpected(std::move(status).error());
      }
    } else
      args.push_back("/entry:" + entry("main"));
    if (hosted) {
      for (string library : {"ucrtbase", "kernel32", "synchronization"}) {
        if (!opt.sysroot.empty() && library != "synchronization")
          continue;
        auto def = opt.resources / "runtime/windows" / (library + ".def");
        string archive = (tmp.path / (library + ".lib")).string();
        auto rc =
            spawn({linker("lld-link"), "/lib", "/def:" + def.string(),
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
    if (t.os == Target::Windows)
      args.push_back(flag.starts_with("-L") ? "/libpath:" + flag.substr(2)
                                            : "lib" + flag.substr(2) + ".a");
    else
      args.push_back(flag);
  }
  args.insert(args.end(), tail.begin(), tail.end());
  return spawn(args, opt.verbose);
}
} // namespace cf
