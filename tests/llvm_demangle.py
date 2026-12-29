#!/usr/bin/env python3
"""Build LLVMDemangle with cl and cfcpp on Windows x64, then compare clients.

Use a local llvm-project tree and the generated headers from its CMake build.
The test uses the library API directly. It does not run llvm-lit or build the
llvm-undname and llvm-cxxfilt tools.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

from conformance.runner.limits import capture
from conformance.runner.msvc import decode


HERE = Path(__file__).resolve().parent
TARGETS = ("x86_64-windows", "x86_64-windows-msvc")
LIMIT = 16 * 1024**2


def invoke(work, args, data=None):
    command = [str(x) for x in args]
    p = capture(command, cwd=work, data=data, timeout=180,
                memory_mib=2560, file_mib=192, output_bytes=LIMIT)
    if p.returncode or len(p.stdout) == LIMIT or len(p.stderr) == LIMIT:
        raise RuntimeError(f"{command} returned {p.returncode}\n"
                           + decode(p.stderr[:2000] + p.stdout[-2000:]))
    if p.stderr:
        print(decode(p.stderr), file=sys.stderr)
    return p.stdout


def checksum(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def lines(data):
    if not data or not data.endswith(b"\n"):
        raise ValueError("missing or incomplete client output")
    return data.replace(b"\r\n", b"\n")[:-1].split(b"\n")


def corpora(source, work):
    # Retain order, duplicates and invalid names from the line-oriented
    # demangler inputs. FileCheck patterns and command options are not inputs.
    inputs = []
    for path in sorted((source / "llvm/test/Demangle").glob("*.test")):
        for line in path.read_bytes().splitlines():
            name = line.strip()
            if name.startswith((b"?", b"_R", b"_D", b"_Z")):
                inputs.append(name)
    oracle = work / "cases.exe"
    invoke(work, ["cl", "/nologo", "/std:c++20", "/utf-8", "/MD",
                  "/I" + str(source / "libcxxabi/test"), HERE / "llvm-cases.cpp",
                  "/Fe" + str(oracle)])
    table = lines(invoke(work, [oracle]))
    if len(table) % 2:
        raise ValueError("invalid input/output pair in libc++abi table")
    symbols = table[::2]
    expected = table[1::2]
    batches = {"any": inputs, "microsoft": [s for s in inputs if s.startswith(b"?")],
               "itanium": symbols, "partial": symbols}
    for mode, names in batches.items():
        if not names or any(len(s) > 4093 or b"\0" in s for s in names):
            raise ValueError(f"missing or invalid inputs for {mode}")
    return batches, expected


def sources(llvm):
    directory = llvm / "lib/Demangle"
    text = (directory / "CMakeLists.txt").read_text(encoding="utf-8")
    match = re.search(r"add_llvm_component_library\(\s*LLVMDemangle\b([^)]+)\)", text)
    if not match:
        raise ValueError("cannot find the LLVMDemangle target")
    names = re.findall(r"(?m)^\s*([\w.-]+\.cpp)\s*$", match[1])
    files = [directory / name for name in names]
    if not files or len(files) != len(set(files)) or set(files) != set(directory.glob("*.cpp")):
        raise ValueError("unexpected LLVMDemangle source list, check the CMake target")
    return files


def build(work, files, includes, driver, year, opt, target):
    reference = target == "cl"
    if reference:
        common = ["cl", "/nologo", "/utf-8", "/permissive-", "/MD", "/Od", "/GR-", "/std:c++20"]
    else:
        common = [driver, "--target=" + target, f"-std=c++{year}", "-O" + str(opt)]
    macros = ["WIN32", "_WINDOWS", "UNICODE", "_UNICODE", "_HAS_EXCEPTIONS=0",
              "_CRT_SECURE_NO_WARNINGS", "LLVM_BUILD_STATIC"]
    flags = ["-I" + str(i) for i in includes] + ["-D" + m for m in macros]

    def compile_one(src):
        obj = work / (src.stem + ".obj")
        tail = ["/c", src, "/Fo" + str(obj)] if reference else ["-c", src, "-o", obj]
        invoke(work, [*common, *flags, *tail])
        if not obj.stat().st_size:
            raise ValueError(f"empty object for {src}")
        return obj

    objects = [compile_one(p) for p in files]
    lib = work / "LLVMDemangle.lib"
    invoke(work, ["lib", "/nologo", "/out:" + str(lib), *objects])
    client = compile_one(HERE / "llvm-demangle.cpp")
    exe = work / "demangle.exe"
    link = ["/Fe" + str(exe)] if reference else ["-o", exe]
    log = invoke(work, [*common, client, lib, *link])
    if log:
        print(decode(log), file=sys.stderr)
    return exe


def compare(mode, names, data, expected):
    if len(data) != len(names):
        raise ValueError(f"{mode} produced {len(data)} lines for {len(names)} symbols")
    for name, actual, want in zip(names, data, expected, strict=True):
        if actual != want:
            raise ValueError(f"{mode} {name!r} produced {actual!r}, expected {want!r}")


def check(args):
    source = args.source.resolve()
    llvm = source / "llvm"
    generated = args.build.resolve() / "include"
    driver = (args.bin / "cfcpp.exe").resolve()
    files = sources(llvm)
    report = {"compiler": checksum(driver),
              "config": checksum(generated / "llvm/Config/llvm-config.h"),
              "sources": {f.name: checksum(f) for f in files}, "results": []}
    with TemporaryDirectory(prefix="cfcpp llvm data ") as tmp:
        batches, expected = corpora(source, Path(tmp))
    reference = {"itanium": expected, "partial": expected}
    configurations = [("cl", 20, 0)]
    configurations.extend((target, year, opt) for year in args.standards
                          for target in TARGETS for opt in (0, 2))
    for target, year, opt in configurations:
        label = f"{target} c++{year} -O{opt}"
        print(f"Building {label}", flush=True)
        with TemporaryDirectory(prefix="cfcpp llvm ") as tmp:
            work = Path(tmp)
            exe = build(work, files, [generated, llvm / "include"], driver, year, opt, target)
            results = {}
            for mode, names in batches.items():
                content = b"\n".join(names) + b"\n"
                rows = lines(invoke(work, [exe, mode], content))
                if target == "cl" and mode not in reference:
                    reference[mode] = rows
                compare(mode, names, rows, reference[mode])
                results[mode] = {"inputs": len(names), "unique": len(set(names)),
                                 "input_sha256": hashlib.sha256(content).hexdigest(),
                                 "output_sha256": hashlib.sha256(b"\n".join(rows)).hexdigest()}
                print(f"  {mode} {len(rows)}/{len(names)}", flush=True)
            report["results"].append({"target": target, "year": year, "opt": opt,
                                      "binary": checksum(exe), "checks": results})
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True, help="llvm-project checkout")
    parser.add_argument("--build", type=Path, required=True, help="configured LLVM build")
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--standards", type=int, nargs="+", choices=(20, 23, 26), default=[20])
    parser.add_argument("--json", type=Path)
    check(parser.parse_args())
