#!/usr/bin/env python3
"""Compare two independently compiled sides of the variadic C ABI."""
import argparse
import itertools
import json
from pathlib import Path
import platform
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
TRIPLES = {
    "x86_64-linux": "x86_64-linux-gnu",
    "aarch64-linux": "aarch64-linux-gnu",
    "riscv64-linux": "riscv64-linux-gnu",
    "aarch64-darwin": "arm64-apple-macos11",
    "x86_64-windows-gnu": "x86_64-w64-windows-gnu",
    "x86_64-windows-msvc": "x86_64-pc-windows-msvc",
    "aarch64-windows": "aarch64-w64-windows-gnu",
}


def run(*command, expected=0):
    test = subprocess.run(command, text=True, errors="replace", capture_output=True, timeout=60)
    if test.returncode != expected:
        raise RuntimeError(f"{test.args!r} exited {test.returncode}, expected {expected}\n"
                           f"{test.stdout[:1000]}\n{test.stderr[:2000]}")
    return test.stdout


def execute(program, target):
    if platform.system() == "Windows" and "-windows" in target:
        native = {"amd64": "x86_64", "arm64": "aarch64"}.get(platform.machine().lower())
        if native and target.startswith(native + "-"):
            run(program, expected=42)
            return "native"
    if target == "aarch64-darwin" and platform.system() == "Darwin" and platform.machine() == "arm64":
        run(program, expected=42)
        return "native"
    if target.endswith("-linux"):
        arch = target.split("-")[0]
        if platform.system() == "Linux" and arch == platform.machine():
            run(program, expected=42)
            return "native"
        run("qemu-" + arch, program, expected=42)
        return "qemu-user"
    report = json.loads(run(sys.executable, ROOT / "emulate.py", program, target, "--json"))
    if report["result"] != 42 or report["imports"] or report["stdout"] or report["stderr"]:
        raise RuntimeError(f"{target} unexpected guest result {report!r}")
    return "unicorn"


def compare(args):
    records = []
    cl = Path(args.reference).stem.lower() == "cl"
    if cl:
        targets = args.targets or ["x86_64-windows-msvc"]
        if set(targets) - {"x86_64-windows-gnu", "x86_64-windows-msvc"}:
            raise ValueError("use the x64 cl toolchain and an x64 Windows target")
        info = subprocess.run([args.reference], capture_output=True, text=True,
                              errors="replace", timeout=10)
        reference = info.stderr.splitlines()[0]
    else:
        targets = args.targets or list(TRIPLES)
        reference = run(args.reference, "--version").splitlines()[0]
    for target in targets:
        with tempfile.TemporaryDirectory() as tmp:
            ref = Path(tmp) / "peer.o"
            program = Path(tmp) / ("program.exe" if "-windows" in target else "program")
            source = ROOT / "abi" / "varargs.cpp"
            flags = ["-std=c++23", "-ffreestanding"]
            defines = (["-DTEST_X64_WINDOWS_RECORDS"] if target.startswith("x86_64-windows-")
                       else [])
            if target == "x86_64-windows-gnu" and not cl:
                defines.append("-DTEST_MINGW_CLASSES")
            ref_levels = ["/Od", "/O2"] if cl else ["-O0", "-O2"]
            for ref_level, level in itertools.product(ref_levels, ("-O0", "-O2")):
                if level == "-O0":
                    if cl:
                        run(args.reference, "/nologo", "/std:c++20", "/Zl", "/GS-", "/c",
                            *defines, ref_level, source, "/Fo" + str(ref))
                    else:
                        run(args.reference, "--target=" + TRIPLES[target], *flags, *defines, ref_level,
                            "-fno-exceptions", "-fno-stack-protector", "-c", source, "-o", ref)
                for ld in args.ld or [None]:
                    linker = ["--ld=" + ld] if ld else []
                    run(args.compiler, "--target=" + target, *flags, *defines, *linker,
                        level, source, ref, "-o", program)
                    engine = execute(program, target)
                    records.append({"target": target, "reference": ref_level, "level": level,
                                    "linker": ld or "default", "engine": engine, "result": 42})
    return {"compiler": run(args.compiler, "--version").splitlines()[0],
            "reference": reference,
            "case": "variadic-calls", "checks": records}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="clang++")
    parser.add_argument("--targets", nargs="+", choices=TRIPLES)
    parser.add_argument("--ld", action="append", help="linker to test, repeat for multiple linkers")
    parser.add_argument("--json", type=Path)
    options = parser.parse_args()
    result = compare(options)
    if options.json:
        options.json.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"{len(result['checks'])} mixed-object executions passed")
