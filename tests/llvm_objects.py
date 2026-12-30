#!/usr/bin/env python3
"""Translate unmodified LLVM sources listed in a CMake Visual Studio build.

Use the Release project file lists, include paths and common definitions.
The language and optimization settings are deliberately independent of
the MSBuild flags. No link is attempted. A failed unit fails this run.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import os
import shutil
from subprocess import TimeoutExpired
from tempfile import TemporaryDirectory
import time
from xml.etree import ElementTree

from conformance.runner.limits import capture
from conformance.runner.msvc import decode
from llvm_windows import TARGETS, checksum


def project(root, build, component):
    if component.endswith(".vcxproj"):
        project_file = (build / component).resolve(strict=True)
        if not project_file.is_relative_to(build):
            raise ValueError(f"project outside the build tree: {project_file}")
    elif component.startswith("utils/"):
        project_file = build / component / (Path(component).name + ".vcxproj")
    elif component.startswith("llvm-"):
        project_file = build / "tools" / component / (component + ".vcxproj")
    else:
        project_file = build / "lib" / component / ("LLVM" + component + ".vcxproj")
    tree = ElementTree.parse(project_file)
    groups = [item for item in tree.findall(".//{*}ItemDefinitionGroup")
              if "'Release|x64'" in item.get("Condition", "")]
    if len(groups) != 1:
        raise ValueError(f"expected a Release x64 configuration in {project_file}")

    def setting(key):
        value = groups[0].findtext("./{*}ClCompile/{*}" + key)
        if not value:
            raise ValueError(f"missing {key} in {project_file}")
        return [s for s in value.split(";") if s and s != f"%({key})"]

    def path(value):
        entry = (project_file.parent / value).resolve(strict=True)
        if not (entry.is_relative_to(root) or entry.is_relative_to(build)):
            raise ValueError(f"unexpected path in {project_file}: {entry}")
        return entry

    includes = [path(v) for v in setting("AdditionalIncludeDirectories")]
    definitions = setting("PreprocessorDefinitions")
    files = [path(c.attrib["Include"]) for c in tree.findall(".//{*}ClCompile[@Include]")]
    if not files or len(set(files)) != len(files):
        raise ValueError(f"missing or duplicate translation units in {project_file}")
    return project_file, includes, definitions, files


def object_command(driver, target, year, opt, includes, macros, sdk, path, obj, *,
                   c_compiler=None, gnu_atomics=False):
    as_c = path.suffix == ".c" and (target == "cl" or c_compiler == "cl")
    if target == "cl" or as_c:
        flags = ["cl", "/nologo", "/utf-8", "/permissive-", "/MD", "/GR-",
                 "/Od" if opt == 0 else "/O2"]
        flags.extend("/I" + str(i) for i in includes)
        flags.extend("/D" + m for m in macros)
        mode = "/TC" if as_c else "/std:c++20"
        return [*flags, mode, "/c", str(path), "/Fo" + str(obj)], "C" if as_c else "C++"
    flags = [str(driver), "--target=" + target, f"-std=c++{year}", f"-O{opt}"]
    flags.extend("-I" + str(i) for i in includes)
    flags.extend("-D" + m for m in macros)
    flags.extend(sdk)
    if gnu_atomics:
        # Select the upstream implementation using __sync_* without
        # impersonating GCC or changing any LLVM source.
        flags.append("-DGNU_ATOMICS=1")
    return [*flags, "-c", str(path), "-o", str(obj)], "C++"


def amd64_object(path):
    with path.open("rb") as stream:
        header = stream.read(20)
    if len(header) != 20:
        return False
    # Anonymous bigobj headers carry the machine after the two signatures
    # and version. Ordinary COFF headers begin with the machine.
    if header[:6] == b"\0\0\xff\xff\x02\0":
        return header[6:8] == b"\x64\x86"
    return header[:2] == b"\x64\x86"


def cl_identity():
    path = shutil.which("cl.exe")
    if not path:
        raise ValueError("cl.exe is unavailable in this Developer Shell")
    return checksum(Path(path))


def translate(command, work, source, obj):
    result = {"source": str(source), "sha256": checksum(source), "arguments": command}
    start = time.monotonic()
    try:
        process = capture(command, cwd=work, timeout=180, memory_mib=2560,
                          file_mib=192, output_bytes=80000)
        result["exit"] = process.returncode
        result["diagnostics"] = decode(process.stderr + process.stdout)
        if process.returncode:
            result["status"] = "FAIL"
        elif not obj.is_file() or not obj.stat().st_size:
            result.update(status="ERROR", error="no object produced")
        elif not amd64_object(obj):
            result.update(status="ERROR", error="expected an AMD64 COFF object")
        else:
            result.update(status="PASS", object_sha256=checksum(obj))
    except (OSError, TimeoutExpired) as error:
        result.update(status="ERROR", error=str(error))
    result["seconds"] = round(time.monotonic() - start, 3)
    return result


def sdk_flags(target):
    """Use the SDK from the active Developer Shell after cfcpp's own headers."""
    try:
        kits = Path(os.environ["WindowsSdkDir"]) / "Include" / os.environ["WindowsSDKVersion"]
        vc = Path(os.environ["VCToolsInstallDir"]) / "include"
    except KeyError as error:
        raise ValueError("use an x64 Developer Shell for --windows-sdk") from error
    roots = [kits / "um", kits / "shared", kits / "ucrt", vc]
    if not all(p.is_dir() for p in roots):
        raise ValueError(f"missing SDK or Visual C++ headers in {roots}")
    # cfcpp provides a CRT-backed unistd.h. LLVM's MSVC project does
    # not probe for it and otherwise assumes only cl provides io.h.
    flags = ["-fms-extensions", "-DNOMINMAX", "-DHAVE_UNISTD_H=1"]
    # Without _MSC_VER the SDK's default DECLSPEC_UUID expands to nothing.
    # Keep COM interface identifiers for __uuidof in IID_PPV_ARGS.
    flags.append("-DDECLSPEC_UUID(x)=__declspec(uuid(x))")
    if target == "x86_64-windows-gnu":
        # Let the same SDK choose the x64 declarations for the other ABI.
        flags.extend(["-D_M_AMD64=100", "-D_WCHAR_T_DEFINED=1", "-D_NATIVE_WCHAR_T_DEFINED=1"])
    flags.extend("-idirafter" + str(p.resolve()) for p in roots)
    return flags


