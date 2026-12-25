"""Bind optional audit reports to a standards inventory without changing reviews."""
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import PurePosixPath
import re
import tomllib

from run import STATUSES
from runner.pins import consumer_jobs, expectation, profiles
from runner.plan import BASE, DRAFTS, VM_MODES, require
from runner.snapshot import tree_digest


def read(path, kind, hashes, manifest):
    raw = path.read_bytes()
    report = json.loads(raw)
    require(report.get("format") == f"cfcpp.{kind}/1" and report.get("results"),
            f"{path}: expected a nonempty {kind} report")
    require(report.get("requirements_sha256") == manifest, f"{path}: stale review")
    for key, value in hashes.items():
        require(report["snapshot_sha256"].get(key) == value, f"{path}: different {key} snapshot")
    return report, sha256(raw).hexdigest()


def external_plan(pins, claims):
    plan = {}
    for suite in ("clang", "gcc", "libcxx"):
        pin = pins[suite]
        for test in pin["test"]:
            name = PurePosixPath(test["path"]).name
            claim = test["requirement"]
            expected = expectation(test)
            require(claim in claims, f"{name}: unknown requirement {claim}")
            for year, draft in DRAFTS.items():
                standard = f"c++{year}"
                require(standard in claims[claim]["editions"], f"{name}: missing {standard} review")
                for profile in profiles(pin):
                    key = suite, name, standard, profile
                    require(key not in plan, f"repeated upstream input {key}")
                    plan[key] = dict(suite=suite, id=name, standard=standard, draft=draft,
                                     profile=profile, requirement=claim, clause=claims[claim]["clause"],
                                     source_sha256=test["sha256"], expect=expected)
    return plan


def external_result(row):
    """Keep the first diagnostic, including a failure in an upstream support file."""
    status, phase = row["status"], row["phase"]
    require(status in ("PASS", "DIFF", "ERROR") and phase in ("preprocess", "translation", "vm"),
            "invalid upstream status or phase")
    result = {"status": status, "phase": phase}
    expected = row["expect"]
    require(phase != "vm" or "result" in expected, "unexpected upstream execution")
    require("diagnostic" not in row or "execution" not in row, "conflicting upstream outcomes")
    if status == "ERROR":
        require("detail" in row and "diagnostic" not in row and "execution" not in row,
                "invalid upstream error")
        return dict(result, detail=row["detail"])
    if "diagnostic" in row:
        diagnostic = row["diagnostic"]
        location = diagnostic["location"]
        result.update(code=diagnostic["code"], file=location.get("file"), line=location.get("line"))
        matched = (phase == "translation" and result["code"] == expected.get("code")
                   and result["line"] == expected.get("line")
                   and result["file"] == row["suite"] + "/" + row["id"])
    elif "execution" in row:
        run = row["execution"]
        require(phase == "vm", "execution outside the VM phase")
        if row["suite"] == "library":
            require(run.get("standard") == row["standard"], "library VM mode differs")
            if row["standard"] == "future":
                require(run.get("base_standard") == row["base_standard"]
                        and run.get("base_draft") == row["draft"] and run.get("proposals") == []
                        and run.get("resolutions") == row["resolutions"], "library VM resolution differs")
        result.update(result=run["result"], stdout=run["stdout"], stderr=run["stderr"])
        matched = (type(run["result"]) is int and run["result"] == expected["result"]
                   and run["stdout"] == expected.get("stdout", "") and run["stderr"] == "")
    else:
        require(phase == "translation" and ("check" in expected or
                ("code" in expected and row.get("detail") == "missing diagnostic")),
                "missing upstream observation")
        matched = expected.get("check") is True
    require(matched == (status == "PASS"), f"{row['id']}: upstream verdict disagrees with observation")
    return result


def library_plan(pins, data, years, pattern, report):
    for switch in ("implementations", "experiments"):
        require(type(report.get(switch)) is bool, f"missing library option {switch}")
    control = report["control"]
    require(control.get("version") and re.fullmatch("[0-9a-f]{64}", control.get("sha256", "")),
            "missing library control compiler")
    for name, pin in pins.items():
        if pattern.search(name):
            for _, job in consumer_jobs(name, pin, data, years, experiments=report["experiments"],
                                        implementations=report["implementations"]):
                yield ("library", name, job["standard"], job["profile"]), job


