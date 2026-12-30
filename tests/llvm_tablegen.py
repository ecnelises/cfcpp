#!/usr/bin/env python3
"""Build the LLVM TableGen tools and compare generated files on Windows x64.

Use two complete sets of Support and Demangle objects from llvm_objects.py.
Load Release metadata from the configured Visual Studio projects. Never run
MSBuild commands from those projects or write to the LLVM source/build tree.
"""
import argparse
from copy import copy
from hashlib import sha256
import json
from pathlib import Path
import re
import time
from xml.etree import ElementTree

import llvm_bitcode
import llvm_clients
import llvm_inspect
import llvm_mc
from llvm_archive import Build, run, run_tool
from llvm_windows import LIMIT, capture, checksum, decode


MINIMAL = "llvm-min-tblgen"
FULL = "llvm-tblgen"
OPTIONS = "tools/llvm-cxxfilt/CxxfiltOptsTableGen.vcxproj"
TABLEGEN = "utils/TableGen/"
GENERATOR = re.compile(r"--?gen-[a-z0-9-]+")
FLAG = re.compile(
    r"-intrinsic-prefix=[a-z0-9]+|-asmwriternum=1|-omit-comments|-combiners=[A-Za-z0-9]+"
    r"|--specialize-decoders-per-bitwidth|-ignore-(non-decodable|fully-defined)-operands"
    r"|-instr-info-expand-mi-operand-info=0|--long-string-literals=0")
TOKEN = re.compile(r'(?:[^"\s]+|"[^"]*")+')


def local_path(value, base, *roots):
    path = (base / value).resolve(strict=True)
    if not any(path.is_relative_to(root) for root in roots):
        raise ValueError(f"unexpected TableGen input {path}")
    return path


def generation(args, project, line):
    # Only accept the restricted subset of switches used by these
    # generators. In particular no response files or extra output paths.
    if line.count('"') % 2:
        raise ValueError(f"unbalanced quotes in {project}")
    words = [word.replace('"', '') for word in TOKEN.findall(line)]
    if len(words) < 5 or words[-2] != "-o":
        raise ValueError(f"unexpected TableGen command in {project}")
    path = local_path(words[-3], project.parent, args.source)
    output = (project.parent / words[-1]).resolve().relative_to(args.build)
    if (path.suffix != ".td" or not path.is_file() or
            output.suffix not in (".inc", ".h", ".cpp")):
        raise ValueError(f"invalid TableGen paths in {project}")
    flags = []
    options = iter(words[1:-3])
    actions = 0
    for option in options:
        if option.startswith("-I"):
            directory = option[2:] or next(options, "")
            if not directory:
                raise ValueError(f"missing include path in {project}")
            root = local_path(directory, project.parent, args.build, args.source)
            if not root.is_dir():
                raise ValueError(f"expected an include directory in {project}")
            flags.append("-I" + root.as_posix())
        elif GENERATOR.fullmatch(option):
            actions += 1
            flags.append(option)
        elif FLAG.fullmatch(option):
            flags.append(option)
        else:
            raise ValueError(f"unexpected TableGen option {option} in {project}")
    if actions != 1:
        raise ValueError(f"expected one TableGen action in {project}")
    return output, [*flags, path.as_posix()]


