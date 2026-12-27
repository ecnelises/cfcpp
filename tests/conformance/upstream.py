#!/usr/bin/env python3
"""Run pinned external tests, small library consumers or a self-translation census."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess
import sys
import tarfile
from tempfile import NamedTemporaryFile, TemporaryDirectory
import tomllib
from urllib.request import urlopen

from run import write
from runner import bootstrap, limits
from runner.audit import check, control
from runner.plan import BASE, DRAFTS, index, require
from runner.pins import consumer_jobs, consumer_source, expectation, profiles
from runner.snapshot import digest, snapshot_tools, tool_name, tree_digest, verify_snapshot

ROOT = BASE.parents[1]
DATA = BASE / "upstream"
MAX_DOWNLOAD = 4 * 1024**2


def cached(options, item, base=""):
    name = item["file"] if "file" in item else PurePosixPath(item["path"]).name
    url = item["url"] if "url" in item else base + item["path"]
    require(name and Path(name).name == name and url.startswith("https://"), "invalid pin")
    path = options.cache / name
    exists = path.exists()
    if exists:
        require(path.is_file() and path.stat().st_size <= MAX_DOWNLOAD, f"invalid cache entry {path}")
        data = path.read_bytes()
    else:
        require(options.fetch, f"missing {path}, use --fetch to populate the cache")
        with urlopen(url, timeout=30) as response:
            data = response.read(MAX_DOWNLOAD + 1)
    require(len(data) <= MAX_DOWNLOAD and sha256(data).hexdigest() == item["sha256"],
            f"size or SHA-256 mismatch for {name}")
    if not exists:
        options.cache.mkdir(parents=True, exist_ok=True)
        with NamedTemporaryFile(dir=options.cache, delete=False) as file:
            file.write(data)
        Path(file.name).replace(path)
    return data


def install(root, name, data):
    relative = PurePosixPath(name)
    require(relative.parts and not relative.is_absolute() and ".." not in relative.parts,
            f"unexpected upstream path {name}")
    target = root / relative
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("xb") as file:
        file.write(data)
    return target


def unpack(data, root, pin, *, implementations=False):
    # Only extract the pinned public headers, license and optional source.
    # Never follow archive links or invoke upstream configuration scripts.
    implementation = pin.get("implementation") if implementations else None
    prefix = pin["headers"]
    total = count = 0
    with tarfile.open(fileobj=BytesIO(data), mode="r|gz") as tar:
        for item in tar:
            if item.isdir():
                continue
            if item.name == pin["license"]:
                path = "LICENSE"
            elif item.name == implementation:
                path = "source/" + PurePosixPath(item.name).name
            elif prefix.endswith("/") and item.name.startswith(prefix):
                path = "include/" + item.name[len(prefix):]
            elif item.name == prefix:
                path = "include/" + PurePosixPath(prefix).name
            else:
                continue
            total += item.size
            count += 1
            require(item.isfile() and count <= 4096 and total <= 32 * 1024**2,
                    f"unexpected archive member {item.name}")
            with tar.extractfile(item) as stream:
                install(root, path, stream.read())
    require((root / "LICENSE").is_file() and (root / "include").is_dir(),
            "missing library license or headers")
    if implementation:
        require((root / "source" / PurePosixPath(implementation).name).is_file(),
                "missing pinned implementation")


def external(suite, pin, binary, work, options):
    rules = tomllib.loads((BASE / "requirements.toml").read_text())
    lookup = index()
    selected = [test for test in pin["test"]
                if options.pattern.search(PurePosixPath(test["path"]).name)]
    if not selected:
        return
    folder = work / suite
    install(folder, "LICENSE", cached(options, pin["license"], pin["base"]))
    variants = profiles(pin)
    if "support" in pin:
        support = pin["support"]
        install(folder, support["file"], cached(options, support, pin["base"]))
        # Only provide a declaration for a barrier in an unused helper.
        install(folder / "compat", "intrin.h", (DATA / "intrin.h").read_bytes())

    for test in selected:
        name = PurePosixPath(test["path"]).name
        source = install(folder, name, cached(options, test, pin["base"]))
        expected = expectation(test)
        claim = test["requirement"]
        require(claim in rules, f"{name}: unknown requirement {claim}")
        rule = rules[claim]
        for year in options.years:
            require(year in rule.get("years", DRAFTS) and rule["clause"] in lookup[year],
                    f"{name}: unknown requirement for C++{year}")
            for variant, includes in variants.items():
                result = check(binary, work, source, year, [folder / d for d in includes],
                               expected, options)
                yield {"suite": suite, "profile": variant, "id": name, "standard": f"c++{year}",
                       "draft": DRAFTS[year], "requirement": claim, "clause": rule["clause"],
                       "source_sha256": test["sha256"], "expect": expected, **result}


def rename_template_macro(root, expected):
    """Isolate range-v3's keyword macro without changing the strict language mode."""
    include = root / "include"
    adapted = root / "renamed"
    for src in include.rglob("*"):
        if not src.is_file():
            continue
        text = src.read_bytes()
        require(b"RNGS_TPL" not in text, "template macro replacement already in use")
        # Keep both line and column positions. The alias and #undef
        # do not use the function-like spelling of the name.
        text = re.sub(rb"\btemplate(?=\s*\()", b"RNGS_TPL", text)
        text = text.replace(b"#undef template", b"#undef RNGS_TPL")
        text = text.replace(b"#define CPP_template_gcc_workaround template",
                            b"#define CPP_template_gcc_workaround RNGS_TPL")
        install(adapted, src.relative_to(include).as_posix(), text)
    require(tree_digest(adapted) == expected, "unexpected adapted headers")
    return adapted