def library_result(row, compiler):
    standard = row.get("base_standard", row["standard"])
    control = row.get("control", {})
    require(control.get("standard") == standard and control.get("status") in ("PASS", "ERROR"),
            "invalid library syntax control")
    require(control["status"] != "PASS" or set(control) == {"standard", "status"},
            "conflicting library syntax control")
    require(row["standard"] == "future" or not {"base_standard", "resolutions"} & row.keys(),
            "unexpected library experiment")
    return dict(external_result(row), control={**control, "compiler": compiler})


def upstream(files, claims, hashes, manifest, data=BASE / "upstream"):
    """Bind test rows to claims and keep third-party consumers in their own matrix."""
    inputs = tree_digest(data)
    pins = tomllib.loads((data / "manifest.toml").read_text())
    plan = external_plan(pins, claims)
    observed, sources, libraries = {}, [], {}
    tools = {key: hashes[key] for key in ("tools", "library")}
    for path in files:
        report, fingerprint = read(path, "upstream", tools, manifest)
        require(report["input_sha256"] == inputs, f"{path}: different upstream inputs")
        suites = report["pins"]
        require(all(s in pins and pins[s] == pin for s, pin in suites.items()),
                f"{path}: different upstream pins")
        years = report["years"]
        require(set(years) <= DRAFTS.keys() and len(years) == len(set(years)),
                f"{path}: unexpected upstream editions")
        pattern = re.compile(report["filter"])
        standards = {f"c++{year}" for year in years}
        pending = {k: v for k, v in plan.items()
                   if k[0] in suites and pattern.search(k[1]) and k[2] in standards}
        if "library" in suites:
            pending.update(library_plan(pins["library"], data, years, pattern, report))
        require(pending, f"{path}: no pinned frontend or library test rows")
        for row in report["results"]:
            key = row["suite"], row["id"], row["standard"], row["profile"]
            require(key in pending and key not in observed, f"{path}: unexpected or repeated {key}")
            expected = pending.pop(key)
            require(all(row.get(k) == v for k, v in expected.items()), f"{path}: stale input {key}")
            if row["suite"] == "library":
                observed[key] = library_result(row, report["control"])
                library = libraries.setdefault(row["id"], {})
                profile = library.setdefault(row["profile"], {})
                cases = pins["library"][row["id"]].get("profiles", {})
                adapted = "adapted_sha256" in cases.get(row["profile"], {})
                profile[row["standard"]] = {**expected, **observed[key], "adapted": adapted}
            else:
                observed[key] = external_result(row)
        require(not pending, f"{path}: missing upstream results")
        sources.append(fingerprint)
    require(tree_digest(data) == inputs, "upstream inputs changed during inventory")
    counts = defaultdict(lambda: defaultdict(Counter))
    for key, test in plan.items():
        suite, name, standard, profile = key
        result = observed.get(key, {"status": "UNMEASURED"})
        edition = claims[test["requirement"]]["editions"][standard]
        edition.setdefault("upstream", []).append(
            dict(suite=suite, id=name, profile=profile, source_sha256=test["source_sha256"],
                 expected=test["expect"], **result))
        counts[standard][suite + "/" + profile][result["status"]] += 1
    return {"input_sha256": inputs, "reports_sha256": sources, "editions": counts,
            "libraries": libraries}


def roles(claims):
    linked = defaultdict(dict)
    for name, rule in claims.items():
        for standard, record in rule["editions"].items():
            for item in record["evidence"]:
                linked[item["id"], standard][name] = item["role"]
    return linked


# A diagnostic at a different location is still a rejection. Keep it
# distinct from accepting the input and from an execution discrepancy.
DIFFERENCES = {"accepted": "Accepted negative case", "different-line": "Different line",
               "different-file": "Different file", "no-location": "No diagnostic location",
               "build": "Translation or link", "execution": "Execution result"}