def jobs(args, program):
    build = args.build
    if program == MINIMAL:
        projects = sorted((build / "include/llvm").rglob("*_gen.vcxproj"))
    else:
        projects = [build / OPTIONS]
        if args.all_tools:
            projects = sorted((build / "tools").glob("*/*TableGen.vcxproj"))
            projects.extend(sorted((build / "lib/ToolDrivers").glob("*/*TableGen.vcxproj")))
        for backend in args.backend:
            if not re.fullmatch("[A-Za-z0-9_]+", backend):
                raise ValueError(f"invalid LLVM backend {backend}")
            targets = sorted((build / "lib/Target" / backend).glob("*TableGen.vcxproj"))
            if not targets:
                raise ValueError(f"no TableGen projects for {backend}")
            projects.extend(targets)
    seen = set()
    for project in projects:
        project = local_path(project, build, build)
        count = 0
        tree = ElementTree.parse(project)
        for command in tree.findall(".//{*}CustomBuild/{*}Command"):
            if "'Release|x64'" not in command.get("Condition", ""):
                continue
            for line in (command.text or "").splitlines():
                first = TOKEN.match(line.lstrip())
                if not first or Path(first[0].replace('"', '')).name != program + ".exe":
                    continue
                output, flags = generation(args, project, line)
                if output in seen:
                    raise ValueError(f"duplicate TableGen output {output}")
                seen.add(output)
                count += 1
                yield project, output, flags
        if not count:
            raise ValueError(f"no Release x64 {program} job in {project}")
    if not seen:
        raise ValueError(f"no {program} generator projects found")


def check_generators(args, builds, report, program):
    schedule = list(jobs(args, program))
    if program == FULL and args.mc_x86:
        # An explicit --backend X86 always checks the entire backend.
        if "X86" not in args.backend:
            selected = copy(args)
            selected.backend = ["X86"]
            selected.all_tools = False
            schedule.extend(job for job in jobs(selected, program) if job[1] in llvm_mc.HEADERS)
        missing = llvm_mc.HEADERS.difference(output for _, output, _ in schedule)
        if missing:
            raise ValueError(f"missing X86 MC generators: {sorted(missing)}")
    for i, (project, output, flags) in enumerate(schedule, 1):
        row = {"project": str(project.relative_to(args.build)), "project_sha256": checksum(project),
               "program": program, "arguments": flags, "input_sha256": checksum(Path(flags[-1])),
               "output": output.as_posix(), "results": {}}
        report["generators"].append(row)
        for build in builds:
            dest = build.work / output
            dest.parent.mkdir(parents=True, exist_ok=True)
            command = [build.work / (program + ".exe"), *flags, "-o", dest]
            start = time.monotonic()
            p = capture(command, cwd=build.work, timeout=args.timeout, memory_mib=3712,
                        file_mib=160, output_bytes=LIMIT)
            if (p.returncode or max(len(p.stdout), len(p.stderr)) >= LIMIT
                    or not dest.is_file() or not dest.stat().st_size):
                raise RuntimeError(f"{build.target} {program} failed for {output}\n"
                                   + decode(p.stderr[:1600] + p.stdout[:400]))
            row["results"][build.target] = {
                "seconds": round(time.monotonic() - start, 3),
                "size": dest.stat().st_size, "sha256": checksum(dest),
                "stdout": sha256(p.stdout).hexdigest(), "stderr": sha256(p.stderr).hexdigest(),
                "parts": llvm_mc.additional_outputs(build.work, output)}
        first, second = row["results"].values()
        row["match"] = all(first[key] == second[key]
                           for key in ("size", "sha256", "stdout", "stderr", "parts"))
        print(program, i, "of", len(schedule), output, first["size"],
              "matched" if row["match"] else "DIFFERENT", flush=True)
    if any(not r["match"] for r in report["generators"]):
        raise ValueError(f"generated files differ for {program}")


def compare_tools(builds, report, program, cases):
    observations = report["clients"][program] = []
    for argv, data, expected in cases:
        a, b = [run_tool(build.work / (program + ".exe"), argv, data) for build in builds]
        status, out, err = a
        if a != b or status != expected or not (out or err):
            raise ValueError(f"{program} mismatch for {argv}: {status}, {b[0]}\n"
                             + decode(err[:400] + b[2][:400]))
        observations.append({"argv": argv, "input_sha256": sha256(data or b"").hexdigest(),
                             "status": status, "out": sha256(out).hexdigest(),
                             "err": sha256(err).hexdigest()})
    print(program, len(observations), "invocations matched", flush=True)


