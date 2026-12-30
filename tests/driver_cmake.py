#!/usr/bin/env python3
"""Build and incrementally relink a C++ program and static library with Ninja."""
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
            'add_library(offset STATIC "offset file.cpp")\n'
            'set_target_properties(offset PROPERTIES OUTPUT_NAME "offset library")\n'
            'target_include_directories(offset PRIVATE "include dir")\n'
            'file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/archive-path.txt" '
            'CONTENT "$<TARGET_FILE:offset>")\n'
            'add_executable(answer client.cpp "answer file.cpp")\n'
            'target_link_libraries(answer PRIVATE offset)\n'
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
        adjustment = headers / "offset.hpp"
        adjustment.write_text("constexpr int offset = 0;\n")
        (root / "offset file.cpp").write_text(
            '#include <offset.hpp>\nint adjustment() { return offset; }\n')
        requirement = {20: "__cplusplus == 202002L", 23: "__cplusplus == 202302L",
                       26: "__cplusplus > 202302L"}[edition]
        client.write_text(
            f'static_assert({requirement});\n'
            'int answer();\nint adjustment();\n'
            'int main() { return answer() + adjustment(); }\n')
        configure = [cmake, "-S", root, "-B", out, "-G", "Ninja",
                     "--toolchain", toolchain,
                     "-DCMAKE_CXX_COMPILER=" + compiler.as_posix()]
        if os.name == "nt":
            configure.append("-DCMAKE_NINJA_FORCE_RESPONSE_FILE=ON")
        if target:
            configure.append("-DCMAKE_CXX_FLAGS=--target=" + target)
        subprocess.run(configure, check=True, timeout=120)
        archive = Path((out / "archive-path.txt").read_text(encoding="utf-8"))

        def build(expected):
            subprocess.run([cmake, "--build", out, "--parallel", "2", "--verbose"],
                           check=True, timeout=120)
            exe = out / ("answer.exe" if os.name == "nt" else "answer")
            result = subprocess.run([exe], timeout=15)
            if result.returncode != expected:
                raise RuntimeError(f"{exe} returned {result.returncode}, expected {expected}")
            objects = {p.name: p.stat().st_mtime_ns for name in ("answer", "offset")
                       for p in (out / "CMakeFiles" / (name + ".dir")).rglob("*")
                       if p.suffix in (".o", ".obj")}
            return objects, archive.stat().st_mtime_ns

        before, library = build(42)
        if len(before) != 3 or build(42) != (before, library):
            raise RuntimeError(f"unexpected object set or redundant rebuild: {before}")
        header.write_text("constexpr int value = 21;\n")
        after, unchanged = build(44)
        changed = [f for f in before if before[f] != after[f]]
        if len(changed) != 1 or not changed[0].startswith("answer") or unchanged != library:
            raise RuntimeError(f"wrong objects or archive rebuilt: {changed}")
        adjustment.write_text("constexpr int offset = 2;\n")
        final, updated = build(46)
        changed = [f for f in after if after[f] != final[f]]
        if len(changed) != 1 or not changed[0].startswith("offset") or updated == library:
            raise RuntimeError(f"library rebuild failed: {changed}")
        if build(46) != (final, updated):
            raise RuntimeError("repeated build changed the final objects or library")
        print(f"C++{edition} {target or 'host'}: 42, 42, 44, 46, 46 with selective rebuilds")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--edition", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--target")
    args = parser.parse_args()
    check(args.compiler.resolve(), args.cmake, args.edition, args.target)
