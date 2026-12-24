#!/usr/bin/env python3
"""Capture the CLI contract independently of the C++ embedding tests."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import subprocess
import tempfile
import time

from providers import prepare


def capture(binary, work):
    driver = binary / "cfcpp"
    prepare(work, driver)
    cases = []

    def record(name, flags, *, status=0, result=None, error=None, output="", artifact=None):
        args = ["--resource-dir=lib", "-Iinc", "--module-path=.", "--json", *flags]
        start = time.perf_counter_ns()
        proc = subprocess.run([driver, *args], cwd=work, capture_output=True,
                              env={**os.environ, "SOURCE_DATE_EPOCH": "0"}, timeout=90)
        row = dict(name=name, args=args, elapsed_ns=time.perf_counter_ns() - start,
                   status=proc.returncode, stdout=proc.stdout.decode(), stderr=proc.stderr.decode())
        if proc.returncode != status:
            raise AssertionError(row)
        if error and (json.loads(row["stderr"])["code"] != error or row["stdout"]):
            raise AssertionError(row)
        if result is not None:
            run = json.loads(row["stdout"])
            if (run["result"], run["stdout"], run["stderr"]) != (result, output, ""):
                raise AssertionError(row)
        if artifact:
            data = (work / artifact).read_bytes()
            row["artifact"] = dict(name=artifact, bytes=len(data), sha256=hashlib.sha256(data).hexdigest())
        cases.append(row)

    for source, result, output in (("examples/sum.cpp", 45, ""),
                                   ("examples/records.cpp", 0, "1 lime\n3 apple\n3 olive\n"),
                                   ("include.cpp", 42, ""), ("header.cpp", 42, ""),
                                   ("unicode.cpp", 42, ""), ("client.cpp", 42, "")):
        record(source, ["--run", source], result=result, output=output)
    modules = sorted(str(p.relative_to(work)) for p in (work / "examples/modules").glob("*.cpp*"))
    record("modules", ["--run", *modules], result=0, output="Twice the area is 42\n")
    record("dependencies", ["--target=vm", "--scan-deps", "--format=full", *modules])
    record("binary", ["--run", "-std=c++26", "binary.cpp"], result=42)
    record("macro", ["--check", "macro.cpp"], status=1, error="E.parse")
    record("missing", ["--check", "missing.cpp"], status=1, error="E.cpp")
    record("limit", ["--run", "--steps=2", "examples/sum.cpp"], status=1, error="E.vm.limit")
    for year in (20, 23, 26):
        flags = ["--run", f"-std=c++{year}"]
        record(f"range-{year}", [*flags, "range.cpp"], result=int(year == 20))
        record(f"auto-{year}", [*flags, "auto.cpp"], status=1,
               error="E.vm.erroneous.uninitialized" if year == 26 else "E.vm.ub.uninitialized")
        record(f"union-{year}", [*flags, "union.cpp"], status=1,
               error="E.vm.ub.lifetime" if year == 26 else "E.vm.ub.uninitialized")
        if year == 26:
            record("fold-26", [*flags, "fold.cpp"], result=42)
        else:
            record(f"fold-{year}", [*flags, "fold.cpp"], status=1, error="E.overload.ambiguous")
    for name, flags, source in (("sum.cfvm", ["--target=vm"], "examples/sum.cpp"),
                                ("answer.cfmi", ["--target=vm", "--precompile"], "answer.cppm"),
                                ("sum.cfir", ["--target=vm", "--emit-ir"], "examples/sum.cpp")):
        # The module client fixture already built one copy of answer.cfmi.
        # A successful no-op must not pass by reusing its artifact.
        (work / name).unlink(missing_ok=True)
        record(name, [*flags, source, "-o", name], artifact=name)
    return cases


def stable(rows):
    return {r["name"]: {k: v for k, v in r.items() if k != "elapsed_ns"} for r in rows}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    parser.add_argument("--json", type=Path, default=Path("build/roadmap.json"))
    parser.add_argument("--compare", type=Path)
    args = parser.parse_args()
    binary = args.bin.resolve()
    with tempfile.TemporaryDirectory() as temp:
        rows = capture(binary, Path(temp))
    data = {"format": "cfcpp.baseline/1", "platform": platform.platform(),
            "revision": os.environ.get("CFCPP_REVISION", "unknown"),
            "build_flags": os.environ.get("CFCPP_BUILD_FLAGS", "unknown"),
            "host_compiler": os.environ.get("CFCPP_HOST_COMPILER", "unknown"),
            "python": platform.python_version(),
            "compiler_sha256": hashlib.sha256((binary / "cfcpp").read_bytes()).hexdigest(),
            "version": json.loads(subprocess.check_output([binary / "cfcpp", "--version", "--json"])),
            "cases": rows}
    if args.compare:
        previous, current = stable(json.loads(args.compare.read_text())["cases"]), stable(rows)
        changes = [k for k in previous.keys() | current.keys() if previous.get(k) != current.get(k)]
        if changes:
            raise SystemExit(f"Changed CLI observations: {sorted(changes)}")
    args.json.write_text(json.dumps(data, indent=2) + "\n")
    print(f"{len(rows)} CLI observations recorded in {args.json}")
