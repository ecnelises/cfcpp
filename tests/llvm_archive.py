#!/usr/bin/env python3
"""Link LLVM static libraries, clients and llvm-undname on Windows x64.

Both object directories must come from llvm_objects.py. Check the exact
project schedule before giving either librarian its inputs. Only the five
direct C sources in the current LLVM tree use cl in the cfcpp build.
The optional object readers also need LLVM's C and MASM object library.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from contextlib import chdir
from hashlib import sha256
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory
from xml.etree import ElementTree

from llvm_objects import amd64_object, cl_identity, object_command, project, sdk_flags
from llvm_program import PROFILES
from llvm_windows import HERE, LIMIT, TARGETS, capture, checksum, invoke, lines


SYSTEM_LIBS = [name + ".lib" for name in (
    "advapi32", "shell32", "ole32", "uuid", "user32", "psapi",
    "version", "ws2_32", "ntdll", "dbghelp", "kernel32")]


def tool_libraries(args, tool, libraries, *, reuse=(), generated=()):
    """Validate all direct dependencies before reusing an archive."""
    path, _, _, _ = project(args.source, args.build, tool)
    files = {}
    tables = set(generated)
    for item in ElementTree.parse(path).findall(".//{*}ProjectReference[@Include]"):
        ref = (path.parent / item.attrib["Include"]).resolve(strict=True)
        relative = ref.relative_to(args.build).as_posix()
        if relative in tables:
            tables.remove(relative)
            continue
        if relative == "ZERO_CHECK.vcxproj":
            continue
        if (ref.suffix != ".vcxproj" or not ref.stem.startswith("LLVM")
                or ref.stem[4:] in files):
            raise ValueError(f"unexpected {tool} dependency {ref}")
        files[ref.stem[4:]] = relative
    if tables:
        raise ValueError(f"missing {tool} generator projects: {sorted(tables)}")
    required = {"Demangle", "Support", *reuse, *libraries}
    if files.keys() != required:
        raise ValueError(f"unexpected {tool} dependencies: "
                         f"{sorted(required.symmetric_difference(files))}")
    for name in ("Demangle", "Support", *reuse):
        if files[name] != f"lib/{name}/LLVM{name}.vcxproj":
            raise ValueError(f"unexpected reused project {files[name]}")
    return files


class Build:
    def __init__(self, args, work, reference):
        self.source, self.build = args.source, args.build
        self.target = "cl" if reference else TARGETS[1]
        self.work = work / self.target
        self.objects = args.reference_objects if reference else args.objects
        report = args.reference_report if reference else args.report
        self.report = json.loads(report.read_bytes())
        self.year = self.report["year"]
        self.opt = self.report["opt"]
        self.driver = None if reference else (args.bin / "cfcpp.exe").resolve(strict=True)
        self.sdk = [] if reference else sdk_flags(self.target)
        self.gnu = not reference
        self.c_compiler = None if reference else "cl"
        self.info = {"report": checksum(report), "year": self.year, "opt": self.opt,
                     "archives": {}, "executables": {}}
        self.libraries = []
        self.jobs = getattr(args, "compile_jobs", 1)

    def command(self, includes, macros, path, obj, extra=()):
        argv, language = object_command(
            self.driver, self.target, self.year, self.opt, includes, macros, self.sdk,
            path, obj, c_compiler=self.c_compiler, gnu_atomics=self.gnu)
        return [argv[0], *extra, *argv[1:]], language

    def validate(self):
        report = self.report
        if (report["target"] != self.target or report["sdk_flags"] != self.sdk
                or report["gnu_atomics"] != self.gnu or report["cl"] != cl_identity()
                or report["c_compiler"] != self.c_compiler
                or report["config"] != checksum(self.build / "include/llvm/Config/llvm-config.h")
                or self.year not in (20, 23, 26) or self.opt not in (0, 2)):
            raise ValueError(f"{self.target} configuration differs from the requested profile")
        if self.driver:
            if report["compiler"] != checksum(self.driver):
                raise ValueError("different cfcpp executable")
        elif self.year != 20 or self.opt != 0:
            raise ValueError("expected cl /std:c++20 /Od as the independent reference")
        rows = iter(report["results"])
        archives = {}
        for component in ("Demangle", "Support"):
            proj, includes, macros, sources = project(self.source, self.build, component)
            if checksum(proj) != report["projects"][component]:
                raise ValueError(f"different {component} project file")
            objects = []
            for i, path in enumerate(sources, 1):
                row = next(rows, None)
                obj = self.objects / f"{component}-{i}-{path.name}.obj"
                command, language = self.command(includes, macros, path, obj)
                if (not row or row["status"] != "PASS" or row["exit"] != 0
                        or row["component"] != component or row["source"] != str(path)
                        or row["language"] != language or row["arguments"] != command
                        or row["sha256"] != checksum(path) or not amd64_object(obj)
                        or row["object_sha256"] != checksum(obj)):
                    raise ValueError(f"{self.target} object mismatch for {path}")
                objects.append(obj)
            archives[component] = objects
        if next(rows, None) is not None:
            raise ValueError(f"unexpected {self.target} object")
        return archives

    def library(self, component, objects):
        library = self.work / f"LLVM{component}.lib"
        invoke(self.work, ["lib", "/nologo", "/out:" + str(library), *objects])
        self.info["archives"][component] = {"objects": len(objects), "sha256": checksum(library)}
        print(self.target, component, len(objects), "objects", flush=True)
        return library

    def existing_library(self, name):
        library = self.work / f"LLVM{name}.lib"
        if checksum(library) != self.info["archives"][name]["sha256"]:
            raise ValueError(f"changed LLVM library {library}")
        return library

    def archive(self, archives):
        self.work.mkdir()
        for component, objects in archives.items():
            self.libraries.append(self.library(component, objects))

    def compile_unit(self, name, includes, macros, source, extra=(), **budget):
        obj = self.work / (name + ".obj")
        command, _ = self.command(includes, macros, source, obj, extra)
        invoke(self.work, command, **budget)
        if not amd64_object(obj):
            raise ValueError(f"invalid AMD64 object for {source}")
        self.info.setdefault("compiled", {})[name] = {
            "source": checksum(source), "object": checksum(obj), "arguments": command}
        return obj

    def compile_component(self, component, *, prepend=(), extra=(), **budget):
        proj, includes, macros, sources = project(self.source, self.build, component)
        self.info.setdefault("projects", {})[component] = checksum(proj)
        paths = [*prepend, *includes]

        def compile_one(item):
            i, path = item
            return self.compile_unit(f"{proj.stem}-{i}", paths, macros, path, extra, **budget)

        tasks = enumerate(sources, 1)
        if self.jobs == 1 or len(sources) == 1:
            return list(map(compile_one, tasks))
        # The process budget applies to each compiler individually. Wait
        # for a whole component before archiving, preserving project order.
        # The generated X86 instruction tables need a larger memory job.
        workers = 1 if budget.get("memory_mib", 0) > 4096 else self.jobs
        with ThreadPoolExecutor(max_workers=workers) as pool:
            jobs = [pool.submit(compile_one, task) for task in tasks]
            try:
                return [job.result() for job in jobs]
            finally:
                for job in jobs:
                    job.cancel()

    def component_library(self, name, path, **options):
        # Several tools share an archive. Reuse it only if both the
        # providing project and the library still match this build.
        if name in self.info["archives"]:
            if self.info["projects"].get(path) != checksum(self.build / path):
                raise ValueError(f"changed LLVM project {path}")
            return self.existing_library(name)
        return self.library(name, self.compile_component(path, **options))

    def program(self, name, source=None, *, component=None, libraries=()):
        component = component or ("Support" if source else name)
        proj, includes, macros, inputs = project(self.source, self.build, component)
        self.info.setdefault("projects", {})[component] = checksum(proj)
        if source is None:
            if len(inputs) != 1 or inputs[0].name != name + ".cpp":
                raise ValueError(f"unexpected sources for {name}")
            source = inputs[0]
        obj = self.compile_unit(name, includes, macros, source)
        exe = self.link(name, [obj], libraries=libraries)
        self.info["executables"][name].update(source=checksum(source), object=checksum(obj))
        return exe

    def link(self, name, objects, *, libraries=()):
        exe = self.work / (name + ".exe")
        libs = [*libraries, *reversed(self.libraries), *SYSTEM_LIBS]
        if self.driver:
            link = [self.driver, "--target=" + self.target, *objects, *libs, "-o", exe]
        else:
            link = ["cl", "/nologo", "/MD", *objects, *libs, "/Fe" + str(exe)]
        invoke(self.work, link)
        self.info["executables"][name] = {"objects": [p.name for p in objects],
                                          "executable": checksum(exe)}
        return exe


def run_tool(exe, arguments, data, merge_stderr=False):
    # Give both tools the same argv[0], including in their diagnostics.
    with chdir(exe.parent):
        p = capture([".\\" + exe.name, *arguments], cwd=exe.parent, data=data, timeout=90,
                    memory_mib=2048, file_mib=64, output_bytes=LIMIT, merge_stderr=merge_stderr)
    if p.returncode not in (0, 1) or max(len(p.stdout), len(p.stderr)) >= LIMIT:
        raise RuntimeError(f"{exe} {arguments} failed or exceeded the output limit")
    return p.returncode, p.stdout, p.stderr


def exercise_tool(args, builds):
    names = [line.strip() for path in sorted((args.source / "llvm/test/Demangle").glob("*.test"))
             for line in path.read_bytes().splitlines() if line.strip().startswith(b"?")]
    if not names:
        raise ValueError("missing LLVM Microsoft demangler inputs")
    corpus = b"\n".join(names) + b"\n"
    tools = [build.program("llvm-undname") for build in builds]
    for exe in tools:
        (exe.parent / "name.bin").write_bytes(b"?f@@YAHH@Z")
    modes = ("no-access-specifier", "no-calling-convention", "no-return-type",
             "no-member-type", "no-variable-type", "warn-trailing")
    cases = [([], corpus, None)]
    cases.extend((["--" + mode], corpus, None) for mode in modes)
    cases.extend([
        ([], b"\n# comment\r\n; comment\n   ?f@@YAHH@Z \n?x@@3HA\n", 0),
        (["--version"], None, 0), (["--help"], None, 0), (["--help-hidden"], None, 0),
        (["--raw-file=name.bin"], None, 0), (["--raw-file=missing.bin"], None, 1),
        (["--raw-file=-"], b"?x@@3HA", 0), (["--bogus"], None, 1),
        (["?f@@YAHH@Z", "invalid", "?x@@3HA"], None, 1),
    ])
    observations = []
    for argv, data, expected in cases:
        a, b = [run_tool(exe, argv, data) for exe in tools]
        code, out, err = a
        if a != b or (expected is not None and code != expected):
            raise ValueError(f"llvm-undname mismatch for {argv}: "
                             f"{a[0]} vs {b[0]}, {a[1][:100]!r} vs {b[1][:100]!r}, "
                             f"{a[2][:200]!r} vs {b[2][:200]!r}")
        if not (out or err) or (data is corpus and len(lines(out)) < len(names)):
            raise ValueError(f"incomplete llvm-undname output for {argv}")
        observations.append({"arguments": argv, "exit": code, "stdin": sha256(data or b"").hexdigest(),
                             "stdout": sha256(out).hexdigest(), "stderr": sha256(err).hexdigest()})
    print("llvm-undname", len(names), "inputs in", len(modes) + 1, "modes,",
          len(cases), "invocations matched", flush=True)
    return {"symbols": len(names), "unique": len(set(names)), "modes": len(modes) + 1,
            "matches": observations}


def check_directives(source):
    """Parse the small input/option/redirect language used by Demangle.

    RUN lines are data. Never pass them to a shell or execute a program
    specified by a test file. Unknown pipelines must fail this profile.
    """
    for path in sorted((source / "llvm/test/Demangle").glob("*.test")):
        for number, line in enumerate(path.read_bytes().splitlines(), 1):
            if b"RUN:" not in line or b"llvm-undname" not in line:
                continue
            text = line.split(b"RUN:", 1)[1].strip().decode("ascii")
            m = re.fullmatch(r"(not )?llvm-undname((?: --?[a-z-]+)*)( 2>&1)? < %s"
                             r"( 2>&1)? \| FileCheck %s( --check-prefix=[-A-Z0-9_]+)?", text)
            if not m:
                raise ValueError(f"unrecognized command in {path}:{number}: {text}")
            yield (path, number, int(bool(m[1])), m[2].split(), bool(m[3] or m[4]),
                   (m[5] or "").split())


def exercise_filecheck(args, builds):
    checks = []
    for build in builds:
        lib = build.library("FileCheck", build.compile_component("FileCheck"))
        checks.append(build.program("FileCheck", component="utils/FileCheck", libraries=[lib]))
    return check_filecheck(args, checks)


def check_filecheck(args, checks):
    records = []
    files = set()
    for path, number, status, flags, merge, prefix in check_directives(args.source):
        files.add(path)
        data = path.read_bytes()
        pairs = []
        for checker in checks:
            invocation = run_tool(checker.with_name("llvm-undname.exe"), flags, data, merge)
            if invocation[0] != status or not invocation[1]:
                raise ValueError(f"{checker.parent} unexpected llvm-undname result at {path}:{number}")
            result = run_tool(checker, [str(path), *prefix], invocation[1])
            if result[0] != 0:
                raise ValueError(f"{checker} failed {path}:{number}: {result[2][:1000]!r}")
            pairs.append((invocation, result))
        if pairs[0] != pairs[1]:
            raise ValueError(f"pipeline output differs at {path}:{number}")
        records.append({"file": path.name, "line": number, "sha256": sha256(data).hexdigest(),
                        "exit": status, "stream": sha256(pairs[0][0][1]).hexdigest()})
    if not records:
        raise ValueError("no upstream FileCheck directives")
    # Verify rejection as well, without modifying any LLVM input.
    check = args.source / "llvm/test/Demangle/ms-basic.test"
    for checker in checks:
        code, _, err = run_tool(checker, [str(check)], b"mismatched line\n")
        if code != 1 or b"CHECK" not in err:
            raise ValueError(f"{checker} did not diagnose the mismatched input")
    print("FileCheck", len(records), "directives in", len(files), "files matched,",
          "negative check passed", flush=True)
    return {"files": len(files), "directives": records, "negative": True}


def check(args, work):
    builds = [Build(args, work, reference) for reference in (True, False)]
    manifests = [build.validate() for build in builds]
    for build, manifest in zip(builds, manifests):
        build.archive(manifest)
    report = {"builds": {build.target: build.info for build in builds}, "clients": {}}
    clients = [(name, source, count) for name, (source, count, _) in PROFILES.items()]
    clients.append(("archive", HERE / "llvm-archive.cpp", 256))
    for name, source, count in clients:
        outputs = [invoke(build.work, [build.program(name, source)]) for build in builds]
        if len(lines(outputs[0])) != count or outputs[0] != outputs[1]:
            raise ValueError(f"{name} output differs or is incomplete")
        print(name, count, "rows,", len(outputs[0]), "bytes matched", flush=True)
        report["clients"][name] = {"rows": count, "bytes": len(outputs[0]),
                                   "sha256": sha256(outputs[0]).hexdigest()}
    report["llvm-undname"] = exercise_tool(args, builds)
    report["FileCheck"] = exercise_filecheck(args, builds)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")


def run(parser, check):
    for name in ("source", "build", "objects", "report", "reference-objects", "reference-report"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--bin", type=Path, default=Path("build-win/bin"))
    parser.add_argument("--json", type=Path)
    parser.add_argument("--output", type=Path, help="keep archives and programs in a new directory")
    args = parser.parse_args()
    for name in ("source", "build", "objects", "report", "reference_objects", "reference_report"):
        setattr(args, name, getattr(args, name).resolve(strict=True))
    if args.output:
        args.output.mkdir()
        check(args, args.output.resolve())
    else:
        with TemporaryDirectory(prefix="LLVM archives ") as tmp:
            check(args, Path(tmp))


if __name__ == "__main__":
    run(argparse.ArgumentParser(description=__doc__), check)
