#!/usr/bin/env python3
"""Traceable, black-box checks for the installed cfcpp binaries."""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import asdict
from functools import partial
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET

from runner.execute import Invocation, Verdict, outcome, run_one
from runner.snapshot import snapshot
from runner.plan import BASE, DRAFTS, VM_MODES, YEARS, load_cases, load_gaps, require

STATUSES = ("PASS", "FAIL", "ERROR", "XFAIL", "XPASS", "SKIP")
BAD = {"FAIL", "ERROR", "XPASS"}


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_suffix(path.suffix + ".tmp")
    temp.write_text(text, encoding="utf-8")
    temp.replace(path)


def junit(report):
    counts = report["counts"]
    root = ET.Element("testsuite", name="cfcpp", tests=str(sum(counts.values())),
                      failures=str(counts["FAIL"]+counts["XPASS"]), errors=str(counts["ERROR"]),
                      skipped=str(counts["SKIP"]+counts["XFAIL"]))
    for r in report["results"]:
        node = ET.SubElement(root, "testcase", name=r["id"], classname=r["configuration"])
        props = ET.SubElement(node, "properties")
        for label, clause in r["clauses"].items():
            ET.SubElement(props, "property", name=label, value=clause["url"])
        status = r["status"]
        if status != "PASS":
            tag = ("error" if status == "ERROR" else "failure" if status in BAD else "skipped")
            detail = ET.SubElement(node, tag, type=status, message=r["phase"])
            detail.text = re.sub(r"[\x00-\x08\x0b\x0c\x0e-\x1f]", "?", r["detail"])
    ET.indent(root)
    return ET.tostring(root, encoding="unicode") + "\n"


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
            "source_sha256": case.sha256, "draft": draft, "standard": job.standard,
            "mode": case.mode, "purpose": case.purpose, "clauses": refs, "hosted": case.hosted,
            "target": job.target, "optimization": job.level,
            "expect": {"code": case.code, "line": case.line, "column": case.column} if case.code
            else {"result": case.result, "stdout": case.stdout, "stderr": case.stderr}
            if case.mode == "run" else {"translation": "accepted"},
            **asdict(verdict)}


def probe_reference(exe):
    available = {}
    for year, macro in ((20, 202002), (23, 202302), (26, 202603)):
        p = subprocess.run([exe, f"-std=c++{year}", "-x", "c++", "-dM", "-E", "-"],
                           input=b"", capture_output=True, timeout=20)
        match = re.search(rb"#define __cplusplus (\d+)", p.stdout)
        available[year] = p.returncode == 0 and match and int(match[1]) >= macro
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


def schedule(cases, host, targets, levels, oracle, roots=None, future=False):
    require(not (oracle and future), "reference tests are limited to standard modes")
    for case in cases:
        require(not future or case.year == 26, "future needs C++26 baseline cases")
        for target in targets:
            if case.mode in VM_MODES and target != "vm":
                continue
            for level in levels if case.mode in (VM_MODES | {"run"}) else (None,):
                root = (roots or {}).get(target) if case.hosted else None
                yield Invocation(case, target, level, sysroot=root, future=future)
        if oracle and case.mode not in VM_MODES:
            yield Invocation(case, host, 0 if case.mode == "run" else None, oracle)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=BASE.parents[1] / "build/bin")
    parser.add_argument("--targets", default="vm,host", help="comma-separated targets or all")
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--standards", default="20,23,26")
    modes.add_argument("--future", action="store_true",
                       help="run only the experimental mode on C++26 baseline cases")
    parser.add_argument("--levels", default="0,2", help="comma-separated optimization levels")
    parser.add_argument("--filter", default="", help="regular expression on case identifiers")
    parser.add_argument("-j", "--jobs", type=int, default=4)
    parser.add_argument("--timeout", type=int, default=20)
    parser.add_argument("--sysroot", action="append", default=[], metavar="TARGET=DIR",
                        help="use this libc sysroot and QEMU prefix for a hosted Linux cross target")
    parser.add_argument("--reference", help="GCC/Clang differential check on defined behavior")
    parser.add_argument("--json", type=Path)
    parser.add_argument("--junit", type=Path)
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--strict", action="store_true", help="fail on known gaps or skipped runs")
    args = parser.parse_args()
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    require(not (args.reference and args.future), "reference tests are limited to standard modes")
    years = [26] if args.future else [int(s) for s in args.standards.split(",")]
    levels = [int(s) for s in args.levels.split(",")]
    require(set(years) <= set(YEARS) and len(set(years)) == len(years), "invalid standards")
    require(set(levels) <= {0, 1, 2, 3} and len(set(levels)) == len(levels), "invalid levels")
    require(1 <= args.jobs <= 64 and args.timeout > 0, "invalid job count or timeout")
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
    targets = supported if args.targets == "all" else [
        host if x == "host" else x for x in args.targets.split(",")]
    require(set(targets) <= set(supported) and len(targets) == len(set(targets)), "invalid targets")
    oracle, reference_modes = "", {}
    if args.reference:
        oracle = shutil.which(args.reference)
        require(oracle, "reference compiler is unavailable")
        oracle = str(Path(oracle).absolute())
        reference_modes = probe_reference(oracle)
    roots = runtime_roots(args.sysroot, targets, host)
    plan = list(schedule(cases, host, targets, levels, oracle, roots, args.future))
    require(plan, "no applicable tests for the selected targets")
    run = partial(run_one, binary=binary, host=host, timeout=args.timeout)

    def check(job):
        case = job.case
        if job.reference and not reference_modes[case.year]:
            v = Verdict("SKIP", "reference", "compiler does not advertise the selected edition")
        else:
            v = run(job)
        if not job.reference:
            v = outcome(v, gaps.get((case.id, case.year)))
        return report_row(job, v, lookup)

    groups = defaultdict(list)
    results = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for row in pool.map(check, plan):
            results.append(row)
            for key in ("role", "standard", "mode", "target", "configuration"):
                groups[key, row[key]].append(row)
            if row["engine"]:
                groups["engine", row["engine"]].append(row)
            if row["status"] in BAD:
                print(row["status"], row["configuration"], row["id"], row["phase"], row["detail"])
    by = defaultdict(dict)
    for (key, name), group in groups.items():
        by[key][name] = counts(group)
    references = {}
    for y in years:
        labels = {label for row in results if row["draft"] == DRAFTS[y] and row["role"] == "cfcpp"
                  for label in row["clauses"]}
        references[DRAFTS[y]] = {"indexed_labels": len(lookup[y]), "referenced_labels": sorted(labels),
                                 "unreferenced_count": len(lookup[y].keys() - labels)}
    data = {"format": "cfcpp.tests/1", "compiler": version,
            "binary_sha256": hashes["tools"]["cfcpp"], "snapshot_sha256": hashes,
            "cross_sysroots": {target: str(root) for target, root in roots.items()},
            "clause_index_sha256": hashes["clause_index"],
            "case_files": len({r["id"] for r in results}), "counts": counts(results),
            "by": by, "references": references, "results": results}
    if args.future:
        data["experiment"] = {"standard": "future", "base_standard": "c++26",
                              "base_draft": DRAFTS[26], "proposals": []}
    if oracle:
        data["reference"] = subprocess.check_output([oracle, "--version"], text=True).splitlines()[0]
    if args.json:
        write(args.json, json.dumps(data, ensure_ascii=False, indent=2) + "\n")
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
