#!/usr/bin/env python3
"""Measure compiler line and branch coverage with isolated LLVM profiles."""
import argparse
from collections import defaultdict
from contextlib import contextmanager
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

from inventory import selected_cases
from run import arguments, execute, write
from runner.plan import BASE, DRAFTS, VM_MODES, load_cases, load_gaps, require
from runner.snapshot import digest, snapshot, tree_digest

ROOT = BASE.parents[1]
METRICS = ("lines", "branches")


def summarize(export, root=ROOT):
    """Exclude host headers and count each mapped compiler source once."""
    require(export.get("type") == "llvm.coverage.json.export" and len(export["data"]) == 1,
            "expected one LLVM coverage export")
    files = {}
    totals = {metric: {"covered": 0, "count": 0} for metric in METRICS}
    for entry in export["data"][0]["files"]:
        path = (root / entry["filename"]).resolve()
        if not path.is_relative_to(root / "src"):
            continue
        name = path.relative_to(root).as_posix()
        require(name not in files, f"duplicate coverage file: {name}")
        files[name] = {}
        for metric in METRICS:
            value = entry["summary"][metric]
            hit, count = value["covered"], value["count"]
            require(type(hit) is int and type(count) is int and 0 <= hit <= count,
                    f"invalid {metric} coverage in {name}")
            files[name][metric] = {"covered": hit, "count": count}
            totals[metric]["covered"] += hit
            totals[metric]["count"] += count
    require(files and totals["lines"]["count"], "no compiler source coverage under src/")
    return {"totals": totals, "files": dict(sorted(files.items()))}


def tool(command):
    result = subprocess.run(command, capture_output=True, timeout=180)
    require(not result.returncode and not result.stderr,
            f"{command[0]} failed or warned: {result.stderr[:1000].decode(errors='replace')}")
    return result.stdout


@contextmanager
def profile_directory(directory, jobs):
    # Online merging bounds raw files by worker count, even in the full suite.
    directory.mkdir()
    original = os.environ.get("LLVM_PROFILE_FILE")
    os.environ["LLVM_PROFILE_FILE"] = str(directory / f"compiler-%{jobs}m.profraw")
    try:
        yield
    finally:
        if original is None:
            os.environ.pop("LLVM_PROFILE_FILE")
        else:
            os.environ["LLVM_PROFILE_FILE"] = original


def measure(options, binary, inputs, name):
    require(inputs, "no profile counters, rebuild with make coverage-build")
    profile = options.bin.resolve().parent / f"{name}.profdata"
    tool([options.llvm_profdata, "merge", "-sparse", "-num-threads=1", *inputs, "-o", profile])
    data = tool([options.llvm_cov, "export", "-summary-only", "-num-threads=1",
                 "-instr-profile", profile, binary / "cfcpp", ROOT / "src"])
    result = summarize(json.loads(data))
    result["profile"] = profile.name
    print(name, *(f"{m} {v['covered']}/{v['count']}" for m, v in result["totals"].items()),
          flush=True)
    return result, profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=ROOT / "build/coverage/bin")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--llvm-cov", default="llvm-cov")
    parser.add_argument("--llvm-profdata", default="llvm-profdata")
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--filter", help="regex on case IDs, default is reviewed evidence only")
    selection.add_argument("--all", action="store_const", dest="filter", const="",
                           help="all conformance cases")
    parser.add_argument("--targets", choices=("vm", "host", "vm,host"), default="vm")
    parser.add_argument("-j", "--jobs", type=int, default=1, choices=range(1, 10))
    options = parser.parse_args()
    manifest = digest(BASE / "requirements.toml")
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    cases = selected_cases(cases, lookup, options.filter)
    require(cases, "no matching cases")
    settings = arguments().parse_args(["--targets", options.targets, "--levels", "0", "--strict",
                                       "-j", str(options.jobs), "--timeout", "120"])
    source = tree_digest(ROOT / "src")
    failed = False
    suites, profiles = {}, []
    with TemporaryDirectory(prefix="cfcpp-coverage-") as directory:
        work = Path(directory).resolve()
        binary, frozen, hashes = snapshot(options.bin.resolve(), cases, work)
        groups = defaultdict(list)
        for case in frozen:
            if options.targets == "host" and case.mode in VM_MODES:
                continue
            groups[case.id.split("/")[0]].append(case)
        require(groups, "no applicable cases")
        for suite, group in sorted(groups.items()):
            raw = work / ("profiles-" + suite)
            settings.json = work / (suite + ".json")
            with profile_directory(raw, options.jobs):
                failed |= bool(execute(settings, group, gaps, binary, lookup, [0], list(DRAFTS), hashes))
            result, profile = measure(options, binary, sorted(raw.glob("*.profraw")), suite)
            tests = json.loads(settings.json.read_bytes())
            result.update(observations=tests["counts"], case_files=tests["case_files"])
            suites[suite] = result
            profiles.append(profile)
        # A line or branch can be covered by multiple suites. Only the merged
        # counters can determine the union.
        total, _ = measure(options, binary, profiles, "combined")
    require(source == tree_digest(ROOT / "src"), "compiler sources changed during measurement")
    require(manifest == digest(BASE / "requirements.toml"), "review changed during measurement")
    report = {"format": "cfcpp.coverage/1", "source_sha256": source, "snapshot_sha256": hashes,
              "requirements_sha256": manifest,
              "llvm_cov": tool([options.llvm_cov, "--version"]).decode().splitlines()[0],
              "selection": "reviewed" if options.filter is None else "regex" if options.filter else "all",
              "filter": options.filter, "targets": options.targets, "level": 0,
              "strict_pass": not failed, "suites": suites, "combined": total}
    write(options.json, [json.dumps(report, indent=2), "\n"])
    return int(failed)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, re.error, subprocess.SubprocessError) as exc:
        sys.exit(f"coverage failed / {exc}")
