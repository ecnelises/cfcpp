#!/usr/bin/env python3
"""Traceable, black-box checks for the installed cfcpp binaries."""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import asdict, replace
from functools import partial
import hashlib
from itertools import chain, groupby
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET

from runner import edg, limits, msvc
from runner.parallel import bounded_map
from runner.execute import Invocation, Translation, Verdict, outcome, run_one
from runner.snapshot import snapshot, verify_snapshot
from runner.plan import (BASE, DRAFTS, PROFILES, VM_MODES, YEARS, load_cases,
                         load_gaps, require)

STATUSES = ("PASS", "FAIL", "ERROR", "XFAIL", "XPASS", "SKIP")
BAD = {"FAIL", "ERROR", "XPASS"}


def write(path, chunks):
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_suffix(path.suffix + ".tmp")
    with temp.open("w", encoding="utf-8") as stream:
        stream.writelines(chunks)
    temp.replace(path)


def junit(report):
    counts = report["counts"]
    yield (f'<testsuite name="cfcpp" tests="{sum(counts.values())}" '
           f'failures="{counts["FAIL"] + counts["XPASS"]}" errors="{counts["ERROR"]}" '
           f'skipped="{counts["SKIP"] + counts["XFAIL"]}">\n')
    for r in report["results"]:
        node = ET.Element("testcase", name=r["id"], classname=r["configuration"])
        props = ET.SubElement(node, "properties")
        for label, clause in r["clauses"].items():
            ET.SubElement(props, "property", name=label, value=clause["url"])
        status = r["status"]
        if status != "PASS":
            tag = ("error" if status == "ERROR" else "failure" if status in BAD else "skipped")
            detail = ET.SubElement(node, tag, type=status, message=r["phase"])
            detail.text = re.sub(r"[\x00-\x08\x0b\x0c\x0e-\x1f]", "?", r["detail"])
        ET.indent(node, level=1)
        yield "  " + ET.tostring(node, encoding="unicode") + "\n"
    yield "</testsuite>\n"


def counts(items):
    c = Counter(r["status"] for r in items)
    return {s: c[s] for s in STATUSES}


def report_row(job, verdict, lookup):
    case = job.case
    draft = DRAFTS[case.year]
    refs = {s: {"number": lookup[case.year][s],
                "url": f"https://timsong-cpp.github.io/cppwp/{draft}/{s}"} for s in case.clauses}
    suffix = f".O{job.level}" if job.level is not None else ""
    role = "reference" if job.reference else "cfcpp"
    return {"configuration": f"{role}.{job.standard}.{job.target}{suffix}", "role": role,
            "id": case.id, "source": "cases/" + case.id + ".cpp",
            "source_sha256": case.sha256, "unit_sha256": dict(case.units),
            "draft": draft, "standard": job.standard,
            "mode": case.mode, "purpose": case.purpose, "clauses": refs, "hosted": case.hosted,
            "target": job.target, "optimization": job.level,
            "reference_requires": dict(case.reference_requires),
            **({"profile": case.profile, "profile_description": PROFILES[case.profile]}
               if case.profile else {}),
            **({"stdin_hex": case.input_bytes.hex()} if case.input_bytes else {}),
            "expect": {"code": case.code, "line": case.line, "column": case.column,
                       **({"behavior": "ill-formed-no-diagnostic-required"} if case.ifndr else {}),
                       **({"call_line": case.call_line, "reference_line": case.reference_line}
                          if case.call_line else {})} if case.code
            else {"result": case.result, "stdout": case.stdout, "stderr": case.stderr}
            if case.mode == "run" and not job.translation_only else {"translation": "accepted"},
            **{key: value for key, value in asdict(verdict).items() if value is not None}}


def reference_mode(year, features):
    value = features.get("__cplusplus", 0)
    if value >= {20: 202002, 23: 202302, 26: 202603}[year]:
        return "advertised"
    if year == 26 and value > 202302:
        return "draft"
    return "unavailable"