def run(args, work):
    source = args.source.resolve(strict=True)
    build = args.build.resolve(strict=True)
    config = build / "include/llvm/Config/llvm-config.h"
    report = {"target": args.target, "year": args.standard, "opt": args.opt,
              "config": checksum(config), "projects": {}, "results": []}
    reference = args.target == "cl"
    sdk = sdk_flags(args.target) if args.windows_sdk else []
    report["sdk_flags"] = sdk
    driver = None
    report.update(gnu_atomics=args.gnu_atomics, c_compiler=args.c_compiler)
    if reference or args.c_compiler:
        report["cl"] = cl_identity()
    if not reference:
        driver = (args.bin / "cfcpp.exe").resolve(strict=True)
        report["compiler"] = checksum(driver)
    for component in ("Demangle", "Support"):
        proj, includes, macros, files = project(source, build, component)
        report["projects"][component] = checksum(proj)
        counts = Counter()
        for index, path in enumerate(files, 1):
            obj = work / f"{component}-{index}-{path.name}.obj"
            command, language = object_command(
                driver, args.target, args.standard, args.opt, includes, macros, sdk,
                path, obj, c_compiler=args.c_compiler, gnu_atomics=args.gnu_atomics)
            result = translate(command, work, path, obj)
            result.update(component=component, language=language)
            report["results"].append(result)
            counts[path.suffix, result["status"]] += 1
            print(component, index, len(files), path.name, result["status"],
                  result["seconds"], flush=True)
        print(component, dict(counts), flush=True)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return int(any(r["status"] != "PASS" for r in report["results"]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True, help="llvm-project checkout")
    parser.add_argument("--build", type=Path, required=True, help="configured VS x64 LLVM build")
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--target", choices=(*TARGETS, "cl"), default=TARGETS[1])
    parser.add_argument("--standard", type=int, choices=(20, 23, 26), default=20)
    parser.add_argument("--opt", type=int, choices=(0, 2), default=0)
    parser.add_argument("--json", type=Path)
    parser.add_argument("--objects", type=Path, help="keep objects in this new directory")
    parser.add_argument("--windows-sdk", action="store_true",
                        help="use the active Windows SDK and cfcpp CRT descriptor headers")
    parser.add_argument("--c-compiler", choices=("cl",),
                        help="compile only .c units as C with cl /TC in an MSVC ABI build")
    parser.add_argument("--gnu-atomics", action="store_true",
                        help="select LLVM's GNU_ATOMICS implementation with cfcpp")
    args = parser.parse_args()
    if args.c_compiler and args.target != "x86_64-windows-msvc":
        parser.error("--c-compiler cl requires x86_64-windows-msvc")
    if args.gnu_atomics and args.target == "cl":
        parser.error("--gnu-atomics is a cfcpp profile")
    if args.target == "cl" and args.windows_sdk:
        parser.error("cl already uses the SDK from the Developer Shell")
    if args.target == "cl" and args.standard != 20:
        parser.error("the MSVC reference configuration uses /std:c++20")
    if args.objects:
        args.objects.mkdir()
        return run(args, args.objects.resolve())
    with TemporaryDirectory(prefix="cfcpp llvm objects ") as tmp:
        return run(args, Path(tmp))


if __name__ == "__main__":
    raise SystemExit(main())
