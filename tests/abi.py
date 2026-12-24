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
    "x86_64-windows": "x86_64-w64-windows-gnu",
    "aarch64-windows": "aarch64-w64-windows-gnu",
}


def run(*command, expected=0):
    test = subprocess.run(command, text=True, capture_output=True, timeout=60)
    if test.returncode != expected:
        raise RuntimeError(f"{test.args!r} exited {test.returncode}, expected {expected}\n"
                           f"{test.stdout[:1000]}\n{test.stderr[:2000]}")
    return test.stdout


def execute(program, target):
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
    for target in args.targets:
        with tempfile.TemporaryDirectory() as tmp:
            ref = Path(tmp) / "peer.o"
            program = Path(tmp) / "program"
            source = ROOT / "abi" / "varargs.cpp"
            flags = ["-std=c++23", "-ffreestanding"]
            for ref_level, level in itertools.product(("-O0", "-O2"), repeat=2):
                if level == "-O0":
                    run(args.reference, "--target=" + TRIPLES[target], *flags, ref_level,
                        "-fno-exceptions", "-fno-stack-protector", "-c", source, "-o", ref)
                for ld in args.ld or [None]:
                    linker = ["--ld=" + ld] if ld else []
                    run(args.compiler, "--target=" + target, *flags, *linker, level, source, ref, "-o", program)
                    engine = execute(program, target)
                    records.append({"target": target, "reference": ref_level, "level": level,
                                    "linker": ld or "default", "engine": engine, "result": 42})
    return {"compiler": run(args.compiler, "--version").splitlines()[0],
            "reference": run(args.reference, "--version").splitlines()[0],
            "case": "variadic-calls", "checks": records}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="clang++")
    parser.add_argument("--targets", nargs="+", choices=TRIPLES, default=list(TRIPLES))
    parser.add_argument("--ld", action="append", help="linker to test, repeat for multiple linkers")
    parser.add_argument("--json", type=Path)
    options = parser.parse_args()
    result = compare(options)
    if options.json:
        options.json.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"{len(result['checks'])} mixed-object executions passed")
