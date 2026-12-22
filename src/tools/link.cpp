#include "tools/link.hpp"
#include "backend/backend.hpp"
#include "ir/vm.hpp"
#include <cstdlib>

namespace cf {
namespace {
struct Temporary {
    fs::path path;
    Temporary() {
        auto pattern = (fs::temp_directory_path() / "cfcpp-XXXXXX").string();
        if (!mkdtemp(pattern.data())) fail("cannot create temporary directory");
        path = pattern;
    }
    ~Temporary() {
        std::error_code ec;
        fs::remove_all(path, ec);
    }
    string put(const string& name, string_view contents) const {
        auto p = path / name;
        writeFile(p, contents);
        return p.string();
    }
};
string defaultOutput(const Options& opt, Target t) {
    if (!opt.output.empty()) return opt.output;
    if (opt.action == Action::Link) return t.os == Target::Windows ? "a.exe" : "a.out";
    auto stem =
        opt.inputs.empty() || opt.inputs[0] == "-" ? "a" : fs::path(opt.inputs[0]).stem().string();
    return stem + (opt.action == Action::Assembly ? ".s" : t.os == Target::Windows ? ".obj" : ".o");
}
string triple(Target t) {
    auto arch = t.name().substr(0, t.name().find('-'));
    return arch + "-linux-gnu";
}
} // namespace
int emitNative(const Options& opt, const vector<ir::Module>& modules,
               const vector<string>& objects) {
    Target t = modules.empty() ? opt.target : modules.front().target;
    auto path = defaultOutput(opt, t);
    if (t.arch == Target::VM) {
        if (!objects.empty() || modules.size() != 1) fail("expected one VM translation unit");
        if (opt.output.empty()) path = "a.cfvm";
        writeFile(
            path,
            ir::vmImage(modules.front(), opt.entry.empty() ? "main" : opt.entry).dump(opt.pretty) +
                "\n");
        return 0;
    }
    if (opt.action != Action::Link) {
        if (!objects.empty() || modules.size() != 1) fail("expected one translation unit");
        bool listing = opt.action == Action::Assembly;
        auto im = backend::generate(modules[0], listing);
        writeFile(path, listing ? im.assembly() : im.object());
        return 0;
    }
    Temporary tmp;
    vector<string> inputs;
    for (size_t i = 0; i < modules.size(); ++i) {
        if (modules[i].target != t) fail("cannot link modules for different targets");
        inputs.push_back(tmp.put(to_string(i) + ".o", backend::generate(modules[i]).object()));
    }
    for (auto& file : objects)
        inputs.push_back(fs::absolute(file).string());
    vector<string> args, tail;
    auto linker = [&](string fallback) { return opt.linker.empty() ? fallback : opt.linker; };
    auto entry = [&](string fallback) { return opt.entry.empty() ? fallback : opt.entry; };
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
        if (!opt.sysroot.empty()) args.push_back("--sysroot=" + opt.sysroot.string());
        if (hosted && (!cross || !opt.sysroot.empty())) {
            auto root = opt.sysroot.empty() ? fs::path("/") : fs::absolute(opt.sysroot);
            vector<fs::path> dirs = {root / "usr/lib" / triple(t),
                                     root / "lib" / triple(t),
                                     root / "usr" / triple(t) / "lib",
                                     root / "usr/lib64",
                                     root / "lib64",
                                     root / "usr/lib",
                                     root / "lib",
                                     root / triple(t) / "lib"};
            auto crt = [&](string name) {
                for (auto& dir : dirs)
                    if (fs::is_regular_file(dir / name)) return (dir / name).string();
                fail("missing " + name + " for " + t.name() +
                     " (select a libc sysroot or use -ffreestanding)");
            };
            string loader = t.arch == Target::X64     ? "/lib64/ld-linux-x86-64.so.2"
                            : t.arch == Target::ARM64 ? "/lib/ld-linux-aarch64.so.1"
                                                      : "/lib/ld-linux-riscv64-lp64d.so.1";
            args.insert(args.end(), {"-dynamic-linker", loader, crt("crt1.o"), crt("crti.o")});
            for (auto& dir : dirs)
                if (fs::is_directory(dir)) args.push_back("-L" + dir.string());
            tail = {"-lc", crt("crtn.o")};
            // A relocated Debian cross prefix can be used as its own sysroot.
            // Its glibc script still names /usr/<triple>/lib. Reproduce that
            // group inside this root without rewriting the user's files.
            if (!opt.sysroot.empty()) {
                auto lib = root / "lib";
                auto script = lib / "libc.so";
                auto dynamic = lib / fs::path(loader).filename();
                if (fs::is_regular_file(script) && fs::file_size(script) < 8192 &&
                    fs::is_regular_file(lib / "libc.so.6") && fs::is_regular_file(dynamic) &&
                    fs::is_regular_file(lib / "libc_nonshared.a") &&
                    readFile(script).contains("/usr/" + triple(t) + "/lib/libc.so.6")) {
                    tail = {"--start-group",
                            (lib / "libc.so.6").string(),
                            (lib / "libc_nonshared.a").string(),
                            "--push-state",
                            "--as-needed",
                            dynamic.string(),
                            "--pop-state",
                            "--end-group",
                            crt("crtn.o")};
                }
            }
        } else if (!opt.nostdlib && opt.entry.empty()) {
            args.push_back(tmp.put("crt0.o", backend::startup(t).object()));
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
            if (hosted) tail.push_back("-lSystem");
        }
    } else {
        args = {linker("lld-link"),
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
        } else
            args.push_back("/entry:" + entry("main"));
    }
    args.insert(args.end(), inputs.begin(), inputs.end());
    for (auto& flag : opt.link) {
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
