#!/usr/bin/env python3
"""Pack explicit project files for cfcpp --request. Paths are relative to the current directory."""
import argparse
import json
from pathlib import Path
import sys


ROOT = Path(__file__).resolve().parents[1]
MAX_BYTES = 8 << 20


def relative(name):
    path = Path(name)
    if path.is_absolute() or ".." in path.parts:
        raise ValueError(f"expected a project-relative path, got {name!r}")
    return path.as_posix()


def stdlib_paths():
    yield "lib/drafts.json"
    for directory in ("lib/c++/include", "lib/runtime/include"):
        for path in sorted((ROOT / directory).rglob("*")):
            if path.is_file():
                yield path.relative_to(ROOT).as_posix()


def snapshot(options):
    files = {}
    total = 0

    def add(base, name):
        nonlocal total
        path = (base / name).resolve(strict=True)
        if not path.is_relative_to(base) or not path.is_file():
            raise ValueError(f"expected a regular file within the project, got {name!r}")
        if name in files:
            raise ValueError(f"duplicate project file {name!r}")
        with path.open("rb") as stream:
            data = stream.read(MAX_BYTES - total + 1)
        total += len(data)
        if total > MAX_BYTES or len(files) >= 4096:
            raise ValueError("input exceeds the protocol budget")
        try:
            files[name] = {"path": name, "utf8": data.decode("utf-8")}
        except UnicodeDecodeError:
            files[name] = {"path": name, "hex": data.hex()}

    roots = [relative(name) for name in options.roots]
    for name in roots + [relative(name) for name in options.file]:
        add(Path.cwd(), name)
    project = {"roots": roots, "include": [relative(s) for s in options.include],
               "module_paths": [relative(s) for s in options.module_path]}
    for name in ("system_include", "after_include"):
        paths = getattr(options, name)
        if paths:
            project[name] = [relative(s) for s in paths]
    if options.stdlib:
        project["resources"] = "lib"
        for name in stdlib_paths():
            add(ROOT, name)
    project["files"] = [files[key] for key in sorted(files)]
    observations = ["lifetime"] if options.trace_lifetime else []
    if options.trace_specializations:
        observations.append("specializations")
    if options.trace_semantics:
        observations.append("semantics")
    profile = {"edition": options.std}
    if options.defect_policy:
        profile["defect_policy"] = options.defect_policy
    if options.proposal:
        profile["proposals"] = options.proposal
    if options.resolution:
        profile["resolutions"] = options.resolution
    request = {"schema": "cfcpp.request/1", "operation": "check" if options.check else "run",
               "project": project, "profile": profile, "observe": observations}
    if options.record_choices:
        request["analysis"] = {"mode": "record"}
    elif options.explore is not None:
        request["analysis"] = {"mode": "explore", "max_paths": options.explore}
    elif options.replay_choices:
        with options.replay_choices.open("rb") as stream:
            data = stream.read(MAX_BYTES + 1)
        if len(data) > MAX_BYTES:
            raise ValueError("replay choices exceed 8 MiB")
        decisions = json.loads(data)
        if not isinstance(decisions, list):
            raise ValueError("expected an array of replay choices")
        request["analysis"] = {"mode": "replay", "choices": decisions}
    if "analysis" in request:
        if options.check:
            raise ValueError("analysis requires execution")
        if options.thread_schedules:
            request["analysis"]["model"] = "thread-schedules/1"
        elif options.implicit_objects:
            request["analysis"]["model"] = "implicit-objects/1"
        if options.quantum is not None:
            if not options.thread_schedules:
                raise ValueError("--quantum requires --thread-schedules")
            request["analysis"]["quantum"] = options.quantum
        if options.max_choices is not None:
            request["analysis"]["max_choices"] = options.max_choices
    elif (options.max_choices is not None or options.thread_schedules
          or options.implicit_objects or options.quantum is not None):
        raise ValueError("choose --record-choices, --replay-choices or --explore for analysis")
    return request


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("roots", nargs="+", help="translation units in compilation order")
    parser.add_argument("--file", action="append", default=[], help="add a header, module image or binary")
    parser.add_argument("-I", dest="include", action="append", default=[], help="header search path")
    parser.add_argument("-isystem", dest="system_include", action="append", default=[],
                        help="system headers before target resources")
    parser.add_argument("-idirafter", dest="after_include", action="append", default=[],
                        help="system headers after target resources")
    parser.add_argument("--module-path", action="append", default=[], help="module image search path")
    parser.add_argument("--stdlib", action="store_true", help="include cfcpp target headers and drafts")
    parser.add_argument("--std", choices=["c++20", "c++23", "c++26", "future"], default="c++23")
    parser.add_argument("--proposal", action="append", help="explicit paper revision for the future dialect")
    parser.add_argument("--defect-policy", choices=("implementation", "as-written"),
                        help="use supported draft wording for defects such as CWG 1953")
    parser.add_argument("--resolution", action="append", help="dated issue resolution for the future dialect")
    parser.add_argument("--trace-specializations", action="store_true")
    parser.add_argument("--trace-semantics", action="store_true")
    analysis = parser.add_mutually_exclusive_group()
    analysis.add_argument("--record-choices", action="store_true", help="record execution choices")
    model = parser.add_mutually_exclusive_group()
    model.add_argument("--thread-schedules", action="store_true",
                       help="analyze runnable threads and conflicting memory accesses")
    model.add_argument("--implicit-objects", action="store_true",
                       help="try candidate element lifetimes when activating a union array")
    parser.add_argument("--quantum", type=int, choices=range(1, 4097), metavar="N",
                        help="VM instructions per thread time slice (default 256)")
    analysis.add_argument("--explore", type=int, choices=range(1, 17), metavar="PATHS",
                          help="explore up to 16 execution paths")
    analysis.add_argument("--replay-choices", type=Path, metavar="FILE",
                          help="replay the JSON choices array of one recorded path")
    parser.add_argument("--max-choices", type=int, choices=range(1, 65), metavar="N",
                        help="record up to 64 choices per path")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--trace-lifetime", action="store_true")
    try:
        request = snapshot(parser.parse_args())
        data = (json.dumps(request, ensure_ascii=False, separators=(",", ":")) + "\n").encode()
        if len(data) > MAX_BYTES:
            raise ValueError("encoded request exceeds 8 MiB")
    except (ValueError, OSError) as error:
        parser.error(str(error))
    sys.stdout.buffer.write(data)


if __name__ == "__main__":
    main()