def catch_amalgamation(root, profile, adapted=None):
    """Use an isolated include directory so quoted includes find exactly this header."""
    header = "catch_amalgamated.hpp"
    source = "catch_amalgamated.cpp"
    data = (root / "include" / header).read_bytes()
    if adapted is not None:
        # Use the existing upstream atomic-fence branch for cfcpp.
        branch = b"defined(_MSC_VER) || defined(__IAR_SYSTEMS_ICC__)"
        require(data.count(branch) == 2, "unexpected Catch2 fence selection")
        data = data.replace(branch, branch + b" || defined(__CFCPP__)")
        require(sha256(data).hexdigest() == adapted, "unexpected adapted Catch2 header")
    target = root / profile
    install(target, header, data)
    install(target, source, (root / "source" / source).read_bytes())
    return target


def libraries(pins, binary, work, options, compiler):
    for name, pin in pins.items():
        if not options.pattern.search(name):
            continue
        root = work / name
        data = cached(options, pin)
        if "header" in pin:
            install(root / "include", pin["header"], data)
            install(root, "LICENSE", cached(options, pin["license"]))
        else:
            unpack(data, root, pin, implementations=options.implementations)
        consumer = install(root, name + ".cpp", consumer_source(DATA, name, False))
        inputs = {}
        for year, job in consumer_jobs(name, pin, DATA, options.years,
                                       implementations=options.implementations,
                                       experiments=options.experiments):
            profile = job["profile"]
            case = pin.get("profiles", {}).get(profile, {})
            if profile not in inputs:
                include = root / "include"
                source = consumer
                if case.get("implementation"):
                    include = catch_amalgamation(root, profile, case.get("adapted_sha256"))
                    source = install(root, profile + ".cpp", consumer_source(DATA, name, True))
                elif profile == "template-macro-renamed":
                    include = rename_template_macro(root, case["adapted_sha256"])
                require(tree_digest(include) == job["headers_sha256"]
                        and digest(source) == job["source_sha256"],
                        f"{name}/{profile}: consumer input mismatch")
                inputs[profile] = source, include
            source, include = inputs[profile]
            # The host checks spelling and include paths in the base language.
            ref = control(compiler, root, source, include, year, options, extra=job["flags"])
            ref["standard"] = f"c++{year}"
            result = check(binary, work, source, year, [include], job["expect"], options,
                           extra=job["flags"], resolution=case.get("resolution"))
            yield {**job, "control": ref, **result}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=ROOT / "build/bin")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--cache", type=Path, default=ROOT / "build/upstream")
    parser.add_argument("--fetch", action="store_true", help="download missing pinned inputs")
    parser.add_argument("--suite", choices=("all", "clang", "gcc", "libcxx", "library", "bootstrap"),
                        default="all", help="all includes the external inputs only")
    parser.add_argument("--standards", default="20,23,26", help="external editions (bootstrap is C++23)")
    parser.add_argument("--experiments", action="store_true",
                        help="also try pinned future issue profiles for C++26 library consumers")
    parser.add_argument("--implementations", action="store_true",
                        help="also compile the complete amalgamated Catch2 implementation")
    parser.add_argument("--bootstrap-target", choices=(bootstrap.LINUX, bootstrap.DARWIN,
                                                       *bootstrap.WINDOWS),
                        default=bootstrap.LINUX, help="target for native bootstrap objects")
    parser.add_argument("--bootstrap-sysroot", type=Path, dest="sysroot",
                        help="build native objects using a Linux sysroot or macOS SDK")
    parser.add_argument("--bootstrap-stages", type=int, choices=(1, 2, 3), default=1, dest="stages",
                        help="compile again with the previous stage on a matching host")
    parser.add_argument("--control", default="g++", help="native syntax-only compiler for consumers")
    parser.add_argument("--timeout", type=int, default=30)
    parser.add_argument("--memory-mib", type=int, default=1024)
    parser.add_argument("--filter", default="", help="regular expression selecting case or source IDs")
    parser.add_argument("--progress", type=int, default=0, metavar="N",
                        help="report every N observations on stderr")
    parser.add_argument("--strict", action="store_true", help="fail on any unmet expectation")
    options = parser.parse_args()
    options.pattern = re.compile(options.filter)
    require(options.progress >= 0, "negative progress interval")
    options.years = [int(s) for s in options.standards.split(",")]
    require(set(options.years) <= DRAFTS.keys() and len(set(options.years)) == len(options.years),
            "invalid standards")
    require(options.timeout > 0 and options.memory_mib > 0, "expected positive resource limits")
    pins = tomllib.loads((DATA / "manifest.toml").read_text())
    suites = list(pins) if options.suite == "all" else [options.suite]
    report = {"format": "cfcpp.upstream/1", "timeout_seconds": options.timeout,
              "memory_mib": options.memory_mib, "filter": options.filter,
              "memory_limit": limits.MEMORY_LIMIT,
              "pins": {s: pins[s] for s in suites if s in pins}}
    if options.suite != "bootstrap":
        report.update(years=options.years, input_sha256=tree_digest(DATA),
                      implementations=options.implementations, experiments=options.experiments,
                      requirements_sha256=digest(BASE / "requirements.toml"))
    rows = []
    stage = bootstrap.stage_directory(options)
    report["source_date_epoch"] = 0

    def collect(sequence):
        for row in sequence:
            rows.append(row)
            if options.progress and (len(rows) % options.progress == 0 or row["status"] == "ERROR"):
                update = {k: row[k] for k in ("suite", "id", "standard", "profile", "phase",
                                               "status", "identical") if k in row}
                print(json.dumps({"completed": len(rows), **update}), file=sys.stderr, flush=True)

    with TemporaryDirectory(prefix="cfcpp-audit-") as directory:
        work = Path(directory)
        binary, artifacts = snapshot_tools(options.bin.resolve(), work)
        report["snapshot_sha256"] = artifacts
        report["compiler"] = json.loads(subprocess.check_output([binary / "cfcpp", "--version", "--json"]))
        for suite in suites:
            if suite == "bootstrap":
                collect(bootstrap.sources(binary, work, ROOT, stage, options))
                report["source_sha256"] = tree_digest(work / "src")
                if stage:
                    outcome = bootstrap.link_stage(binary, work, stage, rows, options)
                    sysroot = str(options.sysroot) if options.sysroot else None
                    report["stage1"] = {"directory": str(stage), "sysroot": sysroot,
                                        **outcome}
                    print(json.dumps(report["stage1"])[:500], flush=True)
                    previous = list(rows)
                    for number in range(2, options.stages + 1):
                        if outcome["status"] != "PASS":
                            break
                        binary = stage / "bin"
                        require(digest(binary / tool_name("cfcpp")) == outcome["binary_sha256"] and
                                tree_digest(work / "src") == report["source_sha256"] and
                                tree_digest(work / "lib/cfcpp") == artifacts["library"],
                                "bootstrap inputs changed between stages")
                        stage = bootstrap.stage_directory(options, number)
                        start = len(rows)
                        collect(bootstrap.rebuild(binary, work, stage, previous, options, number))
                        previous = rows[start:]
                        outcome = bootstrap.link_stage(binary, work, stage, previous, options)
                        label = f"stage{number}"
                        report[label] = {"directory": str(stage), "sysroot": sysroot,
                                         "identical_objects": sum(r.get("identical", False)
                                                                  for r in previous),
                                         "object_count": len(previous), **outcome}
                        if "binary_sha256" in outcome:
                            before = report[f"stage{number - 1}"]["binary_sha256"]
                            report[label]["identical_binary"] = outcome["binary_sha256"] == before
                        print(json.dumps(report[label])[:500], flush=True)
            elif suite == "library":
                compiler = shutil.which(options.control)
                require(compiler, f"consumer control compiler unavailable: {options.control}")
                compiler = str(Path(compiler).absolute())
                banner = subprocess.check_output([compiler, "--version"], text=True, timeout=20)
                report["control"] = {"version": banner.splitlines()[0], "sha256": digest(Path(compiler))}
                collect(libraries(pins[suite], binary, work, options, compiler))
            else:
                collect(external(suite, pins[suite], binary, work, options))
        verify_snapshot(work, artifacts)
        if options.suite == "bootstrap":
            require(tree_digest(work / "src") == report["source_sha256"],
                    "bootstrap sources changed during execution")
    require(rows, "empty audit")
    if options.suite != "bootstrap":
        require(report["input_sha256"] == tree_digest(DATA) and
                report["requirements_sha256"] == digest(BASE / "requirements.toml"),
                "audit inputs changed during execution")
    counts = defaultdict(Counter)
    blockers = Counter()
    failed = False
    if stage:
        for number in range(1, options.stages + 1):
            outcome = report.get(f"stage{number}", {})
            failed |= outcome.get("status") == "ERROR"
            if options.strict:
                failed |= outcome.get("status") == "DIFF" or not outcome
                if number > 1:
                    failed |= (not outcome.get("identical_binary") or
                               outcome.get("identical_objects") != outcome.get("object_count"))
    for row in rows:
        label = row["suite"] + "/" + row["profile"]
        counts[label][row["status"]] += 1
        if row["status"] != "PASS":
            code = row.get("diagnostic", {}).get("code", row["status"])
            blockers[row["phase"] + "/" + code] += 1
            failed |= options.strict or row["status"] == "ERROR"
        if "control" in row:
            counts["library/control"][row["control"]["status"]] += 1
            failed |= row["control"]["status"] == "ERROR"
    report.update(counts=counts, blockers=blockers, results=rows)
    write(options.json, [json.dumps(report, indent=2), "\n"])
    print(json.dumps(counts), json.dumps(blockers), sep="\n")
    return int(failed)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, re.error, subprocess.SubprocessError, tarfile.TarError) as exc:
        sys.exit(f"audit failed / {exc}")
