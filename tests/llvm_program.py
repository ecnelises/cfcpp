#!/usr/bin/env python3
"""Link and run a closed program built from unmodified LLVM Support sources.

The reference uses the complete cl archive from llvm_objects.py. Each
cfcpp configuration independently compiles the selected files to IR and
links them with the same client. No reference object enters that link.
"""
import argparse
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from llvm_objects import project, sdk_flags
from llvm_windows import HERE, TARGETS, checksum, invoke, lines

PROFILES = {
    "program": (HERE / "llvm-program.cpp", 512 * 9 + 257 + 256 * 256 + 1 + 256,
                ("APInt", "StringRef", "SmallVector", "MemAlloc", "JSON", "ConvertUTF")),
    "containers": (HERE / "llvm-containers.cpp", 513 + 2048,
                   ("SmallVector", "MemAlloc", "StringMap", "StringRef", "xxhash", "ErrorHandling")),
    "json": (HERE / "llvm-json.cpp", 512 + 64 + 16,
             ("JSON", "Error", "FormatVariadic", "NativeFormatting", "CommandLine", "Debug",
              "StringMap", "xxhash", "SmallPtrSet", "ManagedStatic", "ErrorHandling",
              "raw_ostream", "SmallVector", "StringRef", "MemAlloc", "APInt", "Allocator",
              "StringExtras", "Twine", "ConvertUTF", "Process", "Signals", "Threading", "Path")),
}


def reference_files(args):
    """Reject missing, modified, stale or wrong-configuration reference objects."""
    report = json.loads(args.reference_report.read_bytes())
    if (report["target"], report["year"], report["opt"]) != ("cl", 20, 0):
        raise ValueError("expected cl /std:c++20 /Od objects")
    if report["config"] != checksum(args.build / "include/llvm/Config/llvm-config.h"):
        raise ValueError("LLVM configuration differs from the reference")
    rows = iter(report["results"])
    objects = []
    for name in ("Demangle", "Support"):
        proj, _, _, sources = project(args.source, args.build, name)
        if checksum(proj) != report["projects"][name]:
            raise ValueError(f"different project file for {name}")
        for i, src in enumerate(sources, 1):
            row = next(rows, None)
            obj = args.reference_objects / f"{name}-{i}-{src.name}.obj"
            if (not row or row["status"] != "PASS" or row["component"] != name
                    or src != Path(row["source"]) or checksum(src) != row["sha256"]
                    or checksum(obj) != row["object_sha256"]):
                raise ValueError(f"missing or different reference for {src}")
            objects.append(obj)
    if next(rows, None):
        raise ValueError("extra reference object")
    return objects


def build_reference(work, args, flags, client):
    objects = reference_files(args)
    lib = work / "support.lib"
    exe = work / "reference.exe"
    invoke(work, ["lib", "/nologo", "/out:" + str(lib), *objects])
    libraries = ["advapi32", "shell32", "ole32", "uuid", "user32", "psapi",
                 "version", "ws2_32", "ntdll", "dbghelp"]
    invoke(work, ["cl", "/nologo", "/utf-8", "/permissive-", "/MD", "/GR-", "/Od",
                  "/std:c++20", *flags, client, lib, *[x + ".lib" for x in libraries],
                  "/Fe" + str(exe)])
    return invoke(work, [exe])


def build_program(work, common, flags, client, files, libraries):
    units = []
    for path in (client, *files):
        unit = work / (path.stem + ".cfir")
        invoke(work, [*common, *flags, "--emit-ir", path, "-o", unit])
        units.append(unit)
    exe = work / "program.exe"
    log = invoke(work, [*common, "--gc-ir", *units, *libraries, "-o", exe])
    if log:
        print(log.decode(errors="replace"), flush=True)
    return checksum(exe), invoke(work, [exe])


def run(args):
    args.source = args.source.resolve(strict=True)
    args.build = args.build.resolve(strict=True)
    args.reference_objects = args.reference_objects.resolve(strict=True)
    driver = (args.bin / "cfcpp.exe").resolve(strict=True)
    _, includes, macros, sources = project(args.source, args.build, "Support")
    flags = ["-I" + str(i) for i in includes] + ["-D" + m for m in macros]
    client, rows, units = PROFILES[args.profile]
    libraries = []
    if args.profile == "json":
        # Use the SDK import libraries for the known-folder, console and
        # last-error APIs beyond the driver's minimal startup imports.
        libraries = ["kernel32.lib", "shell32.lib", "ole32.lib", "uuid.lib", "ntdll.lib"]
    if args.profile in ("containers", "json"):
        # Exercise the optional release configuration separately. The
        # normal program retains all assertions in its client and units.
        flags.append("-DNDEBUG")
    files = [args.source / "llvm/lib/Support" / (name + ".cpp") for name in units]
    for path in files:
        if path not in sources:
            raise ValueError(f"not in LLVMSupport: {path}")
    with TemporaryDirectory(prefix="llvm reference ") as tmp:
        expected = build_reference(Path(tmp), args, flags, client)
    if len(lines(expected)) != rows:
        raise ValueError("incomplete reference output")
    report = {"compiler": checksum(driver), "client": checksum(client), "profile": args.profile,
              "extra_flags": {},
              "sources": {p.name: checksum(p) for p in files},
              "reference": checksum(args.reference_report),
              "expected": hashlib.sha256(expected).hexdigest(), "results": []}
    print("cl", rows, report["expected"], flush=True)
    for year in args.standards:
        for target in args.targets:
            extra = sdk_flags(target) if args.profile in ("containers", "json") else []
            report["extra_flags"][target] = extra
            for level in (0, 2):
                common = [driver, "--target=" + target, f"-std=c++{year}", f"-O{level}"]
                print(target, year, level, flush=True)
                with TemporaryDirectory(prefix="llvm program ") as tmp:
                    binary, actual = build_program(Path(tmp), common, flags + extra,
                                                   client, files, libraries)
                if actual != expected:
                    a, b = lines(actual), lines(expected)
                    bad = next((i for i, (x, y) in enumerate(zip(a, b), 1) if x != y), None)
                    raise ValueError(f"output differs, lengths {len(a)}/{len(b)}, first mismatch {bad}")
                report["results"].append(dict(target=target, year=year, opt=level,
                                               binary=binary, rows=rows, bytes=len(actual),
                                               output=hashlib.sha256(actual).hexdigest()))
                print(f"  PASS {rows} rows, {len(actual)} bytes", flush=True)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--build", type=Path, required=True)
    parser.add_argument("--reference-objects", type=Path, required=True)
    parser.add_argument("--reference-report", type=Path, required=True)
    parser.add_argument("--standards", type=int, nargs="+", choices=(20, 23, 26), default=[20])
    parser.add_argument("--targets", nargs="+", choices=TARGETS, default=TARGETS)
    parser.add_argument("--profile", choices=PROFILES, default="program",
                        help="containers and json use the Windows SDK and NDEBUG")
    parser.add_argument("--json", type=Path)
    run(parser.parse_args())