def exercise_tablegen(builds, report, program):
    record = b"class Base<int N> { int V = !add(N, 2); } def Answer : Base<40>;\n"
    compare_tools(builds, report, program, [
        (["--help"], None, 0),
        (["-print-records"], record, 0),
        (["-dump-json"], record, 0),
        (["-print-records"], b"def D; def D;\n", 1),
    ])


def check_tablegen(args, builds, report, program):
    exercise_tablegen(builds, report, program)
    check_generators(args, builds, report, program)


def compile_tablegen(build):
    lib = build.library("TableGen", build.compile_component("TableGen"))
    # Keep backend registration objects on the link line. A librarian
    # would drop translation units referenced only by static constructors.
    basic = build.compile_component(TABLEGEN + "Basic/obj.LLVMTableGenBasic.vcxproj")
    main = build.compile_component(TABLEGEN + MINIMAL + ".vcxproj")
    build.link(MINIMAL, [*main, *basic], libraries=[lib])
    return lib, basic


def compile_full(build, lib, basic):
    headers = [build.work / "include"]
    types = build.library("CodeGenTypes", build.compile_component("CodeGenTypes", prepend=headers))
    common = build.compile_component(TABLEGEN + "Common/obj.LLVMTableGenCommon.vcxproj",
                                     prepend=headers)
    main = build.compile_component(TABLEGEN + FULL + ".vcxproj", prepend=headers)
    build.link(FULL, [*main, *common, *basic], libraries=[types, lib])


def check_cxxfilt(builds, report):
    for build in builds:
        headers = [build.work / "include"]
        options = build.library("Option", build.compile_component("Option", prepend=headers))
        # Host.cpp calls the GNU header interface on x86-64, but only
        # includes it under __GNUC__ or __clang__. Supply that header
        # explicitly without advertising the identity of another compiler.
        extra = ["-include", "cpuid.h"] if build.driver else []
        objects = build.compile_component("TargetParser", prepend=headers, extra=extra)
        target = build.library("TargetParser", objects)
        tool = build.work / "tools/llvm-cxxfilt"
        # Opts.inc forwards __VA_ARGS__ to fixed-arity option macros.
        # cl's traditional preprocessor treats that expansion as one argument.
        flags = [] if build.driver else ["/Zc:preprocessor"]
        main = build.compile_component("llvm-cxxfilt", prepend=[tool, *headers], extra=flags)
        build.link("llvm-cxxfilt", main, libraries=[options, target])
    exercise_cxxfilt(builds, report)


def exercise_cxxfilt(builds, report):
    corpus = b"_Z3fooi plain _ZN3Box3getEv\n\n__Z4workv\n_ZN1AplEi, _ZN1AD1Ev\n"
    cases = [([flag], corpus, 0) for flag in
             ("--quote", "--types", "--strip-underscore", "--no-strip-underscore",
              "--no-params", "--format=gnu", "-p", "-t", "-n")]
    cases.extend([
        ([], corpus, 0), (["--help"], None, 0), (["--version"], None, 0),
        (["_Z3fooi", "_Z3fooPi", "plain"], None, 0),
        (["-t", "i", "Pi", "RKd"], None, 0),
        (["--bogus"], None, 1),
    ])
    compare_tools(builds, report, "llvm-cxxfilt", cases)


