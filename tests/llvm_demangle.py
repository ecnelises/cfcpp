#!/usr/bin/env python3
"""Build LLVMDemangle with cl and cfcpp on Windows x64, then compare clients.

Use a local llvm-project tree and the generated headers from its CMake build.
The test uses the library API directly. It does not run llvm-lit or build the
llvm-undname and llvm-cxxfilt tools.
"""
import hashlib
import re
from pathlib import Path
from tempfile import TemporaryDirectory

from llvm_windows import HERE, arguments, exercise, invoke, lines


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


def compare(mode, names, data, expected):
    if len(data) != len(names):
        raise ValueError(f"{mode} produced {len(data)} lines for {len(names)} symbols")
    for name, actual, want in zip(names, data, expected, strict=True):
        if actual != want:
            raise ValueError(f"{mode} {name!r} produced {actual!r}, expected {want!r}")


def check(args):
    source = args.source.resolve()
    llvm = source / "llvm"
    files = sources(llvm)
    with TemporaryDirectory(prefix="cfcpp llvm data ") as tmp:
        batches, expected = corpora(source, Path(tmp))
    reference = {"itanium": expected, "partial": expected}

    def checks(work, exe, target):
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
        return results

    exercise(args, "LLVMDemangle", files, HERE / "llvm-demangle.cpp", checks)


if __name__ == "__main__":
    check(arguments(__doc__))
