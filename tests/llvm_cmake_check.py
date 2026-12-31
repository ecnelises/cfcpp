#!/usr/bin/env python3
"""Run the existing LLVM client comparisons on binaries built by upstream CMake."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import tempfile

import llvm_archive
import llvm_bitcode
import llvm_clients
import llvm_inspect
import llvm_mc
import llvm_pipeline
import llvm_tablegen
from llvm_windows import checksum


class Tools:
    def __init__(self, build, work, reference, report):
        self.target = "cl" if reference else "x86_64-windows-msvc"
        self.work = work / self.target
        self.work.mkdir()
        self.build = build.resolve(strict=True)
        cache = (self.build / "CMakeCache.txt").read_text(encoding="utf-8")
        config = dict(re.findall(r"^(\w+):\w+=(.*)$", cache, re.MULTILINE))
        compiler = Path(config["CMAKE_CXX_COMPILER"])
        if compiler.name.lower() != ("cl.exe" if reference else "cfcpp.exe"):
            raise ValueError(f"unexpected C++ compiler for {self.target}: {compiler}")
        self.driver = None if reference else compiler
        self.year = int(config["CMAKE_CXX_STANDARD"])
        self.opt = 0
        if not reference:
            flags = config["CMAKE_CXX_FLAGS"].split()
            if "--target=" + self.target not in flags:
                raise ValueError("expected the Windows MSVC ABI")
            levels = [int(flag[-1]) for flag in flags if flag in ("-O0", "-O2")]
            if len(levels) != 1:
                raise ValueError("expected an explicit optimization level")
            self.opt = levels[0]
        self.source = Path(config["CMAKE_HOME_DIRECTORY"]).resolve(strict=True)
        self.options = {k: config[k] for k in (
            "CMAKE_BUILD_TYPE", "CMAKE_CXX_STANDARD", "LLVM_ENABLE_ASSERTIONS",
            "LLVM_ENABLE_EH", "LLVM_ENABLE_RTTI", "LLVM_TARGETS_TO_BUILD", "LLVM_HOST_TRIPLE")}
        self.binaries = {}
        report[self.target] = {"build": str(self.build), "compiler": str(compiler),
                               "driver_sha256": checksum(compiler), "options": self.options,
                               "binaries": self.binaries}

    def stage(self, path):
        source = self.build / path
        dest = self.work / source.name
        if source.name not in self.binaries:
            shutil.copyfile(source, dest)
            self.binaries[source.name] = checksum(dest)
        return dest

    def program(self, name):
        return self.stage("bin/" + name + ".exe")


def exercise(args, work, report):
    builds = [Tools(args.reference, work, True, report["builds"]),
              Tools(args.build, work, False, report["builds"])]
    ref, cf = builds
    if ref.source != cf.source or ref.options != cf.options:
        raise ValueError("both builds must use the same LLVM checkout and profile")
    args.source = ref.source.parent

    def stage(*names):
        for build in builds:
            for name in names:
                build.program(name)

    if "base" in args.suite:
        report["undname"] = llvm_archive.exercise_tool(args, builds)
        stage("llvm-cxxfilt")
        llvm_tablegen.exercise_cxxfilt(builds, report)
        for name in ("llvm-min-tblgen", "llvm-tblgen"):
            stage(name)
            llvm_tablegen.exercise_tablegen(builds, report, name)
    if "filecheck" in args.suite:
        stage("llvm-undname")
        report["filecheck"] = llvm_archive.check_filecheck(
            args, [build.program("FileCheck") for build in builds])
    if "bitcode" in args.suite:
        stage("llvm-dis")
        llvm_tablegen.compare_tools(builds, report, "llvm-dis", [
            (["--help"], None, 0), (["--version"], None, 0),
            (["-o", "-"], b"bad bitcode", 1)])
        llvm_bitcode.check_files(args, builds, report)
    if "objects" in args.suite:
        stage("llvm-mc", "llvm-size", "llvm-strings", "llvm-readobj", "llvm-rc",
              "llvm-nm", "llvm-objdump", "llvm-symbolizer")
        ref.stage("lib/LLVMDemangle.lib")
        cf.stage("lib/LLVMOption.lib")
        llvm_tablegen.compare_tools(builds, report, "llvm-mc", llvm_mc.examples())
        llvm_mc.check_objects(builds, report)
        llvm_inspect.check_files(args, builds, report)
        llvm_clients.check_dump(args, builds, report)
    if "ir" in args.suite:
        stage("llvm-as", "llvm-bcanalyzer", "llvm-dis", "llvm-cat", "llvm-profdata", "llvm-cxxmap")
        llvm_clients.check_ir(args, builds, report)
    if "link" in args.suite:
        stage("llvm-as", "llvm-link", "llvm-diff", "llvm-extract", "llvm-dis")
        llvm_pipeline.check_link(builds, report)
    if "archives" in args.suite:
        stage("llvm-mc", "llvm-ar", "llvm-objcopy", "llvm-readobj", "llvm-objdump")
        llvm_pipeline.check_archives(builds, report)
    if "codegen" in args.suite:
        stage("opt", "llc", "llvm-ar", "llvm-objcopy", "llvm-readobj", "llvm-objdump")
        llvm_pipeline.check_codegen(builds, report)
    if "jit" in args.suite:
        stage("lli")
        llvm_pipeline.check_jit(builds, report)
    report["complete"] = True


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True, help="cl Ninja build directory")
    parser.add_argument("--build", type=Path, required=True, help="cfcpp Ninja build directory")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--suite", nargs="+", default=["base"],
                        choices=("base", "filecheck", "bitcode", "objects", "ir",
                                 "link", "archives", "codegen", "jit"))
    args = parser.parse_args()
    if os.name != "nt":
        parser.error("use an x64 Visual Studio developer shell on Windows")
    report = {"builds": {}, "clients": {}, "suites": args.suite, "complete": False}
    try:
        with tempfile.TemporaryDirectory(prefix="cfcpp-llvm-") as directory:
            exercise(args, Path(directory), report)
    finally:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