def reference_difference(result):
    if result["status"] != "FAIL":
        return None
    if diagnostic := result.get("reference_diagnostic"):
        require(isinstance(diagnostic, dict) and diagnostic.get("match") in
                ("accepted", "different-line", "different-file", "no-location"),
                "invalid reference diagnostic difference")
        return diagnostic["match"]
    return "execution" if result.get("phase") == "reference-execute" else "build"


def difference_counts(results):
    return dict(sorted(Counter(kind for item in results
                               if (kind := reference_difference(item))).items()))


def check_differences(record, observed, label):
    # Also accept reports produced before the breakdown was stored.
    if "differences" in record:
        totals = record["differences"]
        require(isinstance(totals, dict) and
                all(key in DIFFERENCES and type(n) is int and n > 0 for key, n in totals.items())
                and totals == dict(observed), f"{label}: inconsistent difference counts")
    elif observed:
        record["differences"] = dict(sorted(observed.items()))


def differential(path, cases, claims, hashes, manifest, measured):
    """Match a complete comparison subset, preserving reference-only outcomes."""
    report, fingerprint = read(path, "differential", hashes, manifest)
    profiles = report["profiles"]
    baseline = profiles["cfcpp"]
    require(baseline["target"] == "vm" and baseline["optimization"] == 0,
            f"{path}: unexpected cfcpp profile")
    references = set()
    for name, profile in profiles.items():
        if name == "cfcpp":
            continue
        require(profile["status"] in ("measured", "unavailable", "not-applicable"),
                f"{path}: invalid profile {name}")
        if profile["status"] == "measured":
            references.add(name)
    linked = roles(claims)
    pattern = re.compile(report["filter"]) if report["filter"] is not None else None
    pending = {(c.id, f"c++{c.year}"): c for c in cases
               if (pattern.search(c.id) if pattern else (c.id, f"c++{c.year}") in linked)}
    observations = {}
    totals, editions = defaultdict(Counter), defaultdict(Counter)
    differences = defaultdict(Counter)
    standards = {key[1] for key in pending}
    for row in report["results"]:
        key = row["id"], row["standard"]
        require(key in pending, f"{path}: unexpected or repeated comparison {key}")
        case = pending.pop(key)
        require(row["draft"] == DRAFTS[case.year] and row["mode"] == case.mode
                and row["source_sha256"] == case.sha256 and row["unit_sha256"] == dict(case.units)
                and row["clauses"] == list(case.clauses) and row["requirements"] == linked[key],
                f"{path}: stale comparison {key}")
        entries = row["observations"]
        expected = {"cfcpp"} if case.mode in VM_MODES else {"cfcpp", *references}
        require(entries.keys() == expected, f"{path}: unmatched comparison profiles for {key}")
        compact = {}
        for profile, result in entries.items():
            status = result["status"]
            require(status in STATUSES, f"{path}: invalid comparison status for {key}")
            totals[profile][status] += 1
            if profile == "cfcpp":
                recorded = measured.get((case.id, row["draft"]))
                require(recorded is None or recorded == status,
                        f"{path}: contradictory VM observation for {key}")
            else:
                editions[profile, key[1]][status] += 1
                if kind := reference_difference(result):
                    differences[profile, key[1]][kind] += 1
                    differences[profile, None][kind] += 1
                mode = profiles[profile]["editions"][key[1]]["mode"]
                require(result.get("reference_mode") == mode,
                        f"{path}: unexpected reference mode for {key}")
            fields = ("status", "phase", "code", "reference_mode", "reference_diagnostic")
            compact[profile] = {k: result[k] for k in fields if k in result}
        observations[key] = compact
    require(not pending, f"{path}: missing comparison rows")
    for name in {"cfcpp", *references}:
        require(totals[name] == Counter(profiles[name]["counts"]),
                f"{path}: inconsistent totals for {name}")
    for name in references:
        years = profiles[name]["editions"]
        require(years.keys() == standards, f"{path}: inconsistent editions for {name}")
        check_differences(profiles[name], differences[name, None], f"{path}: {name}")
        for standard, info in years.items():
            check_differences(info, differences[name, standard], f"{path}: {name} {standard}")
            require(editions[name, standard] == Counter(info["counts"]),
                    f"{path}: inconsistent {standard} totals for {name}")
    for rule in claims.values():
        for standard, edition in rule["editions"].items():
            for item in edition["evidence"]:
                if match := observations.get((item["id"], standard)):
                    item["comparison"] = match
    summary = {"report_sha256": fingerprint, "profiles": profiles, "filter": report["filter"],
               "reference_draft": report["reference_draft"]}
    return summary, observations


