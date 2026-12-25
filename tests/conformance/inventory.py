#!/usr/bin/env python3
"""Inventory draft references separately from recorded VM outcomes and header probes."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory
import tomllib

import evidence
import review_page
from run import STATUSES, write
from runner.plan import BASE, DRAFTS, VM_MODES, load_cases, load_gaps, require
from runner.snapshot import digest, snapshot

REVIEWS = ("implemented", "partial", "unimplemented", "unverified", "known-failure")
ROLES = ("positive", "negative", "boundary", "difference")


def expectation(case):
    expected = {"mode": case.mode}
    if case.code:
        expected.update(code=case.code, line=case.line, column=case.column)
        if case.ifndr:
            expected["behavior"] = "ill-formed-no-diagnostic-required"
        if case.call_line:
            expected.update(call_line=case.call_line)
    if case.mode == "run":
        expected["result"] = case.result
        if case.stdout or case.stderr:
            expected.update(stdout=case.stdout, stderr=case.stderr)
    return expected


def behavior(expected):
    # Moving a marker to another line is not a change of language semantics.
    return tuple((k, v) for k, v in expected.items() if k not in ("line", "column", "call_line"))


def requirements(reviews, cases, lookup, results):
    """Join reviewed requirements to the same validated observations as the clause table."""
    plan = {(case.id, case.year): case for case in cases}
    matrix = {}
    for name, rule in reviews.items():
        require(isinstance(rule, dict) and
                set(rule) <= {"clause", "claim", "support", "by_year", "years", "probe", *ROLES},
                f"{name}: invalid requirement fields")
        clause, claim = rule.get("clause"), rule.get("claim")
        require(all(isinstance(s, str) and s.strip() for s in (clause, claim)),
                f"{name}: expected clause and claim")
        years = rule.get("years", list(DRAFTS))
        require(isinstance(years, list) and years and all(type(y) is int and y in DRAFTS for y in years)
                and len(set(years)) == len(years), f"{name}: invalid editions")
        support = rule.get("support")
        require(support in REVIEWS, f"{name}: invalid review")
        overrides = rule.get("by_year", {})
        require(isinstance(overrides, dict) and overrides.keys() <= {f"cxx{y}" for y in years}
                and all(review in REVIEWS for review in overrides.values()),
                f"{name}: invalid edition review")
        editions = {}
        for year in years:
            require(clause in lookup[year], f"{name}: unknown clause for C++{year}")
            editions[f"c++{year}"] = {"draft": DRAFTS[year], "number": lookup[year][clause],
                                     "review": overrides.get(f"cxx{year}", support),
                                     "roles": dict.fromkeys(ROLES, 0), "evidence": []}
        seen = set()
        for role in ROLES:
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
                    expected = expectation(case)
                    expectations.add(behavior(expected))
                    status = results.get((case_id, DRAFTS[year]), "UNMEASURED")
                    editions[f"c++{year}"]["roles"][role] += 1
                    editions[f"c++{year}"]["evidence"].append(
                        {"id": case_id, "role": role, "expected": expected, "vm_O0": status})
                require(role != "difference" or len(expectations) > 1,
                        f"{name}: {case_id} has no edition difference")
        probe = rule.get("probe")
        if probe is not None:
            require(isinstance(probe, dict) and probe.keys() == {"source", "code", "line"}
                    and isinstance(probe["source"], str) and probe["source"].strip()
                    and type(probe["line"]) is int
                    and 0 < probe["line"] <= len(probe["source"].splitlines())
                    and isinstance(probe["code"], str) and probe["code"].startswith("E.")
                    and all(row["review"] in ("unimplemented", "known-failure", "partial")
                            for row in editions.values()), f"{name}: invalid translation probe")
        require(seen or probe or all(record["review"] in ("unimplemented", "unverified")
                            for record in editions.values()), f"{name}: missing evidence")
        matrix[name] = {"claim": claim, "clause": clause, "review": support, "editions": editions}
        if probe:
            matrix[name]["probe"] = probe
    return matrix


def probe_translation(binary, year, probe):
    """Recheck a reduced, valid translation unit that a reviewed feature lacks."""
    standard = f"c++{year}"
    result = subprocess.run([binary / "cfcpp-check", "--target=vm", "--json",
                             "-std=" + standard, "-"], input=probe["source"], text=True,
                            capture_output=True, timeout=60)
    require(result.returncode in (0, 1), f"translation probe exited {result.returncode}")
    if not result.returncode:
        report = json.loads(result.stdout)
        require(report["format"] == "cfcpp.check/1" and report["target"] == "vm"
                and report["standard"] == standard and report["draft"] == DRAFTS[year]
                and len(report["sources"]) == 1 and report["sources"][0]["status"] == "accepted",
                "invalid successful probe result")
        return {"accepted": True, "needs_review": True}
    diagnostic = json.loads(result.stderr)
    code = diagnostic["code"]
    require(diagnostic["severity"] == "error" and code.startswith("E.")
            and not code.startswith(("E.driver", "E.internal", "E.verify")),
            "unexpected probe error")
    loc = diagnostic["location"]
    matches = (loc["file"] == "-" and loc["line"] == probe["line"] and code == probe["code"])
    return {"accepted": False, "needs_review": not matches, "diagnostic": diagnostic}


def reviewed_cases(cases, lookup, results):
    reviews = tomllib.loads((BASE / "requirements.toml").read_text())
    require(reviews, "empty requirement inventory")
    return requirements(reviews, cases, lookup, results)


def selected_cases(cases, lookup, pattern):
    if pattern is not None:
        expression = re.compile(pattern)
        return [case for case in cases if expression.search(case.id)]
    claims = reviewed_cases(cases, lookup, {})
    pairs = {(row["id"], edition)
             for claim in claims.values()
             for edition, record in claim["editions"].items()
             for row in record["evidence"]}
    return [case for case in cases if (case.id, f"c++{case.year}") in pairs]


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


def fixture_matrix(cases, claims, results, comparisons=None):
    """Index every planned fixture. Unreviewed examples do not infer support."""
    linked = defaultdict(dict)
    for name, rule in claims.items():
        for standard, edition in rule["editions"].items():
            for row in edition["evidence"]:
                linked[row["id"], standard][name] = {"role": row["role"], "review": edition["review"]}
    matrix = {}
    for case in cases:
        standard = f"c++{case.year}"
        item = matrix.setdefault(case.id, {"purpose": case.purpose, "source_sha256": case.sha256,
                                           "unit_sha256": dict(case.units), "editions": {}})
        expected = expectation(case)
        item["editions"][standard] = {
            "draft": DRAFTS[case.year], "clauses": list(case.clauses), "expected": expected,
            "polarity": "negative" if case.code else "positive",
            "claims": linked[case.id, standard],
            "vm_O0": results.get((case.id, DRAFTS[case.year]), "UNMEASURED")}
        if comparisons and (case.id, standard) in comparisons:
            item["editions"][standard]["comparison"] = comparisons[case.id, standard]
    for item in matrix.values():
        outcomes = {behavior(row["expected"]) for row in item["editions"].values()}
        item["edition_difference"] = len(outcomes) > 1
    return matrix


def edition(year, index, cases, gaps, results, claims=None):
    draft = DRAFTS[year]
    named = Counter(label for case in cases for label in case.clauses)
    reviews = defaultdict(dict)
    review_counts = dict.fromkeys(REVIEWS, 0)
    for name, rule in (claims or {}).items():
        record = rule["editions"].get(f"c++{year}")
        if record:
            reviews[rule["clause"]][name] = record["review"]
            review_counts[record["review"]] += 1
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
        "requirements_by_clause": dict(reviews),
        "requirement_counts": review_counts,
        "unreviewed_clauses": [label for label in index if label not in reviews],
        "vm_O0": dict(totals),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=BASE.parents[1] / "build/bin")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--report", type=Path, action="append", default=[])
    parser.add_argument("--upstream", type=Path, action="append", default=[],
                        help="attach pinned test or library results from disjoint external audits")
    parser.add_argument("--differential", type=Path,
                        help="attach one comparison report for the same source and tool snapshot")
    parser.add_argument("--matrix", type=Path, help="also index every case and edition by ID")
    parser.add_argument("--coverage", type=Path, help="attach a matching source coverage report")
    parser.add_argument("--html", type=Path, help="write a filterable offline review page")
    parser.add_argument("--header-timeout", type=int, default=180, metavar="SECONDS",
                        help="timeout per edition for the combined header probe (default 180)")
    args = parser.parse_args()
    if args.header_timeout <= 0:
        parser.error("--header-timeout must be positive")
    outputs = [p.resolve() for p in (args.json, args.matrix, args.html) if p is not None]
    require(len(outputs) == len(set(outputs)), "inventory, matrix and HTML need different files")
    inputs = [*args.report, *args.upstream, args.coverage, args.differential]
    require(all(p is None or p.resolve() not in outputs for p in inputs),
            "inventory outputs must differ from input reports")
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    with TemporaryDirectory(prefix="cfcpp-inventory-") as work:
        binary, cases, hashes = snapshot(args.bin.resolve(), cases, Path(work))
        measured = observations(args.report, cases, hashes)
        manifest = digest(BASE / "requirements.toml")
        claims = reviewed_cases(cases, lookup, measured)
        report = {"format": "cfcpp.inventory/1", "snapshot_sha256": hashes,
                  "requirements_sha256": manifest, "requirements": claims,
                  "case_files": len({case.id for case in cases}), "editions": {}}
        report["upstream"] = evidence.upstream(args.upstream, claims, hashes, manifest)
        comparisons = {}
        if args.coverage:
            report["coverage"] = evidence.coverage(args.coverage, cases, claims, hashes, manifest)
        if args.differential:
            report["differential"], comparisons = evidence.differential(
                args.differential, cases, claims, hashes, manifest, measured)
        for year in DRAFTS:
            standard = f"c++{year}"
            rows = [c for c in cases if c.year == year]
            info = edition(year, lookup[year], rows, gaps, measured, claims)
            info["upstream"] = report["upstream"]["editions"][standard]
            command = [binary / "cfcpp-check", "--target=vm", "--headers", "-std=" + standard]
            headers = json.loads(subprocess.check_output(command, timeout=args.header_timeout))
            require(headers["draft"] == info["draft"] and headers["target"] == "vm"
                    and headers["standard"] == standard,
                    f"unexpected header profile for {standard}")
            info["headers"] = headers
            probes = {}
            for name, rule in claims.items():
                if "probe" in rule and standard in rule["editions"]:
                    outcome = probe_translation(binary, year, rule["probe"])
                    rule["editions"][standard]["translation_probe"] = outcome
                    probes[name] = outcome
            info["probes"] = {"total": len(probes),
                              "accepted": sum(r["accepted"] for r in probes.values()),
                              "needs_review": [n for n, r in probes.items() if r["needs_review"]]}
            report["editions"][standard] = info
            print(f"{standard}  {info['cases']} fixtures  "
                  f"{info['referenced']}/{info['indexed']} labels referenced  "
                  f"{headers['accepted']}/{headers['total']} headers accepted  "
                  f"VM -O0 {info['vm_O0']}  "
                  f"probes for review {info['probes']['needs_review']}", flush=True)
    require(manifest == digest(BASE / "requirements.toml"), "review changed during inventory")
    if args.matrix:
        matrix = {"format": "cfcpp.fixtures/1", "snapshot_sha256": hashes,
                  "requirements_sha256": manifest,
                  "cases": fixture_matrix(cases, claims, measured, comparisons)}
        if args.differential:
            matrix["differential"] = report["differential"]
        write(args.matrix, (json.dumps(matrix, indent=2), "\n"))
    if args.html:
        write(args.html, review_page.render(report, cases))
    write(args.json, (json.dumps(report, indent=2), "\n"))


if __name__ == "__main__":
    main()
