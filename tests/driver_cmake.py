#!/usr/bin/env python3
"""Build a native C++ program with CMake and check Ninja header invalidation."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile


def check(compiler, cmake, edition, target):
    toolchain = Path(__file__).resolve().parents[1] / "cmake/cfcpp.cmake"
    with tempfile.TemporaryDirectory(prefix="cfcpp ninja ") as tmp:
        root = Path(tmp)
        out = root / "build"
        headers = root / "include dir"
        headers.mkdir()
        source = root / "answer file.cpp"
        client = root / "client.cpp"
        (root / "CMakeLists.txt").write_text(
            "cmake_minimum_required(VERSION 3.28)\n"
            "project(Answer LANGUAGES CXX)\n"
            f"set(CMAKE_CXX_STANDARD {edition})\n"
            "set(CMAKE_CXX_STANDARD_REQUIRED YES)\n"
            "set(CMAKE_CXX_EXTENSIONS OFF)\n"
            'add_executable(answer client.cpp "answer file.cpp")\n'
            'target_include_directories(answer PRIVATE "include dir")\n'
            'target_compile_definitions(answer PRIVATE BONUS=2)\n')
        header = headers / "value.hpp"
        header.write_text("constexpr int value = 20;\n")
        (headers / "answer.hpp").write_text(
            '#include "value.hpp"\n'
            'template<class T> concept Addable = requires(T a) { a + a; };\n'
            'template<Addable T> constexpr T twice(T a) { return a + a; }\n')
        source.write_text(
            '#include <answer.hpp>\n'
            'int answer() { return twice(value) + BONUS; }\n')
        requirement = {20: "__cplusplus == 202002L", 23: "__cplusplus == 202302L",
                       26: "__cplusplus > 202302L"}[edition]
        client.write_text(
            f'static_assert({requirement});\n'
            'int answer();\nint main() { return answer(); }\n')
        configure = [cmake, "-S", root, "-B", out, "-G", "Ninja",
                     "--toolchain", toolchain,
                     "-DCMAKE_CXX_COMPILER=" + compiler.as_posix()]
        if target:
            configure.append("-DCMAKE_CXX_FLAGS=--target=" + target)
        subprocess.run(configure, check=True, timeout=120)

        def build(expected):
            subprocess.run([cmake, "--build", out, "--parallel", "2", "--verbose"],
                           check=True, timeout=120)
            exe = out / ("answer.exe" if os.name == "nt" else "answer")
            result = subprocess.run([exe], timeout=15)
            if result.returncode != expected:
                raise RuntimeError(f"{exe} returned {result.returncode}, expected {expected}")
            objects = out / "CMakeFiles" / "answer.dir"
            return {p.name: p.stat().st_mtime_ns for p in objects.rglob("*")
                    if p.suffix in (".o", ".obj")}

        before = build(42)
        if len(before) != 2 or build(42) != before:
            raise RuntimeError(f"unexpected object set or redundant rebuild: {before}")
        header.write_text("constexpr int value = 21;\n")
        after = build(44)
        changed = [f for f in before if before[f] != after[f]]
        if len(changed) != 1 or not changed[0].startswith("answer"):
            raise RuntimeError(f"wrong objects recompiled: {changed}")
        print(f"C++{edition} {target or 'host'}: 42, 42, 44, only {changed[0]} rebuilt")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--edition", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--target")
    args = parser.parse_args()
    check(args.compiler.resolve(), args.cmake, args.edition, args.target)
