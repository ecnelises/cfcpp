#!/usr/bin/env python3
"""Build and incrementally relink a C++ program and static library with Ninja."""
import argparse
import os
import json
from pathlib import Path
import subprocess
import tempfile


def check_llvm_atomics(compiler, cmake, target):
    """Exercise LLVM's project hook without requiring an LLVM checkout."""
    project = Path(__file__).resolve().with_name("llvm_project.cmake")
    toolchain = project.parents[1] / "cmake/cfcpp.cmake"
    with tempfile.TemporaryDirectory(prefix="cfcpp llvm ") as tmp:
        root = Path(tmp)
        out = root / "build"
        (root / "CMakeLists.txt").write_text("""\
cmake_minimum_required(VERSION 3.28)
project(LLVM LANGUAGES C CXX)
if(NOT HAVE_CXX_ATOMICS_WITHOUT_LIB OR NOT HAVE_CXX_ATOMICS64_WITHOUT_LIB)
  message(FATAL_ERROR "Missing atomic probes would make ORC request libatomic")
endif()
if(NOT CMAKE_TRY_COMPILE_TARGET_TYPE STREQUAL "STATIC_LIBRARY")
  message(FATAL_ERROR "The probe changed later try_compile calls")
endif()
add_executable(counter counter.cpp)
""")
        (root / "counter.cpp").write_text("""\
#include <atomic>
#include <cstdint>
int main() {
    std::atomic<std::uint64_t> n{(1ULL << 34) + 40};
    auto old = n.fetch_add(2);
    return old == (1ULL << 34) + 40 && n.load() == (1ULL << 34) + 42 ? 42 : 1;
}
""")
        subprocess.run([
            cmake, "-S", root, "-B", out, "-G", "Ninja", "--toolchain", toolchain,
            "-DCMAKE_C_COMPILER=cl", "-DCMAKE_CXX_COMPILER=" + compiler.as_posix(),
            "-DCMAKE_CXX_FLAGS=--target=" + target, "-DCMAKE_CXX_STANDARD=20",
            "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_TRY_COMPILE_CONFIGURATION=Release",
            "-DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY",
            "-DCMAKE_PROJECT_LLVM_INCLUDE=" + project.as_posix(),
        ], check=True, timeout=120)
        subprocess.run([cmake, "--build", out], check=True, timeout=120)
        result = subprocess.run([out / "counter.exe"], timeout=15)
        if result.returncode != 42:
            raise RuntimeError(f"64-bit atomic probe returned {result.returncode}, expected 42")


def check(compiler, cmake, edition, target, mixed=False):
    toolchain = Path(__file__).resolve().parents[1] / "cmake/cfcpp.cmake"
    with tempfile.TemporaryDirectory(prefix="cfcpp ninja ") as tmp:
        root = Path(tmp)
        out = root / "build"
        headers = root / "include dir"
        headers.mkdir()
        source = root / "answer file.cpp"
        client = root / "client.cpp"
        if mixed:
            (root / "increment.c").write_text("int increment(int n) { return n + 1; }\n")
        (root / "CMakeLists.txt").write_text(
            "cmake_minimum_required(VERSION 3.28)\n"
            f"project(Answer LANGUAGES {'C CXX' if mixed else 'CXX'})\n"
            'file(WRITE "${CMAKE_BINARY_DIR}/compiler-info.txt" '
            '"${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")\n'
            f"set(CMAKE_CXX_STANDARD {edition})\n"
            "set(CMAKE_CXX_STANDARD_REQUIRED YES)\n"
            "set(CMAKE_CXX_EXTENSIONS OFF)\n"
            'add_library(offset STATIC "offset file.cpp")\n'
            'set_target_properties(offset PROPERTIES OUTPUT_NAME "offset library")\n'
            'target_include_directories(offset PRIVATE "include dir")\n'
            'file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/archive-path.txt" '
            'CONTENT "$<TARGET_FILE:offset>")\n'
            f'add_executable(answer client.cpp "answer file.cpp" {"increment.c" if mixed else ""})\n'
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
            + ('extern "C" int increment(int);\n'
               'int main() { return increment(answer()) + adjustment() - 1; }\n' if mixed else
               'int main() { return answer() + adjustment(); }\n'))
        configure = [cmake, "-S", root, "-B", out, "-G", "Ninja",
                     "--toolchain", toolchain,
                     "-DCMAKE_CXX_COMPILER=" + compiler.as_posix()]
        if os.name == "nt":
            configure.append("-DCMAKE_NINJA_FORCE_RESPONSE_FILE=ON")
            if mixed:
                configure.extend(["-DCMAKE_C_COMPILER=cl", "-DCMAKE_BUILD_TYPE=Release",
                                  "-DCMAKE_TRY_COMPILE_CONFIGURATION=Release"])
        if target:
            configure.append("-DCMAKE_CXX_FLAGS=--target=" + target)
        subprocess.run(configure, check=True, timeout=120)
        info = json.loads(subprocess.check_output([compiler, "--version", "--json"], timeout=15))
        detected = (out / "compiler-info.txt").read_text(encoding="utf-8")
        if detected != f"{info['name']} {info['version']}":
            raise RuntimeError(f"wrong CMake compiler identity: {detected!r}")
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
        if len(before) != (4 if mixed else 3) or build(42) != (before, library):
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
        mode = "C + C++" if mixed else "C++"
        print(f"{mode}{edition} {target or 'host'}: 42, 42, 44, 46, 46 with selective rebuilds")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--edition", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--target")
    parser.add_argument("--mixed", action="store_true", help="also compile a C object")
    args = parser.parse_args()
    check(args.compiler.resolve(), args.cmake, args.edition, args.target, args.mixed)
    if os.name == "nt" and args.mixed and args.target == "x86_64-windows-msvc":
        check_llvm_atomics(args.compiler.resolve(), args.cmake, args.target)
