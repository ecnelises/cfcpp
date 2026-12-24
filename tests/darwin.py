#!/usr/bin/env python3
"""Exercise Apple arm64 executables with system ld and optionally LLD."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def run(*command, status=0, output=None, env=None):
    p = subprocess.run(command, capture_output=True, timeout=60, env=env)
    if p.returncode != status or (output is not None and p.stdout != output):
        raise AssertionError(f"{command}: {p.returncode}, {p.stdout[:200]!r}, {p.stderr[:1000]!r}")
    return p.stdout


def check(compiler, linker, root):
    flags = ["--ld=" + linker] if linker else []
    app = root / "example"
    source = root / "lifetime.cpp"
    source.write_text(r'''
#if !defined(__arm64__) || !defined(__aarch64__) || !defined(__MACH__) || !defined(__APPLE__)
#error wrong target
#endif
static_assert(sizeof(long double) == __SIZEOF_LONG_DOUBLE__ && sizeof(long double) == 8);
extern "C" int putchar(int);
struct Log {
  char ch;
  Log(char c) : ch(c) { putchar(c); }
  ~Log() { putchar(ch + 32); }
};
Log first('A');
thread_local Log local('T');
int main(int argc, char **argv) {
  static Log last('B');
  if (argc != 2 || argv[1][0] != 'x' || local.ch != 'T') return 1;
  return 42;
}
''')
    for opt in ("-O0", "-O2"):
        obj = root / "lifetime.o"
        run(compiler, "--target=arm64-apple-darwin", opt, "-c", source, "-o", obj)
        if not linker:
            # Startup and termination must also survive an external link.
            run("xcrun", "clang", obj, "-o", app)
            run(app, "x", status=42, output=b"ABTtba")
        for path in (source, obj):
            run(compiler, *flags, opt, path, "-o", app)
            run(app, "x", status=42, output=b"ABTtba")
    # Exercise the same program through the split CFIR and assembler paths.
    ir = root / "lifetime.cfir"
    run(compiler.with_name("cfcpp-fe"), source, "-o", ir)
    run(compiler.with_name("cfcpp-codegen"), *flags, "--link", ir, "-o", app)
    run(app, "x", status=42, output=b"ABTtba")
    asm = root / "lifetime.s"
    assembled = root / "assembled.o"
    run(compiler, "-O2", "-S", source, "-o", asm)
    run("xcrun", "as", "-arch", "arm64", asm, "-o", assembled)
    for artifact in (obj, assembled):
        commands = run("xcrun", "otool", "-l", artifact)
        if b"minos 11.0" not in commands:
            raise AssertionError(f"unexpected deployment version in {artifact}")
    run(compiler, *flags, assembled, "-o", app)
    run(app, "x", status=42, output=b"ABTtba")
    run(compiler, *flags, "-O2", ROOT / "examples/records.cpp", "-o", app)
    run(app, output=b"1 lime\n3 apple\n3 olive\n")
    sdk = run("xcrun", "--sdk", "macosx", "--show-sdk-path").decode().strip()
    stale = dict(os.environ, SDKROOT=str(root / "removed.sdk"))
    for extra in (["--sysroot=" + sdk], []):
        run(compiler, *flags, *extra, ROOT / "examples/sum.cpp", "-o", app, env=stale)
        run(app, status=45)
    run(compiler, *flags, "-ffreestanding", ROOT / "examples/sum.cpp", "-o", app)
    run(app, status=45, output=b"")
    run(compiler, *flags, "-std=c++26", ROOT / "tests/programs/clock_ids.cpp", "-o", app)
    run(app, status=42)
    # Keep a relocated read-only pointer in the textual assembly path too.
    asm = root / "const.s"
    obj = root / "const.o"
    source.write_text("int n=42; int *const p=&n; int main(){return *p;}")
    run(compiler, "-S", source, "-o", asm)
    assert ".section __DATA,__const" in asm.read_text()
    run("xcrun", "as", "-arch", "arm64", asm, "-o", obj)
    run(compiler, *flags, obj, "-o", app)
    run(app, status=42)
    print(f"Darwin arm64 passed with {linker or 'default linker'}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=Path("build/bin/cfcpp"))
    parser.add_argument("--ld", action="append", default=[])
    args = parser.parse_args()
    if json.loads(run(args.compiler, "--version", "--json"))["host"] != "aarch64-darwin":
        parser.error("native Apple Silicon host required")
    with tempfile.TemporaryDirectory() as work:
        for ld in [None, *args.ld]:
            check(args.compiler.resolve(), ld, Path(work))