def coverage(path, cases, claims, hashes, manifest, source_root=BASE.parents[1] / "src"):
    """Compare source and non-tool inputs. The instrumented executable has its own digest."""
    raw = path.read_bytes()
    report = json.loads(raw)
    require(report.get("format") == "cfcpp.coverage/1" and report.get("level") == 0,
            f"{path}: expected source coverage at -O0")
    require(report.get("requirements_sha256") == manifest, f"{path}: stale review")
    require(report["source_sha256"] == tree_digest(source_root), f"{path}: different compiler sources")
    inputs = report["snapshot_sha256"]
    require(all(inputs.get(k) == v for k, v in hashes.items() if k != "tools"),
            f"{path}: different coverage snapshot")
    compiler = inputs["tools"]["cfcpp"]
    require(re.fullmatch("[0-9a-f]{64}", compiler), f"{path}: missing instrumented compiler digest")
    pattern = report["filter"]
    choice = "reviewed" if pattern is None else "regex" if pattern else "all"
    targets = report["targets"]
    require(choice == report["selection"] and targets in ("vm", "host", "vm,host"),
            f"{path}: invalid coverage selection")
    selected = re.compile(pattern) if pattern is not None else None
    linked = roles(claims)
    counts, sources = Counter(), defaultdict(set)
    for case in cases:
        if selected is None:
            if (case.id, f"c++{case.year}") not in linked:
                continue
        elif not selected.search(case.id):
            continue
        for target in targets.split(","):
            if target == "host" and case.mode in VM_MODES:
                continue
            suite = case.id.split("/")[0]
            counts[suite] += 1
            sources[suite].add(case.id)
    require(counts and counts.keys() == report["suites"].keys(), f"{path}: unexpected coverage suites")
    combined = report["combined"]
    files = combined["files"]
    require(files and all(PurePosixPath(p).is_relative_to("src") and ".." not in PurePosixPath(p).parts
                          and source_root.joinpath(*PurePosixPath(p).parts[1:]).is_file() for p in files),
            f"{path}: unexpected source file in coverage")
    passed, suites = True, {}
    for suite, stats in [("combined", combined), *report["suites"].items()]:
        require(stats["files"].keys() == files.keys(), f"{path}: different files for {suite}")
        for metric in ("lines", "branches"):
            covered, total = 0, 0
            for name, entry in stats["files"].items():
                hit, count = entry[metric]["covered"], entry[metric]["count"]
                limit = files[name][metric]
                require(type(hit) is int and type(count) is int and count == limit["count"] and
                        0 <= hit <= limit["covered"] <= count, f"{path}: invalid {suite} {metric} in {name}")
                covered += hit
                total += count
            require(stats["totals"][metric] == {"covered": covered, "count": total},
                    f"{path}: inconsistent {suite} {metric} totals")
        if suite == "combined":
            continue
        measured = stats["observations"]
        require(measured.keys() == set(STATUSES) and all(type(n) is int and n >= 0 for n in measured.values())
                and sum(measured.values()) == counts[suite] and stats["case_files"] == len(sources[suite]),
                f"{path}: inconsistent case counts for {suite}")
        passed &= measured["PASS"] == counts[suite]
        suites[suite] = {key: stats[key] for key in ("observations", "case_files", "totals")}
    require(report["strict_pass"] is passed, f"{path}: inconsistent coverage verdict")
    return {"report_sha256": sha256(raw).hexdigest(), "instrumented_sha256": compiler,
            "source_sha256": report["source_sha256"], "selection": choice, "filter": pattern,
            "targets": targets, "strict_pass": passed, "llvm_cov": report["llvm_cov"],
            "suites": suites, "combined": combined["totals"]}
