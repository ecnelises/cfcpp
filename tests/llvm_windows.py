"""Shared driver for optional Windows differential tests with a local LLVM tree."""
import argparse
import hashlib
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

from conformance.runner.limits import capture
from conformance.runner.msvc import decode


HERE = Path(__file__).resolve().parent
TARGETS = ("x86_64-windows-gnu", "x86_64-windows-msvc")
LIMIT = 16 * 1024**2


def invoke(work, args, data=None, *, timeout=180, memory_mib=2560):
    command = [str(x) for x in args]
    p = capture(command, cwd=work, data=data, timeout=timeout,
                memory_mib=memory_mib, file_mib=192, output_bytes=LIMIT)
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


def build(work, files, includes, driver, year, opt, target, component, client_source):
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
    lib = work / (component + ".lib")
    invoke(work, ["lib", "/nologo", "/out:" + str(lib), *objects])
    client = compile_one(client_source)
    exe = work / "client.exe"
    link = ["/Fe" + str(exe)] if reference else ["-o", exe]
    log = invoke(work, [*common, client, lib, *link])
    if log:
        print(decode(log), file=sys.stderr)
    return exe


def exercise(args, component, files, client, checks):
    source = args.source.resolve()
    llvm = source / "llvm"
    generated = args.build.resolve() / "include"
    driver = (args.bin / "cfcpp.exe").resolve()
    report = {"compiler": checksum(driver), "component": component, "client": checksum(client),
              "config": checksum(generated / "llvm/Config/llvm-config.h"),
              "sources": {f.name: checksum(f) for f in files}, "results": []}
    configurations = [("cl", 20, 0)]
    configurations.extend((target, year, opt) for year in args.standards
                          for target in TARGETS for opt in (0, 2))
    for target, year, opt in configurations:
        label = f"{target} c++{year} -O{opt}"
        print(f"Building {label}", flush=True)
        with TemporaryDirectory(prefix="cfcpp llvm ") as tmp:
            work = Path(tmp)
            exe = build(work, files, [generated, llvm / "include"], driver,
                        year, opt, target, component, client)
            results = checks(work, exe, target)
            report["results"].append({"target": target, "year": year, "opt": opt,
                                      "binary": checksum(exe), "checks": results})
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


def arguments(description):
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument("--source", type=Path, required=True, help="llvm-project checkout")
    parser.add_argument("--build", type=Path, required=True, help="configured LLVM build")
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--standards", type=int, nargs="+", choices=(20, 23, 26), default=[20])
    parser.add_argument("--json", type=Path)
    return parser.parse_args()
