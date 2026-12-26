#!/usr/bin/env python3
"""Run the Windows host tools and their PE output in a clean directory."""
import argparse
from contextlib import chdir
import json
import os
from pathlib import Path
import subprocess
import tempfile


def run(*command, data=b"", expected=0, env=None):
    p = subprocess.run(command, input=data, capture_output=True, timeout=60, env=env)
    if p.returncode != expected:
        raise RuntimeError(f"{p.args} returned {p.returncode}, expected {expected}\n"
                           f"{p.stdout[:1500]!r}\n{p.stderr[:1500]!r}")
    return p.stdout


def check_startup(driver, exe, *flags):
    # Neither the driver nor the linker sees the original IR here.
    units = [b"""
extern "C" int puts(const char *);
int calls;
int seed() { ++calls; return 41; }
int value = seed();
struct First {
  const char *name;
  ~First() { puts(name); }
};
First global{"global"};
int get() {
  static First local{"local"};
  thread_local First per_thread{"thread 1"};
  return calls + value;
}
""", b"""
#include <cstdlib>
#include <cstdio>
int get();
void before() { std::puts("before"); }
void after() { std::puts("after"); }
struct Second { ~Second() { std::puts("thread 2"); } };
int main(int argc, char **argv) {
  if (argc != 2 || argv[2] || std::atexit(before)) return 1;
  int result = get();
  thread_local Second other;
  if (std::atexit(after)) return 2;
  std::puts(argv[1]);
  return result;
}
"""]
    objects = ["first unit.obj", "second unit.obj"]
    for opt in ("-O0", "-O2"):
        for name, source in zip(objects, units):
            run(driver, *flags, opt, "-c", "-", "-o", name, data=source)
        for order in (objects, objects[::-1]):
            run(driver, *flags, *order, "-o", exe)
            assert run(exe, "two units", expected=42).splitlines() == [
                b"two units", b"thread 2", b"thread 1", b"after", b"local", b"before", b"global"]


def check_dll_lifetime(driver, exe, target):
    # Load the same image twice to catch missing termination and stale
    # initialization state. Keep DllMain free of calls under the loader lock.
    library = b"""
int *log;
int state;
struct Global {
  Global() { state = 4; }
  ~Global() { if (log) *log += 2; }
} global;
extern "C" int __stdcall DllMain(void *, unsigned long why, void *) {
  if (why == 1) state *= 10;
  if (why == 0 && log) *log = state;
  return 1;
}
extern "C" __declspec(dllexport) int observe(int *p) {
  log = p;
  return state;
}
"""
    client = br"""
using Observer = int (*)(int *);
extern "C" {
__declspec(dllimport) void *__stdcall LoadLibraryW(const wchar_t *);
__declspec(dllimport) Observer __stdcall GetProcAddress(void *, const char *);
__declspec(dllimport) int __stdcall FreeLibrary(void *);
}
int main() {
  for (int i = 0; i < 2; ++i) {
    int value = 0;
    void *lib = LoadLibraryW(L".\\life cycle.dll");
    if (!lib) return 1;
    auto observe = GetProcAddress(lib, "observe");
    if (!observe || observe(&value) != 40 || value) return 2;
    if (!FreeLibrary(lib) || value != 42) return 3;
  }
  return 42;
}
"""
    for opt in ("-O0", "-O2"):
        run(driver, target, opt, "-shared", "-o", "life cycle.dll", "-", data=library)
        run(driver, target, opt, "-o", exe, "-", data=client)
        run(exe, expected=42)


def check(binary):
    driver = binary / "cfcpp.exe"
    host = json.loads(run(driver, "--version", "--json"))["host"]
    assert host in ("x86_64-windows", "aarch64-windows"), host
    with tempfile.TemporaryDirectory(prefix="cfcpp win ") as tmp, chdir(tmp):
        source = Path("源 file.cpp")
        source.write_bytes(b'#include <cstddef>\r\n'
                           b'static_assert(sizeof(std::size_t) == 8);\r\n'
                           b'int main(){return 6*7;}\r\n')
        # Locate resources relative to the tool, away from the source tree.
        env = dict(os.environ, SOURCE_DATE_EPOCH="0")
        macros = run(driver, "-E", "-", data=b"__DATE__ __TIME__\n", env=env)
        assert b'"Jan  1 1970" "00:00:00"' in macros
        scan = json.loads(run(binary / "cfcpp-scan-deps", "--format=full", source))
        assert scan["rules"][0]["primary-output"] == "源 file.obj"
        for year in (20, 23, 26):
            mode = f"-std=c++{year}"
            run(binary / "cfcpp-check", mode, source, env=env)
            ir = run(binary / "cfcpp-fe", mode, "--target=vm", source, env=env)
            optimized = run(binary / "cfcpp-opt", "-O2", "-", data=ir)
            report = json.loads(run(binary / "cfcpp-vm", "--json", "-", data=optimized))
            assert report["result"] == 42 and report["standard"] == f"c++{year}"
        data = bytes(range(256))
        Path("bytes").write_bytes(data)
        embed = (b'unsigned char bytes[] = {\n#embed "bytes"\n};\n'
                 b'int main(){return bytes[26] + bytes[16];}\n')
        obj = run(driver, "-std=c++26", "-c", "-o", "-", "-", data=embed)
        assert data in obj
        Path("binary input.obj").write_bytes(obj)
        exe = Path("原生 output.exe").resolve()
        run(driver, "-ffreestanding", "binary input.obj", "-o", exe)
        assert exe.read_bytes()[:2] == b"MZ"
        run(exe, expected=42)
        hosted = b"""
extern "C" int puts(const char*);
int read() { return 42; }
int value = read();
struct Final { ~Final() { puts("done"); } } final;
int main(int argc, char **argv) {
  if (argc != 2 || argv[2]) return 1;
  puts(argv[1]);
  return value;
}
"""
        run(driver, "-O2", "-o", exe, "-", data=hosted)
        assert run(exe, "a b", expected=42).splitlines() == [b"a b", b"done"]
        check_startup(driver, exe)
        if host == "x86_64-windows":
            check_startup(driver, exe, "--target=x86_64-windows-msvc")
            for target in ("x86_64-windows", "x86_64-windows-msvc"):
                check_dll_lifetime(driver, exe, "--target=" + target)
        run(driver, "-ffreestanding", "-c", "-", "-o", "value.obj",
            data=b"int seed(){return 42;} int n=seed(); int value(){return n;}")
        run(driver, "-ffreestanding", "-c", "-", "-o", "main.obj",
            data=b"int value(); int main(){return value();}")
        run(driver, "-ffreestanding", "value.obj", "main.obj", "-o", exe)
        run(exe, expected=42)
        failure = run(driver, "--ld=missing-link-tool.exe", source, "-o", exe, expected=1)
        assert not failure


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    check(parser.parse_args().bin.resolve())
    print("Windows driver, VM, COFF and PE checks passed")
