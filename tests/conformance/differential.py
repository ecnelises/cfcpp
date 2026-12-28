#!/usr/bin/env python3
"""Compare reviewed cases across compilers using one frozen input and explicit profiles."""
import argparse
from contextlib import contextmanager
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp

from evidence import difference_counts, roles
from inventory import reviewed_cases, selected_cases
from run import arguments, counts, execute, reference_mode, write
from runner import limits
from runner.plan import BASE, DRAFTS, VM_MODES, load_cases, load_gaps, require
from runner.snapshot import digest, snapshot

EDG_ENV = ("EDG_USE_SYSTEM_HEADERS", "EDG_GCC_INCL_SCRAPE", "EDG_GCC_CINCL_SCRAPE",
           "EDG_GCC_VER_SCRAPE")


@contextmanager
def reference_environment(profile):
    # The EDG GNU configuration is supplied by the caller. Keep strict ISO
    # mode independent of those scraped paths, even in the same comparison.
    saved = {key: os.environ.pop(key) for key in EDG_ENV
             if profile == "edg" and key in os.environ}
    try:
        yield
    finally:
        os.environ.update(saved)


def environment(compiler, kind, flags):
    if kind == "msvc":
        return {"target": os.environ.get("VSCMD_ARG_TGT_ARCH"),
                "toolset": os.environ.get("VCToolsVersion"),
                "sdk": os.environ.get("WindowsSDKVersion"),
                "include_search_cxx20": os.environ.get("INCLUDE", "").split(os.pathsep)}
    if kind == "edg":
        return {"base": os.environ.get("EDG_BASE"), "sdk": os.environ.get("SDKROOT"),
                "system_headers": {key: os.environ[key] for key in EDG_ENV if key in os.environ}}

    def query(*args):
        p = limits.capture([compiler, *flags, *args], data=b"", env=dict(os.environ, LC_ALL="C"))
        return p if not p.returncode else None

    def value(flag):
        p = query(flag)
        return (os.fsdecode(p.stdout).strip() or None) if p else None

    probe = query("-std=c++20", "-v", "-E", "-x", "c++", "-")
    paths = []
    if probe:
        section = os.fsdecode(probe.stderr).partition("#include <...> search starts here:")[2]
        paths = [str(Path(line.strip()).resolve()) for line in
                 section.partition("End of search list.")[0].splitlines() if line.strip()]
    return {"target": value("-dumpmachine"), "sysroot": value("-print-sysroot"),
            "sdk": os.environ.get("SDKROOT"), "include_search_cxx20": paths}


def edg_gnu_flags(env):
    # cpfe does not read the eccp shell configuration. Translate the
    # configured compiler version and ordered system search paths explicitly.
    version = env.get("EDG_GCC_VER_SCRAPE", "")
    directories = env.get("EDG_GCC_INCL_SCRAPE", "").split(os.pathsep)
    if (env.get("EDG_USE_SYSTEM_HEADERS") != "1" or not version.isdecimal()
            or not all(Path(path).is_absolute() and Path(path).is_dir() for path in directories)):
        return []
    return ["--g++", f"--gnu_version={version}",
            *(arg for directory in directories for arg in ("--sys_include", directory))]


def profiles(options):
    yield "gcc", options.gcc, "gnu", []
    yield "clang", options.clang, "gnu", []
    yield "edg", options.edg, "edg", []
    if options.msvc:
        yield "msvc", options.msvc, "msvc", []
    if options.libcxx:
        yield "clang-libcxx", options.clang, "gnu", ["-stdlib=libc++"]
    if options.edg_gnu:
        yield "edg-gnu", options.edg, "edg", edg_gnu_flags(os.environ)


