#!/usr/bin/env python3
"""Inventory draft references separately from recorded VM outcomes and header probes."""
import argparse
from collections import Counter
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import tomllib

from run import STATUSES, write
from runner.plan import BASE, DRAFTS, VM_MODES, load_cases, load_gaps, require
from runner.snapshot import snapshot


def requirements(reviews, cases, lookup, results):
    """Join reviewed requirements to the same validated observations as the clause table."""
    plan = {(case.id, case.year): case for case in cases}
    roles = ("positive", "negative", "boundary", "difference")
    matrix = {}
    for name, rule in reviews.items():
        require(isinstance(rule, dict) and
                set(rule) <= {"clause", "claim", "support", "years", *roles},
                f"{name}: invalid requirement fields")
        clause, claim = rule.get("clause"), rule.get("claim")
        require(all(isinstance(s, str) and s.strip() for s in (clause, claim)),
                f"{name}: expected clause and claim")
        years = rule.get("years", list(DRAFTS))
        require(isinstance(years, list) and years and all(type(y) is int and y in DRAFTS for y in years)
                and len(set(years)) == len(years), f"{name}: invalid editions")
        support = rule.get("support")
        require(support in ("implemented", "partial", "unimplemented", "unverified", "known-failure"),
                f"{name}: invalid review")
        editions = {}
        for year in years:
            require(clause in lookup[year], f"{name}: unknown clause for C++{year}")
            editions[f"c++{year}"] = {"draft": DRAFTS[year], "number": lookup[year][clause],
                                     "evidence": []}
        seen = set()
        for role in roles:
            ids = rule.get(role, [])
            require(isinstance(ids, list) and all(isinstance(i, str) for i in ids),
                    f"{name}: expected a list of {role} cases")
            for case_id in ids:
                require(case_id not in seen, f"{name}: repeated case {case_id}")
                seen.add(case_id)
                expectations = set()
                for year in years:
                    case = plan.get((case_id, year))
                    require(case and clause in case.clauses,
                            f"{name}: {case_id} must cite {clause} in C++{year}")
                    if role in ("negative", "positive"):
                        require((case.mode in ("diagnose", *VM_MODES)) == (role == "negative"),
                                f"{name}: {case_id} has the wrong polarity")
                    expected = {"mode": case.mode}
                    if case.code:
                        expected["code"] = case.code
                    if case.mode == "run":
                        expected["result"] = case.result
                        if case.stdout or case.stderr:
                            expected.update(stdout=case.stdout, stderr=case.stderr)
                    expectations.add(tuple(expected.items()))
                    status = results.get((case_id, DRAFTS[year]), "UNMEASURED")
                    editions[f"c++{year}"]["evidence"].append(
                        {"id": case_id, "role": role, "expected": expected, "vm_O0": status})
                require(role != "difference" or len(expectations) > 1,
                        f"{name}: {case_id} has no edition difference")
        require(seen or support in ("unimplemented", "unverified"), f"{name}: missing evidence")
        matrix[name] = {"claim": claim, "clause": clause, "review": support, "editions": editions}
    return matrix


def reviewed_cases(cases, lookup, results):
    reviews = tomllib.loads((BASE / "requirements.toml").read_text())
    require(reviews, "empty requirement inventory")
    return requirements(reviews, cases, lookup, results)


def observations(files, cases, hashes):
    """Compare by edition and input digest. Disjoint runs can cover different suites."""
    plan = {(c.id, DRAFTS[c.year]): c for c in cases}
    seen = {}
    for path in files:
        data = json.loads(path.read_bytes())
        require(data.get("format") == "cfcpp.tests/1" and "experiment" not in data,
                f"expected a standard-mode conformance report in {path}")
        for key, value in hashes.items():
            require(data["snapshot_sha256"].get(key) == value, f"{path} has a different {key} snapshot")
        for row in data["results"]:
            if row["role"] != "cfcpp" or row["target"] != "vm" or row["optimization"] not in (None, 0):
                continue
            key = row["id"], row["draft"]
            require(key in plan and key not in seen, f"unknown or repeated observation {key}")
            case = plan[key]
            level = 0 if case.mode in VM_MODES or case.mode == "run" else None
            require(row["optimization"] == level and row["standard"] == f"c++{case.year}"
                    and row["status"] in STATUSES, f"invalid observation {key}")
            require(row["source_sha256"] == case.sha256 and row["unit_sha256"] == dict(case.units)
                    and row["mode"] == case.mode, f"stale fixture {key}")
            seen[key] = row["status"]
    return seen


def edition(year, index, cases, gaps, results):
    draft = DRAFTS[year]
    named = Counter(label for case in cases for label in case.clauses)
    suites = {}
    totals = Counter()
    for case in cases:
        status = results.get((case.id, draft), "UNMEASURED")
        totals[status] += 1
        suite = case.id.split("/")[0]
        suites.setdefault(suite, Counter())[status] += 1
    return {
        "draft": draft,
        "cases": len(cases),
        "modes": dict(Counter(case.mode for case in cases)),
        "vm_O0_by_suite": suites,
        "registered_gaps": sorted(name for name, y in gaps if y == year),
        "indexed": len(index),
        "referenced": len(named),
        "clause_counts": {label: named[label] for label in index},
        "vm_O0": dict(totals),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=BASE.parents[1] / "build/bin")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--report", type=Path, action="append", default=[])
    args = parser.parse_args()
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    with TemporaryDirectory(prefix="cfcpp-inventory-") as work:
        binary, cases, hashes = snapshot(args.bin.resolve(), cases, Path(work))
        measured = observations(args.report, cases, hashes)
        report = {"format": "cfcpp.inventory/1", "snapshot_sha256": hashes,
                  "requirements": reviewed_cases(cases, lookup, measured),
                  "case_files": len({case.id for case in cases}), "editions": {}}
        for year in DRAFTS:
            standard = f"c++{year}"
            rows = [c for c in cases if c.year == year]
            info = edition(year, lookup[year], rows, gaps, measured)
            command = [binary / "cfcpp-check", "--target=vm", "--headers", "-std=" + standard]
            headers = json.loads(subprocess.check_output(command, timeout=180))
            require(headers["draft"] == info["draft"] and headers["target"] == "vm"
                    and headers["standard"] == standard,
                    f"unexpected header profile for {standard}")
            info["headers"] = headers
            report["editions"][standard] = info
            print(f"{standard}  {info['cases']} fixtures  "
                  f"{info['referenced']}/{info['indexed']} labels referenced  "
                  f"{headers['accepted']}/{headers['total']} headers accepted  "
                  f"VM -O0 {info['vm_O0']}", flush=True)
    write(args.json, (json.dumps(report, indent=2), "\n"))


if __name__ == "__main__":
    main()
