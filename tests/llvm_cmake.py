#!/usr/bin/env python3
"""Configure upstream LLVM with cl for C and either cfcpp or cl for C++."""
import argparse
import os
from pathlib import Path
import subprocess

from llvm_objects import sdk_flags
from llvm_windows import checksum, invoke


def check_headers(build, compiler, flags, standard):
    # The driver also searches the working directory. A probe in the
    # cfcpp checkout could hide a missing resource directory in Ninja.
    build.mkdir(parents=True, exist_ok=True)
    source = b"""#include <sys/types.h>
#include <unistd.h>
#include <algorithm>
static_assert(sizeof(ssize_t) == sizeof(void*));
static_assert(std::max(20, 42) == 42);
"""
    try:
        invoke(build, [compiler, *flags, f"-std=c++{standard}", "-fsyntax-only", "-"], source)
    except RuntimeError as error:
        raise RuntimeError("LLVM header probe failed in the build directory. "
                           "Check the driver installation and lib/cfcpp resources.") from error


def configure(source, build, compiler, standard, opt, include_tests=False):
    root = Path(__file__).resolve().parents[1]
    command = [
        "cmake", "-S", source / "llvm", "-B", build, "-G", "Ninja",
        "-DCMAKE_C_COMPILER=cl", "-DCMAKE_CXX_STANDARD=" + str(standard),
        "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_TRY_COMPILE_CONFIGURATION=Release",
        "-DLLVM_HOST_TRIPLE=x86_64-pc-windows-msvc", "-DLLVM_TARGETS_TO_BUILD=X86",
        "-DLLVM_ENABLE_RTTI=ON", "-DLLVM_ENABLE_EH=ON", "-DLLVM_ENABLE_ASSERTIONS=OFF",
        "-DLLVM_INCLUDE_TESTS=" + ("ON" if include_tests else "OFF"),
        "-DLLVM_INCLUDE_BENCHMARKS=OFF",
        "-DLLVM_ENABLE_WARNINGS=OFF", "-DLLVM_ENABLE_DIA_SDK=OFF",
        "-DLLVM_ENABLE_ZLIB=OFF", "-DLLVM_ENABLE_ZSTD=OFF",
        # These DLLs require a linker export file and a Windows driver
        # classification outside the supported static tool configuration.
        "-DLLVM_TOOL_LTO_BUILD=OFF", "-DLLVM_TOOL_REMARKS_SHLIB_BUILD=OFF",
    ]
    if compiler is None:
        command.append("-DCMAKE_CXX_COMPILER=cl")
    else:
        target = "x86_64-windows-msvc"
        flags = ["--target=" + target, "-O" + str(opt), "-DGNU_ATOMICS=1", *sdk_flags(target)]
        check_headers(build, compiler, flags, standard)
        command.extend([
            "--toolchain", root / "cmake/cfcpp.cmake",
            "-DCMAKE_PROJECT_LLVM_INCLUDE=" + (root / "tests/llvm_project.cmake").as_posix(),
            "-DCMAKE_CXX_COMPILER=" + compiler.as_posix(),
            "-DCMAKE_CXX_FLAGS=" + subprocess.list2cmdline(flags),
            "-DCMAKE_CXX_FLAGS_RELEASE=-DNDEBUG",
        ])
        print(compiler, checksum(compiler), flush=True)
    env = dict(os.environ, CMAKE_NINJA_FORCE_RESPONSE_FILE="ON")
    if compiler is None and include_tests:
        # Support/JSONTest.cpp compares literal UTF-8 replacement characters
        # with byte escapes. Use UTF-8 for both source and execution on cl.
        env["CXXFLAGS"] = (env.get("CXXFLAGS", "") + " /utf-8").strip()
    subprocess.run(command, check=True, timeout=1200, env=env)
    cache = (build / "CMakeCache.txt").read_text(encoding="utf-8").splitlines()
    if "LLVM_HAS_ATOMICS:INTERNAL=1" not in cache:
        raise RuntimeError("LLVM did not detect working atomic builtins")
    if compiler is not None:
        for width in ("", "64"):
            probe = f"HAVE_CXX_ATOMICS{width}_WITHOUT_LIB"
            if f"{probe}:INTERNAL=1" not in cache:
                raise RuntimeError(f"{probe} did not link with cfcpp. "
                                   "Inspect CMakeFiles/CMakeConfigureLog.yaml.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True, help="llvm-project checkout")
    parser.add_argument("--build", type=Path, required=True, help="separate Ninja build directory")
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--reference", action="store_true", help="configure a separate cl build")
    parser.add_argument("--standard", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--opt", type=int, choices=(0, 2), default=0)
    parser.add_argument("--include-tests", action="store_true",
                        help="make the upstream LLVM unit test targets available")
    args = parser.parse_args()
    if os.name != "nt":
        parser.error("use an x64 Visual Studio developer shell on Windows")
    compiler = None if args.reference else (args.bin / "cfcpp.exe").resolve(strict=True)
    configure(args.source.resolve(strict=True), args.build.resolve(), compiler,
              args.standard, args.opt, args.include_tests)