def join(report, rows, name, reference):
    """Do not align by array position. Checked-only modes have no reference row."""
    pending = {key for key, row in rows.items() if not reference or row["mode"] not in VM_MODES}
    for result in report["results"]:
        key = result["id"], result["standard"]
        require(key in pending and rows[key]["source_sha256"] == result["source_sha256"]
                and rows[key]["unit_sha256"] == result["unit_sha256"],
                f"{name}: unexpected or changed result {key}")
        pending.remove(key)
        fields = ("status", "phase", "detail", "code", "engine", "reference_mode",
                  "reference_diagnostic", "expect")
        rows[key]["observations"][name] = {k: result[k] for k in fields if result.get(k)}
    require(not pending, f"{name}: missing observations")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=BASE.parents[1] / "build/bin")
    parser.add_argument("--json", type=Path, required=True)
    parser.add_argument("--filter", help="regex on case IDs, default is reviewed evidence only")
    parser.add_argument("--gcc", default="g++")
    parser.add_argument("--clang", default="clang++")
    parser.add_argument("--edg", default=os.environ.get("CPFE", "cpfe"))
    parser.add_argument("--msvc", metavar="CL", help="also compare MSVC in a developer shell")
    parser.add_argument("--libcxx", action="store_true", help="add Clang with -stdlib=libc++")
    parser.add_argument("--edg-gnu", action="store_true", help="also use EDG with system GCC headers")
    parser.add_argument("--reference-draft", action="store_true", help="compare provisional C++26")
    parser.add_argument("--strict", action="store_true", help="fail on reference differences or skips")
    parser.add_argument("-j", "--jobs", type=int, default=1,
                        help="workers for cfcpp and native Windows MSVC checks (default 1)")
    parser.add_argument("--timeout", type=int, default=60)
    parser.add_argument("--progress", type=int, default=0,
                        help="emit a progress record every N observations per profile")
    parser.add_argument("--raw-directory", type=Path,
                        help="save completed per-profile reports even if a later profile fails")
    options = parser.parse_args()
    require(1 <= options.jobs <= 64 and options.timeout > 0, "invalid job count or timeout")
    require(options.progress >= 0, "negative progress interval")
    cases, lookup = load_cases()
    gaps = load_gaps(cases)
    manifest = digest(BASE / "requirements.toml")
    claims = reviewed_cases(cases, lookup, {})
    mapping = roles(claims)
    cases = selected_cases(cases, lookup, options.filter)
    require(cases, "no matching cases")
    years = sorted({case.year for case in cases})
    failed = False
    rows, compilers = {}, {}
    with TemporaryDirectory(prefix="cfcpp-comparison-") as directory:
        work = Path(directory)
        binary, frozen, hashes = snapshot(options.bin.resolve(), cases, work)
        output = work
        if options.raw_directory:
            require(options.raw_directory.resolve() != options.json.resolve(),
                    "raw directory must differ from the comparison output")
            options.raw_directory.mkdir(parents=True, exist_ok=True)
            output = Path(mkdtemp(prefix="comparison-", dir=options.raw_directory))
            print("Profile reports", output, flush=True)
        for case in frozen:
            key = case.id, f"c++{case.year}"
            rows[key] = {"id": case.id, "standard": key[1], "draft": DRAFTS[case.year],
                         "mode": case.mode, "clauses": list(case.clauses),
                         "source_sha256": case.sha256, "unit_sha256": dict(case.units),
                         "requirements": mapping[key], "observations": {}}

        def run(name, extra):
            print(f"Comparing {name}", flush=True)
            settings = arguments().parse_args(["--targets", "vm", "--levels", "0",
                                               "--timeout", str(options.timeout),
                                               "-j", str(options.jobs), *extra])
            settings.progress = options.progress
            settings.json = output / f"{name}.json"
            code = execute(settings, frozen, gaps, binary, lookup, [0], years, hashes)
            report = json.loads(settings.json.read_bytes())
            join(report, rows, name, bool(settings.reference))
            return code, report

        code, baseline = run("cfcpp", ["--strict"])
        failed |= bool(code)
        compilers["cfcpp"] = {"compiler": baseline["compiler"], "counts": baseline["counts"],
                              "target": "vm", "optimization": 0}
        del baseline
        for name, program, kind, flags in profiles(options):
            compiler = shutil.which(program)
            if all(c.mode in VM_MODES for c in frozen):
                compilers[name] = {"status": "not-applicable", "reason": "checked-only modes"}
                continue
            missing = ""
            if not compiler:
                missing = f"{program} unavailable"
            elif name == "edg-gnu" and not flags:
                missing = "EDG system header configuration unavailable"
            if missing:
                print("SKIP", name, missing)
                compilers[name] = {"status": "unavailable", "reason": missing}
                failed |= options.strict
                continue
            with reference_environment(name):
                before = digest(Path(compiler))
                metadata = environment(compiler, kind, flags)
                extra = ["--reference", compiler, "--reference-kind", kind, "--reference-only",
                         *("--reference-arg=" + arg for arg in flags)]
                if options.reference_draft:
                    extra.append("--reference-draft")
                code, data = run(name, extra)
            require(data["reference_sha256"] == before, f"{name}: compiler changed")
            metadata.update({k: v for k, v in data.items() if k.startswith(("reference", "edg_"))
                             and k != "references"})
            metadata.update(status="measured", counts=data["counts"], editions={},
                            differences=difference_counts(data["results"]))
            for year in years:
                features = data["reference_features"][str(year)]
                group = [r for r in data["results"] if r["standard"] == f"c++{year}"]
                metadata["editions"][f"c++{year}"] = {"mode": reference_mode(year, features),
                                                       "counts": counts(group),
                                                       "differences": difference_counts(group)}
            compilers[name] = metadata
            failed |= bool(data["counts"]["ERROR"] or
                           (options.strict and (code or data["counts"]["SKIP"])))
            del data
    require(manifest == digest(BASE / "requirements.toml"), "review changed during comparison")
    report = {"format": "cfcpp.differential/1", "snapshot_sha256": hashes,
              "requirements_sha256": manifest, "profiles": compilers,
              "filter": options.filter, "reference_draft": options.reference_draft,
              "results": list(rows.values())}
    write(options.json, [json.dumps(report, indent=2), "\n"])
    return int(failed)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, re.error, subprocess.SubprocessError) as exc:
        sys.exit(f"comparison failed / {exc}")