def reference_skip(case, features, allow_draft=False):
    if case.ifndr:
        return "cross-unit ODR check, no diagnostic required"
    if case.code == "E.odr.layout":
        return "implementation-defined cross-unit layout check"
    mode = reference_mode(case.year, features)
    if mode == "unavailable" or (mode == "draft" and not allow_draft):
        return "compiler does not advertise the selected edition"
    for key, minimum in case.reference_requires:
        if features.get(key, 0) < minimum:
            value = features.get(key, "absent")
            return f"reference library requires {key} >= {minimum} (observed {value})"
    return ""


def probe_reference(exe, flags, required, kind="gnu", years=YEARS, standards=None):
    available = {}
    # Expand feature macros through the reference preprocessor. A library may
    # define them in terms of another macro. No cfcpp invocation is gated.
    source = "#if __has_include(<version>)\n#include <version>\n#endif\n"
    for name in sorted({"__cplusplus", "_LIBCPP_VERSION", "__GLIBCXX__", "_GLIBCXX_RELEASE",
                        "__GLIBC__", "__GLIBC_MINOR__", "__clang_major__", "__GNUC__",
                        "__x86_64__", "__aarch64__", "__linux__", "__APPLE__", "_WIN32",
                        "_MSC_VER", "_MSVC_LANG", "_MSVC_STL_VERSION", "_M_X64", "_M_ARM64",
                        "__SIZEOF_POINTER__", "__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__", *required}):
        source += f'#ifdef {name}\nCFCPP_PROBE "{name}" {name}\n#endif\n'
    if kind in ("edg", "edg-run"):
        return edg.probe(exe, flags, source, years)
    if kind == "msvc":
        return msvc.probe(exe, flags, source, years, {} if standards is None else standards)
    for year in years:
        p = limits.capture([exe, *flags, f"-std=c++{year}", "-x", "c++", "-E", "-P", "-"],
                           data=source.encode())
        values = re.findall(rb'^CFCPP_PROBE "(\w+)"\s+(\d+)[Ll]?\s*$', p.stdout, re.MULTILINE)
        available[year] = {k.decode(): int(v) for k, v in values} if not p.returncode else {}
    return available


def runtime_roots(options, targets, host):
    result = {}
    for value in options:
        target, sep, raw = value.partition("=")
        require(sep and raw and target in targets and target.endswith("-linux") and target != host,
                f"expected a selected cross Linux target and sysroot: {value}")
        require(target not in result, "duplicate sysroot for " + target)
        path = Path(raw).resolve()
        require(path.is_dir(), "sysroot directory unavailable: " + raw)
        result[target] = path
    return result


def schedule(cases, host, targets, levels, oracle, roots=None, future=False, reference_args=(),
             reference_kind="gnu", reference_only=False):
    require(not (oracle and future), "reference tests are limited to standard modes")
    # cfcpp's native default on Windows uses the GNU ABI. An x64 cl
    # reference job uses the Microsoft ABI regardless of that default.
    reference_target = ("x86_64-windows-msvc" if reference_kind == "msvc"
                        and host == "x86_64-windows-gnu" else host)
    for case in cases:
        require(not future or case.year == 26, "future needs C++26 baseline cases")
        for target in (() if reference_only else targets):
            if case.mode in VM_MODES and target != "vm":
                continue
            for level in levels if case.mode in (VM_MODES | {"run"}) else (None,):
                root = (roots or {}).get(target) if case.hosted else None
                yield Invocation(case, target, level, sysroot=root, future=future)
        if oracle and case.mode not in VM_MODES:
            level = 0 if case.mode == "run" and reference_kind in ("gnu", "msvc") else None
            yield Invocation(case, reference_target, level, oracle, reference_kind=reference_kind,
                             reference_args=tuple(reference_args))


def sweeps(plan, repeat_front):
    if repeat_front:
        for job in plan:
            yield (job,)
        return
    for _, jobs in groupby(plan, lambda job: replace(job, level=None)):
        yield tuple(jobs)


