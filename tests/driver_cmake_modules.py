#!/usr/bin/env python3
"""Build and incrementally update a named-module library and a separate Ninja consumer."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile


SOURCES = {
    "CMakeLists.txt": """\
cmake_minimum_required(VERSION 3.28)
project(Consumer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD @EDITION@)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(calc STATIC)
target_sources(calc PUBLIC FILE_SET CXX_MODULES FILES "api file.cppm" detail.cppm extra.cppm)
target_sources(calc PRIVATE compute.cpp)
target_include_directories(calc PRIVATE "include dir")
target_compile_definitions(calc PRIVATE CF_VALUE=20)
add_executable(answer main.cpp independent.cpp)
target_link_libraries(answer PRIVATE calc)
""",
    "api file.cppm": """\
export module Calc;
export import :detail;
export int value();
""",
    "include dir/settings.hpp": "#define BONUS 1\n",
    "detail.cppm": """\
module;
#include <settings.hpp>
export module Calc:detail;
export constexpr int increment = BONUS;
export template<class T> constexpr T twice(T n) { return n + n; }
""",
    "compute.cpp": """\
module Calc;
int value(){ return twice(CF_VALUE) + increment; }
""",
    "main.cpp": """\
#include "select.hpp"
import Calc;
#if USE_EXTRA
import Extra;
#endif
int other();
int main() {
    int result = value() + increment + other();
#if USE_EXTRA
    result += correction();
#endif
    return result;
}
""",
    "independent.cpp": "int other(){return 0;}\n",
    "extra.cppm": """\
export module Extra;
export constexpr int correction() { return 3; }
""",
    "select.hpp": "#define USE_EXTRA 0\n",
}


def check(compiler, cmake, edition, target, toolchain):
    with tempfile.TemporaryDirectory(prefix="cfcpp modules ") as tmp:
        root = Path(tmp)
        out = root / "build tree"
        for name, text in SOURCES.items():
            path = root / name
            path.parent.mkdir(exist_ok=True)
            path.write_text(text.replace("@EDITION@", str(edition)), encoding="utf-8")
        configure = [cmake, "-S", root, "-B", out, "-G", "Ninja", "--toolchain", toolchain,
                     "-DCMAKE_CXX_COMPILER=" + compiler.as_posix()]
        if target:
            configure.append("-DCMAKE_CXX_FLAGS=--target=" + target)
        if os.name == "nt":
            configure.append("-DCMAKE_NINJA_FORCE_RESPONSE_FILE=ON")
        subprocess.run(configure, check=True, timeout=120)
        command = [cmake, "--build", out, "--parallel", "2"]
        exe = out / ("answer.exe" if os.name == "nt" else "answer")
        objects = {}

        def build(expected, changed):
            subprocess.run(command, check=True, timeout=120)
            result = subprocess.run([exe], timeout=15)
            if result.returncode != expected:
                raise RuntimeError(f"{exe} returned {result.returncode}, expected {expected}")
            current = {p.stem: p.stat().st_mtime_ns for unit in ("answer", "calc")
                       for p in (out / "CMakeFiles" / (unit + ".dir")).rglob("*")
                       if p.suffix in (".o", ".obj")}
            rebuilt = {name for name in current if objects.get(name) != current[name]}
            if rebuilt != set(changed) or objects.keys() - current.keys():
                raise RuntimeError(f"expected {changed} to rebuild, got {sorted(rebuilt)}")
            objects.update(current)

        affected = ("detail.cppm", "api_file.cppm", "compute.cpp", "main.cpp")
        build(42, (*affected, "independent.cpp", "extra.cppm"))
        build(42, ())
        # Header input to a partition, re-exported through the primary interface.
        header = root / "include dir/settings.hpp"
        header.write_text("#define BONUS 2\n")
        build(44, affected)
        (root / "compute.cpp").write_text(
            SOURCES["compute.cpp"].replace("increment;", "increment + 1;"))
        build(45, ("compute.cpp",))
        # The consumer acquires an import without a change to its source file.
        (root / "select.hpp").write_text("#define USE_EXTRA 1\n")
        build(48, ("main.cpp",))
        rule, = json.loads(next(out.rglob("main.cpp.*.ddi")).read_text(encoding="utf-8"))["rules"]
        if {item["logical-name"] for item in rule["requires"]} != {"Calc", "Extra"}:
            raise RuntimeError(f"stale import graph: {rule}")
        (root / "extra.cppm").write_text(SOURCES["extra.cppm"].replace("return 3", "return 4"))
        build(49, ("extra.cppm", "main.cpp"))
        # Removing only the primary interface image must re-run its producer.
        image, = out.rglob("Calc.pcm")
        image.unlink()
        build(49, ("api_file.cppm", "compute.cpp", "main.cpp"))
        header.write_text("#error blocked partition\n")
        failed = subprocess.run(command, capture_output=True, timeout=120)
        if not failed.returncode or b"blocked partition" not in failed.stdout + failed.stderr:
            raise RuntimeError("expected a failed scan of the partition")
        header.write_text("#define BONUS 3\n")
        build(51, affected)
        build(51, ())
        print(f"C++{edition} {target or 'host'}: module dependencies, rebuilds and recovery passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--edition", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--target")
    args = parser.parse_args()
    toolchain = Path(__file__).resolve().parents[1] / "cmake/cfcpp.cmake"
    check(args.compiler.resolve(), args.cmake, args.edition, args.target, toolchain)