def check(args, work):
    if args.dump_tools:
        args.object_tools = True
    if args.ir_tools:
        args.bitcode = True
    if args.object_tools:
        # These clients consume portions of both prior link closures
        # and inspect the objects and mixed PE programs built by llvm-mc.
        args.all_tools = args.mc_x86 = args.bitcode = True
    if args.minimal and (args.all_tools or args.backend or args.mc_x86 or args.bitcode):
        raise ValueError("tool or backend generation requires the full TableGen executable")
    if not 0 < args.timeout <= 7200:
        raise ValueError("expect a generator timeout between 1 and 7200 seconds")
    mc_projects = llvm_mc.projects(args) if args.mc_x86 else None
    bitcode_projects = llvm_bitcode.projects(args) if args.bitcode else None
    inspection = llvm_inspect.projects(args) if args.object_tools else None
    clients = llvm_clients.projects(args) if args.dump_tools or args.ir_tools else {}
    support = llvm_inspect.support_inputs(args) if args.object_tools or clients else []
    builds = [Build(args, work, ref) for ref in (True, False)]
    manifests = [build.validate() for build in builds]
    report = {"builds": {build.target: build.info for build in builds},
              "generators": [], "clients": {}, "complete": False}
    try:
        for build, manifest in zip(builds, manifests):
            if support:
                manifest["Support"].extend(support)
                build.info["support_inputs"] = {str(p): checksum(p) for p in support}
            build.archive(manifest)
        registrations = [compile_tablegen(build) for build in builds]
        check_tablegen(args, builds, report, MINIMAL)
        if not args.minimal:
            for build, (lib, basic) in zip(builds, registrations):
                compile_full(build, lib, basic)
            check_tablegen(args, builds, report, FULL)
            check_cxxfilt(builds, report)
            if args.mc_x86:
                for build in builds:
                    llvm_mc.compile_tool(build, mc_projects)
                compare_tools(builds, report, llvm_mc.TOOL, llvm_mc.examples())
                llvm_mc.check_objects(builds, report)
            if args.bitcode:
                for build in builds:
                    llvm_bitcode.compile_tool(build, bitcode_projects)
                compare_tools(builds, report, llvm_bitcode.TOOL, [
                    (["--help"], None, 0), (["--version"], None, 0),
                    (["-o", "-"], b"bad bitcode", 1)])
                llvm_bitcode.check_files(args, builds, report)
            if args.object_tools:
                for build in builds:
                    llvm_inspect.compile_tools(build, inspection)
                llvm_inspect.check_files(args, builds, report)
            if clients:
                for build in builds:
                    llvm_clients.compile_tools(build, clients)
                if args.dump_tools:
                    llvm_clients.check_dump(args, builds, report)
                if args.ir_tools:
                    llvm_clients.check_ir(args, builds, report)
        report["complete"] = True
    finally:
        if args.json:
            args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--minimal", action="store_true",
                        help="stop after llvm-min-tblgen and the generated LLVM headers")
    parser.add_argument("--all-tools", action="store_true", help="generate all LLVM option tables")
    parser.add_argument("--backend", action="append", default=[], metavar="NAME",
                        help="also run a configured target's generators, e.g. X86 (repeatable)")
    parser.add_argument("--mc-x86", action="store_true",
                        help="build and exercise llvm-mc from an X86-only configuration")
    parser.add_argument("--bitcode", action="store_true",
                        help="build llvm-dis and compare the upstream Bitcode fixtures")
    parser.add_argument("--object-tools", action="store_true",
                        help="also build llvm-size, llvm-strings, llvm-rc and llvm-readobj "
                             "(implies --all-tools --mc-x86 --bitcode)")
    parser.add_argument("--dump-tools", action="store_true",
                        help="build llvm-nm, llvm-objdump and llvm-symbolizer "
                             "(implies --object-tools, requires LLVM_ENABLE_DIA_SDK=OFF)")
    parser.add_argument("--ir-tools", action="store_true",
                        help="build llvm-as, llvm-cat, llvm-bcanalyzer, llvm-profdata and "
                             "llvm-cxxmap (implies --bitcode, requires LLVM_ENABLE_DIA_SDK=OFF)")
    parser.add_argument("--compile-jobs", type=int, default=1, choices=range(1, 5),
                        help="concurrent C++ compiler jobs per component (default 1)")
    parser.add_argument("--timeout", type=int, default=1200, help="seconds per generator")
    run(parser, check)