def progress(rows, interval, total, stream):
    if not interval:
        yield from rows
        return
    totals = dict.fromkeys(STATUSES, 0)

    def emit(completed, **fields):
        print(json.dumps({"format": "cfcpp.progress/1", "completed": completed,
                          "total": total, "counts": totals, **fields}), file=stream, flush=True)

    emit(0)
    for index, row in enumerate(rows, 1):
        totals[row["status"]] += 1
        if index % interval == 0 or index == total or row["status"] in BAD:
            emit(index, id=row["id"], configuration=row["configuration"], status=row["status"])
        yield row


def worker_count(requested, reference_kind):
    if not reference_kind:
        return requested or 4
    # POSIX probes use preexec_fn and signal handlers on the main thread.
    # MSVC on Windows uses one job object per invocation. Parallelism is
    # opt-in, so existing reference runs retain their serial resource use.
    if os.name == "nt" and reference_kind == "msvc":
        return requested or 1
    return 1


def arguments():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=BASE.parents[1] / "build/bin")
    parser.add_argument("--targets", default="vm,host", help="comma-separated targets or all")
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--standards", default="20,23,26")
    modes.add_argument("--future", action="store_true",
                       help="run only the experimental mode on C++26 baseline cases")
    parser.add_argument("--levels", default="0,2", help="comma-separated optimization levels")
    parser.add_argument("--repeat-front", action="store_true",
                        help="independently compile source for each optimization level")
    parser.add_argument("--filter", default="", help="regular expression on case identifiers")
    parser.add_argument("-j", "--jobs", type=int,
                        help="workers for cfcpp (default 4) or MSVC on Windows (default 1)")
    parser.add_argument("--timeout", type=int, default=20)
    parser.add_argument("--progress", type=int, default=0, metavar="N",
                        help="write a JSON progress record to stderr every N observations")
    parser.add_argument("--sysroot", action="append", default=[], metavar="TARGET=DIR",
                        help="use this libc sysroot and QEMU prefix for a hosted Linux cross target")
    parser.add_argument("--reference", help="path or name of GCC, Clang, MSVC cl, EDG cpfe or EDG eccp")
    parser.add_argument("--reference-kind", choices=("gnu", "msvc", "edg", "edg-run"),
                        help="GCC/Clang, MSVC, EDG translation only, or EDG with runtime checks")
    parser.add_argument("--reference-draft", action="store_true",
                        help="also compare provisional C++26 modes newer than C++23")
    parser.add_argument("--reference-only", action="store_true",
                        help="run only the reference side of a test plan")
    parser.add_argument("--reference-arg", action="append", default=[],
                        help="additional reference compiler argument (e.g. --reference-arg=-stdlib=libc++)")
    parser.add_argument("--json", type=Path)
    parser.add_argument("--junit", type=Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--strict", action="store_true", help="fail on known gaps or skipped runs")
    return parser


def main():
    args = arguments().parse_args()
    require("x86_64-windows" not in args.targets.split(","),
            "ambiguous target x86_64-windows, choose x86_64-windows-gnu or x86_64-windows-msvc")
    require(args.reference or not args.reference_arg, "--reference-arg requires --reference")
    require(args.reference or not (args.reference_kind or args.reference_only or args.reference_draft),
            "reference options require --reference")
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    require(not (args.reference and args.future), "reference tests are limited to standard modes")
    years = [26] if args.future else [int(s) for s in args.standards.split(",")]
    levels = [int(s) for s in args.levels.split(",")]
    require(set(years) <= set(YEARS) and len(set(years)) == len(years), "invalid standards")
    require(set(levels) <= {0, 1, 2, 3} and len(set(levels)) == len(levels), "invalid levels")
    require((args.jobs is None or 1 <= args.jobs <= 64) and args.timeout > 0,
            "invalid job count or timeout")
    require(args.progress >= 0, "invalid progress interval")
    ids = re.compile(args.filter)
    cases = [c for c in cases if c.year in years and ids.search(c.id)]
    require(cases, "no matching cases")
    if args.list:
        for case in cases:
            print(case.id, DRAFTS[case.year], case.mode, *case.clauses)
        return 0

    with TemporaryDirectory(prefix="cfcpp-snapshot-") as work:
        binary, frozen, hashes = snapshot(args.bin.resolve(), cases, Path(work))
        return execute(args, frozen, gaps, binary, lookup, levels, years, hashes)


def execute(args, cases, gaps, binary, lookup, levels, years, hashes):
    driver = binary / "cfcpp"
    version = json.loads(subprocess.check_output([driver, "--version", "--json"]))
    host = version["host"]
    supported = subprocess.check_output([driver, "--list-targets"], text=True).splitlines()
    # The freestanding Memory64 module has its own runner, no hosted ABI.
    supported = [name for name in supported if name != "wasm64"]
    targets = supported if args.targets == "all" else [
        host if x == "host" else x for x in args.targets.split(",")]
    require(set(targets) <= set(supported) and len(targets) == len(set(targets)), "invalid targets")
    oracle, reference_modes, kind = "", {}, "gnu"
    reference_standards = {}
    if args.reference:
        oracle = shutil.which(args.reference)
        require(oracle, "reference compiler is unavailable")
        oracle = str(Path(oracle).absolute())
        required = {key for case in cases for key, _ in case.reference_requires}
        name = Path(oracle).name.lower().removesuffix(".exe")
        kind = args.reference_kind or {"cpfe": "edg", "eccp": "edg-run", "cl": "msvc"}.get(name, "gnu")
        require(not (kind == "edg-run" and name == "cpfe"),
                "EDG execution requires the eccp driver")
        reference_modes = probe_reference(oracle, args.reference_arg, required, kind, years,
                                          reference_standards)
    roots = runtime_roots(args.sysroot, targets, host)
    plan = partial(schedule, cases, host, targets, levels, oracle, roots, args.future,
                   args.reference_arg, kind, args.reference_only)
    total = sum(1 for _ in plan())
    require(total, "no applicable tests for the selected targets")
    run = partial(run_one, binary=binary, host=host, timeout=args.timeout)

    def check(job, translation):
        case = job.case
        if job.reference and case.year in reference_standards:
            job = replace(job, reference_standard=reference_standards[case.year])
        if job.reference and (why := reference_skip(case, reference_modes[case.year],
                                                    args.reference_draft)):
            v = Verdict("SKIP", "reference", why)
        else:
            v = run(job, translation=translation)
        if not job.reference:
            v = outcome(v, gaps.get((case.id, case.year)))
        row = report_row(job, v, lookup)
        if job.reference:
            row["reference_mode"] = reference_mode(case.year, reference_modes[case.year])
        if translation.digest:
            row["front_ir_sha256"] = translation.digest
        return row

    def check_sweep(jobs):
        # Keep no IR in the result queue. In-flight bytes are bounded by
        # the worker count and are not shared across worker threads.
        translation = Translation()
        return [check(job, translation) for job in jobs]

    groups = defaultdict(Counter)
    results = []
    workers = worker_count(args.jobs, kind if oracle else None)
    with ThreadPoolExecutor(max_workers=workers) as pool:
        jobs = sweeps(plan(), args.repeat_front)
        batches = (map(check_sweep, jobs) if workers == 1 else
                   bounded_map(pool, check_sweep, jobs, 2 * workers))
        for row in progress(chain.from_iterable(batches), args.progress, total, sys.stderr):
            results.append(row)
            for key in ("role", "standard", "mode", "target", "configuration"):
                groups[key, row[key]][row["status"]] += 1
            if row["engine"]:
                groups["engine", row["engine"]][row["status"]] += 1
            if row["status"] in BAD:
                print(row["status"], row["configuration"], row["id"], row["phase"], row["detail"],
                      flush=True)
    verify_snapshot(binary.parent, hashes)
    by = defaultdict(dict)
    for (key, name), group in groups.items():
        by[key][name] = {s: group[s] for s in STATUSES}
    references = {}
    for y in years:
        labels = {label for row in results if row["draft"] == DRAFTS[y] and
                  row["role"] == ("reference" if args.reference_only else "cfcpp")
                  for label in row["clauses"]}
        references[DRAFTS[y]] = {"indexed_labels": len(lookup[y]), "referenced_labels": sorted(labels),
                                 "unreferenced_count": len(lookup[y].keys() - labels)}
    data = {"format": "cfcpp.tests/1", "compiler": version,
            "repeat_front": args.repeat_front,
            "binary_sha256": hashes["tools"]["cfcpp"], "snapshot_sha256": hashes,
            "cross_sysroots": {target: str(root) for target, root in roots.items()},
            "clause_index_sha256": hashes["clause_index"],
            "case_files": len({r["id"] for r in results}), "counts": counts(results),
            "by": by, "references": references, "results": results,
            "implementation_profiles": {
                key: {"description": description,
                      "case_files": len({r["id"] for r in results if r.get("profile") == key})}
                for key, description in PROFILES.items() if any(r.get("profile") == key for r in results)}}
    if args.future:
        data["experiment"] = {"standard": "future", "base_standard": "c++26",
                              "base_draft": DRAFTS[26], "proposals": []}
    if oracle:
        data["reference_args"] = args.reference_arg
        data["reference_features"] = reference_modes
        data["reference_draft"] = args.reference_draft
        data["reference_limits"] = {"jobs": workers, "memory_mib": limits.REFERENCE_MIB,
                                    "memory_limit": limits.MEMORY_LIMIT, "timeout": args.timeout}
        if reference_standards:
            data["reference_standards"] = reference_standards
        probe = limits.capture([oracle] if kind == "msvc" else [oracle, "--version"], timeout=30)
        probe.check_returncode()
        banner = (msvc.decode(probe.stderr or probe.stdout) if kind == "msvc"
                  else os.fsdecode(probe.stdout or probe.stderr))
        data["reference"] = banner.splitlines()[0] if banner else Path(oracle).name
        data["reference_kind"] = kind
        data["reference_only"] = args.reference_only
        with open(oracle, "rb") as file:
            data["reference_sha256"] = hashlib.file_digest(file, "sha256").hexdigest()
        if kind in ("edg", "edg-run"):
            frontend = Path(oracle).with_name("cpfe")
            if frontend.is_file():
                with frontend.open("rb") as file:
                    data["edg_cpfe_sha256"] = hashlib.file_digest(file, "sha256").hexdigest()
            data["edg_translation_flags"] = edg.translation_flags(args.reference_arg)
            data["reference_dialect"] = "strict_gnu" if "--g++" in args.reference_arg else "strict"
    if args.json:
        chunks = json.JSONEncoder(ensure_ascii=False, indent=2).iterencode(data)
        write(args.json, chain(chunks, ("\n",)))
    if args.junit:
        write(args.junit, junit(data))
    if args.future:
        print("experimental mode / future (C++26 baseline)")
    print(f"{data['case_files']} sources, {len(results)} observations")
    failed_ids = {r["id"] for r in results if r["status"] == "XFAIL"}
    for ident in sorted(failed_ids):
        print("XFAIL", ident, next(gap.reason for (name, _), gap in gaps.items() if name == ident))
    for role, totals in by["role"].items():
        print(role, " ".join(f"{k}={v}" for k, v in totals.items()))
    skipped = Counter(r["detail"] for r in results if r["status"] == "SKIP")
    for reason, count in sorted(skipped.items()):
        print("SKIP", count, reason)
    blocking = BAD | {"SKIP", "XFAIL"} if args.strict else BAD
    return int(any(data["counts"][s] for s in blocking))


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, re.error, subprocess.SubprocessError) as exc:
        sys.exit(f"invalid test plan or environment / {exc}")
