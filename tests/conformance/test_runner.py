"""Regression tests for the test oracles themselves."""
from dataclasses import replace
from concurrent.futures import ThreadPoolExecutor
from io import BytesIO, StringIO
import json
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
import tarfile
import time
import tomllib
from types import SimpleNamespace
import hashlib
from runner import audit, bootstrap, edg, limits, links, msvc
from runner.parallel import bounded_map
from runner.snapshot import (TOOLS, alias_tool, copy_inputs, digest, snapshot, tool_name,
                             tree_digest, verify_snapshot)
from subprocess import CompletedProcess
import unittest
from unittest.mock import patch
import xml.etree.ElementTree as ET

import evidence
import review_page
from inventory import (edition, fixture_matrix, observations, probe_translation, requirements, reviewed_cases,
                       selected_cases)
from source_coverage import summarize
from differential import edg_gnu_flags, join, reference_environment
from runner.pins import consumer_jobs, consumer_profiles
from upstream import (DATA, cached, catch_amalgamation, expectation,
                      rename_template_macro, unpack)
from runner.audit import verdict as audit_verdict
from runner.execute import (Invocation, Translation, Verdict, compare, diagnostic,
                            native_command, negative_reference, outcome, run_one, runtime_dir)
from runner.plan import Case, Gap, load_cases, load_gaps, VM_MODES
from run import (counts, junit, probe_reference, progress, schedule, sweeps, runtime_roots,
                 report_row, reference_mode, reference_skip, worker_count, write)


class TestHarness(unittest.TestCase):
    def setUp(self):
        self.case = Case("suite/example", Path("fixture.cpp"), "", "unit test", 20, "diagnose",
                         ("dcl.pre",), "E.static_assert", 7, 3)
        self.record = {"code": self.case.code, "severity": "error", "message": "assertion failed",
                       "location": {"file": "fixture.cpp", "line": 7, "column": 3}}

    def verdict(self, data, rc=1):
        p = CompletedProcess([], rc, b"", data)
        return diagnostic(p, "check", self.case, True).status

    def test_canonical_runtime_directory(self):
        with TemporaryDirectory() as temp:
            parent = Path(temp) / "MixedCase"
            parent.mkdir()
            alias = parent / ".." / "MixedCase"
            if (parent / ".." / "mixedcase").is_dir():
                alias = parent / ".." / "mixedcase"
            cwd = runtime_dir(alias)
            self.assertTrue(cwd.is_dir())
            # WindowsPath equality would ignore spelling differences.
            self.assertEqual(str(cwd), str((parent / "runtime").resolve(strict=True)))
            self.assertEqual(list(cwd.iterdir()), [])

    def test_odr_comparison(self):
        self.case = replace(self.case, code="E.odr.ifndr.lookup", clauses=("basic.def.odr",),
                            units=(("other.cc", "a" * 64),))
        self.assertIn("no diagnostic required", reference_skip(self.case, {"__cplusplus": 202002}))
        self.record.update(code=self.case.code, notes=[{"location": {"file": "other.cc", "line": 2}}])
        self.assertEqual(self.verdict(json.dumps(self.record).encode()), "FAIL")
        self.record["behavior"] = "ill-formed-no-diagnostic-required"
        self.assertEqual(self.verdict(json.dumps(self.record).encode()), "PASS")
        self.record["notes"][0]["location"]["file"] = "unrelated.cc"
        self.assertEqual(self.verdict(json.dumps(self.record).encode()), "FAIL")

    def test_odr_layout(self):
        self.case = replace(self.case, code="E.odr.layout", clauses=("basic.def.odr",),
                            units=(("other.cc", "a" * 64),))
        self.assertFalse(self.case.ifndr)
        self.assertIn("layout", reference_skip(self.case, {"__cplusplus": 202002}))
        self.record.update(code=self.case.code)
        self.assertEqual(self.verdict(json.dumps(self.record).encode()), "FAIL")
        self.record["notes"] = [{"location": {"file": "other.cc", "line": 2}}]
        self.assertEqual(self.verdict(json.dumps(self.record).encode()), "PASS")

    def test_filesystem_privileges(self):
        with patch.object(Path, "symlink_to") as sym, patch.object(Path, "hardlink_to") as hard:
            self.assertEqual(links.denied_links(), ())
            denied = OSError("access denied")
            denied.winerror = 5
            privilege = OSError("privilege not held")
            privilege.winerror = 1314
            sym.side_effect = privilege
            self.assertEqual(links.denied_links(), ("symlink",))
            hard.side_effect = denied
            self.assertEqual(links.link_defines(links.denied_links()),
                             ["-DTEST_DENY_SYMLINK", "-DTEST_DENY_HARDLINK"])
            sym.side_effect = denied
            with self.assertRaises(OSError):
                links.denied_links()
            sym.side_effect = None
            hard.side_effect = privilege
            with self.assertRaises(OSError):
                links.denied_links()

    def test_filesystem_plan(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            path = root / "suite/links.cpp"
            path.parent.mkdir()
            source = ('/* cf-test\npurpose = "probe the link privileges"\n'
                      'clauses = ["fs.op.create.symlink"]\nmode = "run"\nresult = 42\n'
                      'hosted = true\nfilesystem_links = true\n*/\nint main(){return 42;}\n')
            for invalid in (source.replace("hosted = true", "hosted = false"),
                            source.replace("fs.op.create.symlink", "dcl.pre"),
                            source.replace("filesystem_links = true", "filesystem_links = 1")):
                path.write_text(invalid)
                with self.assertRaisesRegex(ValueError, "filesystem_links"):
                    load_cases(root)
            path.write_text(source)
            self.assertTrue(load_cases(root)[0][0].filesystem_links)

    def test_constexpr_call_chain(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            path = root / "suite/call.cpp"
            path.parent.mkdir()
            source = ('/* cf-test\npurpose = "check callee and caller locations"\n'
                      'clauses = ["expr.const"]\nmode = "diagnose"\ncode = "E.constexpr"\n'
                      '*/\nconstexpr int f(int &x) { return x; } // cf-fail\n'
                      'void g(int &x) { static_assert(f(x) == 42); } // cf-call\n')
            for invalid in [source + "// cf-call\n", source.replace("cf-fail", "other"),
                            source.replace("E.constexpr", "E.parse")]:
                path.write_text(invalid)
                with self.assertRaises(ValueError):
                    load_cases(root)
            path.write_text(source)
            case = load_cases(root)[0][0]
            self.assertEqual((case.line, case.reference_line), (7, 8))
            self.case = replace(case, path=Path("fixture.cpp"))
            self.record["code"] = case.code
            self.assertEqual(self.verdict(json.dumps(self.record).encode()), "FAIL")
            note = {"message": "in call to 'f'", "location": dict(self.record["location"], line=8)}
            self.record["notes"] = [note]
            self.assertEqual(self.verdict(json.dumps(self.record).encode()), "PASS")
            note["location"]["file"] = "other.cpp"
            self.assertEqual(self.verdict(json.dumps(self.record).encode()), "FAIL")
            self.record["notes"] = [{}]
            self.assertEqual(self.verdict(json.dumps(self.record).encode()), "ERROR")

    def test_emulator_imports_keep_snapshot_immutable(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            models = root / "models"
            models.mkdir()
            (models / "runtime_model.py").write_text("status = 42\n", encoding="utf-8")
            (models / "emulate.py").write_text(
                "import runtime_model, sys\nprint(runtime_model.status, sys.dont_write_bytecode)\n",
                encoding="utf-8")
            with patch("runner.execute.importlib.util.find_spec", return_value=object()):
                cmd, reason = native_command("x86_64-linux", "aarch64-darwin",
                                             root / "app", None, models)
            self.assertFalse(reason)
            result = subprocess.run(cmd, cwd=root, check=True, capture_output=True, text=True, timeout=10)
            self.assertEqual(result.stdout.strip(), "42 True")
            self.assertEqual(sorted(p.name for p in models.iterdir()), ["emulate.py", "runtime_model.py"])

    def test_snapshot_tree_digest(self):
        with TemporaryDirectory() as work:
            source, destination = Path(work) / "inputs", Path(work) / "frozen"
            (source / "empty").mkdir(parents=True)
            for number in reversed(range(25)):
                path = source / ("Z" if number % 3 else "a") / f"unit{number}.cc"
                path.parent.mkdir(exist_ok=True)
                path.write_bytes(bytes([number]) * number + b"\r\n")
            (source / "a-b").write_bytes(b"")
            copy_inputs(source, destination)
            self.assertTrue((destination / "empty").is_dir())
            # Compute the serialized digest independently, in Path order.
            expected = hashlib.sha256()
            indexed = {}
            for path in sorted(source.rglob("*")):
                if path.is_file():
                    relative = path.relative_to(source)
                    value = hashlib.sha256(path.read_bytes())
                    expected.update(relative.as_posix().encode() + b"\0" + value.digest())
                    indexed[destination / relative] = value.hexdigest()
            hashes = {}
            self.assertEqual(tree_digest(destination, file_hashes=hashes), expected.hexdigest())
            self.assertEqual(hashes, indexed)
            with patch("runner.snapshot.digest", side_effect=OSError("read failed")):
                with self.assertRaisesRegex(OSError, "read failed"):
                    tree_digest(destination)
            with patch("runner.snapshot.shutil.copy", side_effect=OSError("copy failed")):
                with self.assertRaisesRegex(OSError, "copy failed"):
                    copy_inputs(source, Path(work) / "broken")

    def test_snapshot_isolated(self):
        with TemporaryDirectory() as work:
            prefix = Path(work)
            source = prefix / "install/bin"
            source.mkdir(parents=True)
            (source / tool_name("cfcpp")).write_bytes(b"first compiler")
            archive = Path("cfcpp-imports/x64/kernel32.lib")
            (source / archive).parent.mkdir(parents=True)
            (source / archive).write_bytes(b"first imports")
            for name in TOOLS[1:]:
                alias_tool(source / tool_name("cfcpp"), source / tool_name(name))
            headers = prefix / "install/lib/cfcpp/c++/include"
            headers.mkdir(parents=True)
            (headers / "string").write_bytes(b"first header")
            base = prefix / "tests/conformance"
            (base / "cases").mkdir(parents=True)
            for file in ("emulate.py", "runtime_model.py", "stdio_model.py",
                         "filesystem_model.py", "thread_model.py"):
                (base.parent / file).write_bytes(b"test model")
            for file in ("clauses.tsv", "gaps.toml"):
                (base / file).write_bytes(b"data")
            file = base / "cases/valid.cpp"
            file.write_bytes(b"first case")
            unit = file.parent / "units/extra.cc"
            unit.parent.mkdir()
            unit.write_bytes(b"helper")
            other = file.parent / "unselected.cpp"
            other.write_bytes(b"sibling")
            old = 946684800
            for path in (source / tool_name("cfcpp"), headers / "string", file, base.parent / "emulate.py"):
                os.utime(path, (old, old))
            (source / tool_name("cfcpp")).chmod(0o755)
            case = replace(self.case, path=file, sha256=digest(file),
                           units=(("units/extra.cc", digest(unit)),))
            root = prefix / "snapshot"
            root.mkdir()
            binary, frozen, hashes = snapshot(source, [case], root, base)
            for path in (binary / tool_name("cfcpp"), root / "lib/cfcpp/c++/include/string",
                         frozen[0].path, root / "models/emulate.py"):
                self.assertGreater(path.stat().st_mtime, old)
            self.assertTrue(os.access(binary / tool_name("cfcpp"), os.X_OK))
            (base.parent / "emulate.py").write_bytes(b"changed test model")
            self.assertEqual((root / "models/emulate.py").read_bytes(), b"test model")
            (source / tool_name("cfcpp")).write_bytes(b"second compiler")
            (source / archive).write_bytes(b"second imports")
            self.assertEqual((binary / archive).read_bytes(), b"first imports")
            (headers / "string").write_bytes(b"second header")
            file.write_bytes(b"second case")
            self.assertEqual((binary / tool_name("cfcpp-fe")).read_bytes(), b"first compiler")
            self.assertEqual((root / "lib/cfcpp/c++/include/string").read_bytes(), b"first header")
            self.assertEqual(frozen[0].path.read_bytes(), b"first case")
            self.assertEqual(hashes["tools"]["cfcpp-vm"], hashes["tools"]["cfcpp"])
            verify_snapshot(root, hashes)
            sibling = frozen[0].path.parent / other.name
            sibling.write_bytes(b"changed sibling")
            with self.assertRaisesRegex(ValueError, "snapshot inputs changed: cases"):
                verify_snapshot(root, hashes)
            sibling.write_bytes(other.read_bytes())
            verify_snapshot(root, hashes)
            (binary / archive).write_bytes(b"modified imports")
            with self.assertRaisesRegex(ValueError, "snapshot inputs changed: bin/cfcpp-imports"):
                verify_snapshot(root, hashes)
            (binary / archive).write_bytes(b"first imports")
            frozen[0].path.unlink()
            with self.assertRaisesRegex(ValueError, "snapshot inputs changed: cases"):
                verify_snapshot(root, hashes)
            second = prefix / "new"
            second.mkdir()
            with self.assertRaisesRegex(ValueError, "source changed during setup"):
                snapshot(source, [case], second, base)
            third = prefix / "newer"
            third.mkdir()
            file.write_bytes(b"first case")
            unit.write_bytes(b"modified helper")
            with self.assertRaisesRegex(ValueError, "translation unit changed during setup"):
                snapshot(source, [case], third, base)

    def test_inventory_counts_only_matched_vm_results(self):
        cases = [self.case, replace(self.case, id="other/missing", mode="run")]
        hashes = {"tools": {"cfcpp": "version"}, "library": "headers", "cases": "tree"}
        index = {"dcl.pre": "1", "dcl.attr": "2"}
        row = report_row(Invocation(self.case, "vm", None), Verdict("FAIL", "check"), {20: index})
        with TemporaryDirectory() as work:
            report = Path(work) / "sample.json"
            def save(*rows, snapshot=hashes):
                report.write_text(json.dumps({"format": "cfcpp.tests/1", "snapshot_sha256": snapshot,
                                              "results": rows}))
            save(row, dict(row, target="aarch64-darwin"), dict(row, role="reference"),
                 dict(row, optimization=2))
            results = observations([report], cases, hashes)
            info = edition(20, index, cases, {}, results)
            self.assertEqual(info["clause_counts"], {"dcl.pre": 2, "dcl.attr": 0})
            self.assertEqual(info["vm_O0"], {"FAIL": 1, "UNMEASURED": 1})
            self.assertEqual(info["vm_O0_by_suite"]["other"], {"UNMEASURED": 1})
            with self.assertRaisesRegex(ValueError, "repeated"):
                observations([report, report], cases, hashes)
            for key in hashes:
                save(row, snapshot={**hashes, key: "stale"})
                with self.assertRaisesRegex(ValueError, "different"):
                    observations([report], cases, hashes)
            for change in ({"source_sha256": "changed"}, {"unit_sha256": {"a.cc": "changed"}},
                           {"standard": "c++26"}, {"mode": "run"}, {"status": "UNKNOWN"}):
                save(dict(row, **change))
                with self.assertRaises(ValueError):
                    observations([report], cases, hashes)

    def test_requirement_evidence(self):
        cases = [self.case, replace(self.case, year=26, mode="run", code="", result=42)]
        lookup = {20: {"dcl.pre": "1"}, 26: {"dcl.pre": "2"}}
        rule = dict(clause="dcl.pre", claim="Edition change", support="partial",
                    years=[20, 26], difference=[self.case.id])
        results = {(self.case.id, "n5050"): "PASS"}

        def evaluate(**changes):
            return requirements({"rule": dict(rule, **changes)}, cases, lookup, results)["rule"]

        row = evaluate()
        self.assertEqual(row["review"], "partial")
        old, new = [e["evidence"][0] for e in row["editions"].values()]
        self.assertEqual(old["vm_O0"], "UNMEASURED")
        self.assertEqual(old["expected"]["code"], self.case.code)
        self.assertEqual(new["vm_O0"], "PASS")
        self.assertEqual(new["expected"], {"mode": "run", "result": 42})
        for change in [dict(positive=[self.case.id]), dict(support="PASS"), dict(years=[20]),
                       dict(difference=["unknown"]), dict(difference=[]), dict(clause="bad"),
                       dict(difference=[], negative=[self.case.id]), dict(years=[20, 20])]:
            with self.subTest(change=change), self.assertRaises(ValueError):
                evaluate(**change)

    def test_translation_probes(self):
        probe = {"source": "auto x = f();", "code": "E.lookup.name", "line": 1}
        rule = dict(clause="dcl.pre", claim="Lookup", support="unimplemented", years=[20],
                    probe=probe)
        def review(**changes):
            return requirements({"r": dict(rule, **changes)}, [], {20: {"dcl.pre": "1"}}, {})
        self.assertEqual(review()["r"]["probe"], probe)
        for changes in (dict(support="implemented"), dict(probe={"source": ""}),
                        dict(probe=dict(probe, line=2)), dict(probe=dict(probe, line=True))):
            with self.assertRaises(ValueError):
                review(**changes)
        with patch("inventory.subprocess.run") as check:
            p = check.return_value
            p.returncode = 1
            diagnostic = {"severity": "error", "location": {"file": "-", "line": 1},
                          "code": "E.lookup.name"}
            p.stderr = json.dumps(diagnostic)
            self.assertFalse(probe_translation(Path(), 20, probe)["needs_review"])
            p.stderr = json.dumps(dict(diagnostic, code="E.parse"))
            self.assertTrue(probe_translation(Path(), 20, probe)["needs_review"])
            p.returncode = -9
            with self.assertRaises(ValueError):
                probe_translation(Path(), 20, probe)
            p.returncode = 0
            p.stdout = json.dumps({"format": "cfcpp.check/1", "draft": "n4861",
                                   "standard": "c++20", "target": "vm",
                                   "sources": [{"status": "accepted"}]})
            self.assertEqual(probe_translation(Path(), 20, probe),
                             {"accepted": True, "needs_review": True})

    def test_fixture_matrix(self):
        old, new = self.case, replace(self.case, year=26, mode="run", result=42, code="")
        unreviewed = replace(self.case, id="suite/unreviewed")
        cases = [old, new, unreviewed]
        lookup = {20: {"dcl.pre": "1", "other": "3"}, 26: {"dcl.pre": "2"}}
        rule = dict(clause="dcl.pre", claim="Edition change", support="partial",
                    by_year={"cxx26": "implemented"}, years=[20, 26], difference=[old.id])
        claims = requirements({"one": rule}, cases, lookup, {})
        rows = fixture_matrix(cases, claims, {(old.id, "n4861"): "PASS"})
        self.assertTrue(rows[old.id]["edition_difference"])
        self.assertFalse(rows[unreviewed.id]["edition_difference"])
        editions = rows[old.id]["editions"]
        self.assertEqual(editions["c++20"]["expected"]["line"], old.line)
        self.assertEqual(editions["c++20"]["polarity"], "negative")
        self.assertEqual(editions["c++20"]["vm_O0"], "PASS")
        self.assertEqual(editions["c++26"]["polarity"], "positive")
        self.assertEqual(editions["c++26"]["vm_O0"], "UNMEASURED")
        self.assertEqual(editions["c++26"]["claims"]["one"]["review"], "implemented")
        self.assertEqual(claims["one"]["editions"]["c++26"]["roles"]["difference"], 1)
        self.assertFalse(rows[unreviewed.id]["editions"]["c++20"]["claims"])
        info = edition(20, lookup[20], [old, unreviewed], {}, {}, claims)
        self.assertEqual(info["requirement_counts"]["partial"], 1)
        self.assertEqual(info["unreviewed_clauses"], ["other"])
        for overrides in ({"cxx23": "partial"}, {"cxx26": "PASS"}, 42):
            with self.assertRaises(ValueError):
                requirements({"rule": dict(rule, by_year=overrides)}, cases, lookup, {})
        with self.assertRaisesRegex(ValueError, "no edition difference"):
            requirements({"rule": rule}, [old, replace(old, year=26, line=9)], lookup, {})

    def test_review_page(self):
        case = replace(self.case, purpose='A < B & "</script><img src=x>"')
        cases = [case]
        rule = dict(clause="dcl.pre", claim='Read "T" & <U>', support="partial",
                    years=[20], negative=[case.id])
        lookup = {year: {"dcl.pre": "1"} for year in (20, 23, 26)}
        claims = requirements({"one": rule}, cases, lookup, {})
        record = claims["one"]["editions"]["c++20"]
        self.assertEqual(review_page.flags(record), ["unmeasured"])
        refs = {"ref": {"status": "FAIL", "reference_diagnostic": {"match": "different-line"}}}
        record["evidence"][0]["comparison"] = refs
        self.assertEqual(review_page.flags(record),
                         ["attention", "ref-different-line", "reference", "unmeasured"])
        record["upstream"] = [dict(suite="gcc", profile="original", id="input.C",
                                  status="PASS", expected={"check": True})]
        info = {}
        for year in lookup:
            data = edition(year, lookup[year], cases if year == 20 else [], {}, {}, claims)
            info[f"c++{year}"] = dict(data, headers={"accepted": 1, "total": 2})
        report = dict(editions=info, requirements=claims, requirements_sha256="m",
                      snapshot_sha256=dict(tools={"cfcpp": "c"}, cases="cases", library="lib"))
        page = "".join(review_page.render(report, cases))
        self.assertEqual(page, "".join(review_page.render(report, cases)))
        self.assertNotIn("<img", page)
        self.assertNotIn("<script src=", page)
        self.assertIn("&lt;/script&gt;", page)
        self.assertIn("Read &quot;T&quot; &amp; &lt;U&gt;", page)
        self.assertIn('id="claim-one"', page)
        self.assertIn("different-line", page)
        self.assertIn("input.C", page)
        self.assertIn('data-review="partial"', page)
        self.assertIn("1 unmeasured fixture", page)
        self.assertEqual(review_page.totals({"PASS": 2, "SKIP": 3, "FAIL": 1}), "2 / 3 pass")
        rates = review_page.audit_counts({"PASS": 2, "SKIP": 3, "FAIL": 1, "ERROR": 2})
        for label in ("2 pass", "3 skipped", "1 different", "2 errors"):
            self.assertIn(label, rates)
        self.assertEqual(review_page.audit_counts({"PASS": 0}), "No observations")

    def test_inventory_coverage(self):
        hashes = {"tools": {"cfcpp": "a" * 64}, "cases": "tree"}
        inputs = dict(hashes, tools={"cfcpp": "b" * 64})
        with TemporaryDirectory() as work:
            root = Path(work) / "src"
            root.mkdir()
            (root / "file.cpp").write_text("int f() { return 1; }")
            stats = dict(lines=dict(covered=1, count=2), branches=dict(covered=0, count=0))
            group = dict(totals=stats, files={"src/file.cpp": stats})
            observations = dict.fromkeys(evidence.STATUSES, 0)
            observations["PASS"] = 1
            suite = self.case.id.split("/")[0]
            item = dict(group, case_files=1, observations=observations)
            report = dict(format="cfcpp.coverage/1", requirements_sha256="m", snapshot_sha256=inputs,
                          source_sha256=evidence.tree_digest(root), level=0, selection="all", filter="",
                          targets="vm", strict_pass=True, llvm_cov="LLVM", combined=group, suites={suite: item})
            path = Path(work) / "coverage.json"

            def read(**changes):
                path.write_text(json.dumps(dict(report, **changes)))
                return evidence.coverage(path, [self.case], {}, hashes, "m", root)

            summary = read()
            self.assertEqual(summary["combined"], stats)
            self.assertEqual(summary["instrumented_sha256"], "b" * 64)
            self.assertEqual(summary["suites"][suite]["observations"]["PASS"], 1)
            page = "".join(review_page.coverage(summary))
            self.assertIn("1 / 2 · 50.0%", page)
            self.assertIn("No mapped sites", page)
            for changed in (dict(source_sha256="stale"), dict(requirements_sha256="old"),
                            dict(snapshot_sha256=dict(inputs, cases="stale")), dict(level=1),
                            dict(strict_pass=False), dict(targets="vm,host"), dict(suites={}),
                            dict(combined=dict(group, files={"../file.cpp": stats})),
                            dict(combined=dict(group, totals=dict(stats, lines=dict(covered=0, count=2)))),
                            dict(suites={suite: dict(item, case_files=0)})):
                with self.assertRaises(ValueError):
                    read(**changed)
            (root / "file.cpp").write_text("int f() { return 2; }")
            with self.assertRaisesRegex(ValueError, "different compiler sources"):
                read()

    def test_inventory_upstream(self):
        hashes = {"tools": {"cfcpp": "v1"}, "library": "tree", "cases": "cases"}
        with TemporaryDirectory() as work:
            root = Path(work)
            data = root / "upstream"
            data.mkdir()
            manifest = data / "manifest.toml"
            manifest.write_text('[clang]\ntest = []\n[gcc]\ntest = []\n[libcxx]\n'
                                'support = {file = "common.h"}\n[[libcxx.test]]\n'
                                'path = "test/probe.cpp"\nsha256 = "fixture"\n'
                                'requirement = "one"\nresult = 0\n')
            report = root / "audit.json"

            def reviewed():
                return {"one": {"clause": "dcl.pre", "editions": {
                    f"c++{year}": {"review": "partial"} for year in (20, 23, 26)}}}

            pins = tomllib.loads(manifest.read_text())
            plan = evidence.external_plan(pins, reviewed())
            self.assertEqual(len(plan), 6)
            key = ("libcxx", "probe.cpp", "c++20")
            raw = dict(plan[(*key, "original")], phase="preprocess", status="DIFF",
                       diagnostic=dict(code="E.cpp", location=dict(file="libcxx/common.h", line=3)))
            adapted = dict(plan[(*key, "intrin-declaration")], phase="vm", status="PASS",
                           execution=dict(result=0, stdout="", stderr=""))
            record = dict(format="cfcpp.upstream/1", input_sha256=evidence.tree_digest(data),
                          requirements_sha256="m", pins={"libcxx": pins["libcxx"]},
                          snapshot_sha256=dict(tools=hashes["tools"], library="tree"),
                          years=[20], filter="", results=[adapted, raw])
            report.write_text(json.dumps(record))
            claims = reviewed()
            summary = evidence.upstream([report], claims, hashes, "m", data)
            editions = claims["one"]["editions"]
            self.assertEqual(editions["c++20"]["review"], "partial")
            self.assertEqual([r["status"] for r in editions["c++20"]["upstream"]], ["DIFF", "PASS"])
            self.assertEqual(summary["editions"]["c++26"]["libcxx/original"]["UNMEASURED"], 1)
            with self.assertRaisesRegex(ValueError, "repeated"):
                evidence.upstream([report, report], reviewed(), hashes, "m", data)
            for diff in [dict(results=[raw]), dict(results=[raw, raw]),
                         dict(results=[raw, dict(adapted, source_sha256="old")]),
                         dict(results=[raw, dict(adapted, expect={"result": 1})]),
                         dict(results=[raw, dict(adapted, status="DIFF")]),
                         dict(results=[dict(raw, status="PASS"), adapted]),
                         dict(input_sha256="old"), dict(snapshot_sha256={}),
                         dict(years=[23]), dict(requirements_sha256="old")]:
                report.write_text(json.dumps(dict(record, **diff)))
                with self.assertRaises(ValueError):
                    evidence.upstream([report], reviewed(), hashes, "m", data)

    def test_inventory_library_only(self):
        pins = tomllib.loads((DATA / "manifest.toml").read_text())
        hashes = {"tools": {"cfcpp": "tool"}, "library": "lib"}
        control = dict(status="PASS", standard="c++26")
        compiler = dict(version="<compiler>", sha256="4" * 64)
        rows = []
        for name in ("fmt", "catch2", "range-v3", "json"):
            for year, job in consumer_jobs(name, pins["library"][name], DATA, [26],
                                           experiments=True, implementations=True):
                self.assertEqual(year, 26)
                if "result" in job["expect"]:
                    run = dict(standard=job["standard"], result=0, stderr="",
                               stdout=job["expect"].get("stdout", ""))
                    if job["standard"] == "future":
                        run.update(base_standard="c++26", base_draft="n5050", proposals=[],
                                   resolutions=job["resolutions"])
                    rows.append(dict(job, phase="vm", status="PASS", execution=run, control=control))
                else:
                    rows.append(dict(job, phase="translation", status="PASS", control=control))
        self.assertEqual(len(rows), 10)
        record = dict(format="cfcpp.upstream/1", input_sha256=evidence.tree_digest(DATA),
                      requirements_sha256="m", pins={"library": pins["library"]},
                      snapshot_sha256=hashes, implementations=True, experiments=True,
                      control=compiler, years=[26], filter="", results=rows)
        with TemporaryDirectory() as temp:
            path = Path(temp) / "consumers.json"

            def read(**changes):
                path.write_text(json.dumps(dict(record, **changes)))
                # No frontend rows need to be joined to test this input.
                with patch.object(evidence, "external_plan", return_value={}):
                    return evidence.upstream([path], {}, hashes, "m")["libraries"]

            summary = read()
            catch = summary["catch2"]
            self.assertFalse(catch["amalgamated"]["c++26"]["adapted"])
            adapted = catch["amalgamated-fence"]["c++26"]
            self.assertTrue(adapted["adapted"])
            self.assertIn("1 assertion", adapted["stdout"])
            self.assertNotEqual(adapted["source_sha256"], catch["consumer"]["c++26"]["source_sha256"])
            self.assertNotEqual(adapted["headers_sha256"], catch["amalgamated"]["c++26"]["headers_sha256"])
            self.assertEqual(list(summary["fmt"]["header-only-cwg3189"]), ["future"])
            html = "".join(review_page.consumers(summary))
            for text in ("nlohmann/json", "Host C++26", "CWG3189-20260519", "Adapted source",
                         "&lt;compiler&gt;", "amalgamated-fence", "Based on C++26"):
                self.assertIn(text, html)
            for change in (dict(results=rows[1:]), dict(results=rows + rows[:1]),
                           dict(implementations=False), dict(experiments=False),
                           dict(control=dict(compiler, sha256="old"))):
                with self.assertRaises(ValueError):
                    read(**change)
            original = next(r for r in rows if r["profile"] == "amalgamated-fence")
            for change in (dict(headers_sha256="old"), dict(source_sha256="old"),
                           dict(flags=[]), dict(expect={"result": 0}), dict(status="DIFF"),
                           dict(control=dict(control, standard="c++20")),
                           dict(control=dict(control, exit=1)), dict(resolutions=["issue"]),
                           dict(phase="translation"), dict(diagnostic={}),
                           *(dict(execution=dict(original["execution"], **item)) for item in (
                               dict(result=False), dict(stdout=""), dict(stderr="error"),
                               dict(standard="future")))):
                with self.assertRaises(ValueError):
                    read(results=[dict(r, **change) if r is original else r for r in rows])
            experiment = next(r for r in rows if r["standard"] == "future")
            for key in ("proposals", "resolutions", "base_standard", "base_draft"):
                bad = dict(experiment, execution=dict(experiment["execution"], **{key: "wrong"}))
                with self.assertRaises(ValueError):
                    read(results=[bad if r is experiment else r for r in rows])

    def test_inventory_differential(self):
        case = self.case
        hashes = {"tools": {"cfcpp": "v1"}, "cases": "tree"}
        measured = {(case.id, "n4861"): "PASS"}
        rule = dict(clause="dcl.pre", claim="Test", support="partial",
                    years=[20], negative=[case.id])
        claims = requirements({"one": rule}, [case], {20: {"dcl.pre": "1"}}, measured)
        row = dict(id=case.id, standard="c++20", draft="n4861", mode=case.mode,
                   source_sha256=case.sha256, unit_sha256={}, clauses=list(case.clauses),
                   requirements={"one": "negative"}, observations={
                       "cfcpp": {"status": "PASS", "phase": "check"},
                       "ref": {"status": "SKIP", "reference_mode": "unavailable"}})
        profiles = {"cfcpp": dict(target="vm", optimization=0, counts={"PASS": 1}),
                    "ref": dict(status="measured", counts={"SKIP": 1},
                                editions={"c++20": {"mode": "unavailable", "counts": {"SKIP": 1}}})}
        record = dict(format="cfcpp.differential/1", profiles=profiles, filter=None,
                      reference_draft=False, snapshot_sha256=hashes,
                      requirements_sha256="m", results=[row])
        with TemporaryDirectory() as work:
            path = Path(work) / "comparison.json"
            path.write_text(json.dumps(record))
            summary, linked = evidence.differential(path, [case], claims, hashes, "m", measured)
            self.assertEqual(summary["profiles"], profiles)
            edition = claims["one"]["editions"]["c++20"]
            self.assertEqual(edition["evidence"][0]["comparison"]["ref"]["status"], "SKIP")
            self.assertEqual(edition["review"], "partial")
            fixture = fixture_matrix([case], claims, measured, linked)[case.id]
            self.assertEqual(fixture["editions"]["c++20"]["comparison"], row["observations"])
            with self.assertRaisesRegex(ValueError, "contradictory"):
                evidence.differential(path, [case], claims, hashes, "m", {(case.id, "n4861"): "FAIL"})
            for scope in ("profile", "edition"):
                current = json.loads(json.dumps(record))
                profile = current["profiles"]["ref"]
                edition = profile["editions"]["c++20"]
                profile["counts"] = edition["counts"] = {"FAIL": 1}
                profile["differences"] = {"accepted": 1}
                edition["differences"] = {"accepted": 1}
                edition["mode"] = "advertised"
                current["results"][0]["observations"]["ref"] = dict(
                    status="FAIL", phase="reference", reference_mode="advertised",
                    reference_diagnostic={"match": "accepted", "expected_line": 7})
                path.write_text(json.dumps(current))
                summary, linked = evidence.differential(path, [case], claims, hashes, "m", measured)
                self.assertEqual(summary["profiles"]["ref"]["differences"], {"accepted": 1})
                changed = edition if scope == "edition" else profile
                changed["differences"] = {"different-line": 1}
                path.write_text(json.dumps(current))
                with self.assertRaisesRegex(ValueError, "difference counts"):
                    evidence.differential(path, [case], claims, hashes, "m", measured)
            bad = {"c++20": {"mode": "unavailable", "counts": {"PASS": 1}}}
            for diff in [dict(profiles=dict(profiles, ref=dict(profiles["ref"], editions=bad))),
                         dict(results=[row, row]), dict(results=[dict(row, requirements={})]),
                         dict(results=[dict(row, unit_sha256={"other": "stale"})]),
                         dict(results=[dict(row, observations={"cfcpp": {"status": "PASS"}})]),
                         dict(snapshot_sha256={}), dict(requirements_sha256="old"),
                         dict(filter="other"), dict(results=[dict(row, draft="n4950")])]:
                path.write_text(json.dumps(dict(record, **diff)))
                with self.assertRaises(ValueError):
                    evidence.differential(path, [case], claims, hashes, "m", measured)

    def test_difference_counts(self):
        rows = [dict(status="FAIL", reference_diagnostic={"match": reason})
                for reason in ("different-line", "different-file", "accepted", "no-location")]
        rows.extend([dict(status="FAIL", phase="reference"),
                     dict(status="FAIL", phase="reference-translate"),
                     dict(status="FAIL", phase="reference-execute"),
                     dict(status="SKIP"), dict(status="ERROR"),
                     dict(status="PASS", reference_diagnostic={"match": "expected-line"})])
        counts = evidence.difference_counts(rows)
        self.assertEqual(set(counts), set(evidence.DIFFERENCES))
        self.assertEqual(sum(counts.values()), 7)
        self.assertEqual(counts["build"], 2)
        with self.assertRaisesRegex(ValueError, "invalid reference diagnostic"):
            evidence.difference_counts([dict(status="FAIL",
                                             reference_diagnostic={"match": "expected-line"})])
        for changed in ({"build": 7}, {"other": 1}, {"accepted": True}, [], None):
            with self.assertRaisesRegex(ValueError, "difference counts"):
                evidence.check_differences({"differences": changed}, counts, "profile")
        old = {}
        evidence.check_differences(old, counts, "legacy")
        self.assertEqual(old["differences"], counts)
        for item in rows[:7]:
            reason = evidence.reference_difference(item)
            result = dict(role="positive", vm_O0="PASS", comparison={"gcc": item})
            flags = review_page.flags(dict(review="partial", evidence=[result]))
            self.assertEqual(flags, sorted(["reference", "attention", "ref-" + reason]))
        self.assertNotIn("ref-build", review_page.flags(dict(
            review="partial", evidence=[dict(role="positive", vm_O0="PASS",
                                              comparison={"cfcpp": rows[4]})])))

    def test_upstream_manifest(self):
        pins = tomllib.loads((DATA / "manifest.toml").read_text())
        rules = tomllib.loads((DATA.parent / "requirements.toml").read_text())
        for name in ("clang", "gcc", "libcxx"):
            suite = pins[name]
            self.assertIn(suite["revision"], suite["base"])
            self.assertRegex(suite["license"]["sha256"], r"^[0-9a-f]{64}$")
            for test in suite["test"]:
                self.assertIn(test["requirement"], rules)
                self.assertRegex(test["sha256"], r"^[0-9a-f]{64}$")
                self.assertTrue(expectation(test))
        for name, pin in pins["library"].items():
            self.assertTrue((DATA / (name + ".cpp")).is_file())
            self.assertIn(pin["revision"], pin["url"])
            self.assertRegex(pin["sha256"], r"^[0-9a-f]{64}$")
            self.assertTrue(pin["license"])
        for obs in ({"line": 1}, {"code": "E.cpp", "line": 0}, {"result": 0, "check": True}):
            with self.assertRaises(ValueError):
                expectation(dict(path="test.cpp", **obs))

    def test_catch_implementation(self):
        pin = tomllib.loads((DATA / "manifest.toml").read_text())["library"]["catch2"]
        self.assertEqual(list(consumer_profiles("catch2", pin)), [
            ("consumer", [], {"check": True}),
            ("amalgamated", [], {"check": True}),
            ("amalgamated-fence", ["-DCFCPP_CATCH_COMPAT=1",
                                   "-DCATCH_CONFIG_NO_POSIX_SIGNALS=1"],
             {"result": 0,
              "arguments": ["--rng-seed", "42", "--colour-mode", "none", "--reporter", "compact"],
              "stdout": "RNG seed: 42\nAll tests passed (1 assertion in 1 test case)\n\n\n"})])
        branch = b"defined(_MSC_VER) || defined(__IAR_SYSTEMS_ICC__)"
        original = b"#if " + branch + b"\n#elif " + branch + b"\n#endif\n"
        expected = original.replace(branch, branch + b" || defined(__CFCPP__)")
        digest = hashlib.sha256(expected).hexdigest()
        with TemporaryDirectory() as directory:
            root = Path(directory)
            data = BytesIO()
            with tarfile.open(fileobj=data, mode="w:gz") as tar:
                for path, text in [(pin["headers"], original), (pin["license"], b"license"),
                                   (pin["implementation"], b"source"),
                                   ("extras/build.sh", b"unused")]:
                    item = tarfile.TarInfo(path)
                    item.size = len(text)
                    tar.addfile(item, BytesIO(text))
            unpack(data.getvalue(), root / "default", pin)
            self.assertFalse((root / "default/source").exists())
            with self.assertRaisesRegex(ValueError, "missing pinned"):
                unpack(data.getvalue(), root / "missing", dict(pin, implementation="other"),
                       implementations=True)
            unpack(data.getvalue(), root, pin, implementations=True)
            self.assertFalse((root / "extras").exists())
            plain = catch_amalgamation(root, "amalgamated")
            adapted = catch_amalgamation(root, "amalgamated-fence", digest)
            for location in (plain, adapted):
                self.assertEqual((location / "catch_amalgamated.cpp").read_bytes(), b"source")
            self.assertEqual((adapted / "catch_amalgamated.hpp").read_bytes(), expected)
            for location in (plain, root / "include"):
                self.assertEqual((location / "catch_amalgamated.hpp").read_bytes(), original)
            with self.assertRaisesRegex(ValueError, "adapted"):
                catch_amalgamation(root, "tampered", "0" * 64)
            (root / "include/catch_amalgamated.hpp").write_bytes(b"other")
            with self.assertRaisesRegex(ValueError, "selection"):
                catch_amalgamation(root, "different", digest)

    def test_range_macro_variant(self):
        from runner.snapshot import tree_digest
        with TemporaryDirectory() as directory:
            root = Path(directory)
            for name in ("include", "expected"):
                (root / name).mkdir()
            text = (b"#define template(...) template<__VA_ARGS__>\n"
                    b"#define CPP_template_gcc_workaround template\n"
                    b"template(class T) struct S {};\n#undef template\n")
            (root / "include/v.hpp").write_bytes(text)
            (root / "expected/v.hpp").write_bytes(
                text.replace(b"template(", b"RNGS_TPL(").replace(b" template\n", b" RNGS_TPL\n"))
            renamed = rename_template_macro(root, tree_digest(root / "expected"))
            self.assertEqual((root / "include/v.hpp").read_bytes(), text)
            self.assertEqual(len((renamed / "v.hpp").read_bytes()), len(text))
            (root / "bad/include").mkdir(parents=True)
            (root / "bad/include/v.hpp").write_bytes(text)
            with self.assertRaisesRegex(ValueError, "unexpected adapted headers"):
                rename_template_macro(root / "bad", "wrong")

    def test_consumer_profiles(self):
        pins = tomllib.loads((DATA / "manifest.toml").read_text())["library"]
        fmt = list(consumer_profiles("fmt", pins["fmt"]))
        self.assertEqual(fmt[0], ("consumer", [], {"check": True}))
        self.assertIn(("header-only", ["-DFMT_HEADER_ONLY=1"], {"result": 0}), fmt)
        self.assertIn(("header-only-no-locale", ["-DFMT_HEADER_ONLY=1", "-DFMT_USE_LOCALE=0"],
                       {"result": 0}), fmt)
        self.assertEqual(list(consumer_profiles("json", pins["json"])),
                         [("consumer", [], {"result": 0})])
        for invalid in ({"defines": ["-include"]}, {"defines": ["X=0", "X=1"]},
                        {"stdout": "test"}, {"arguments": ["a"]}, {"result": 0, "stdout": False},
                        {"result": 0, "arguments": "xx"}, {"result": 0, "arguments": [1]},
                        {"result": 0, "arguments": ["x\0y"]}, {"result": 0, "arguments": []},
                        {"result": False}, {"profiles": {"consumer": {}}},
                        {"resolution": "CWG3189-20260519"},
                        {"profiles": {"bad": {"resolution": "CWG3189"}}}):
            with self.assertRaises(ValueError):
                list(consumer_profiles("bad", invalid))

    def test_upstream_execution(self):
        pin = tomllib.loads((DATA / "manifest.toml").read_text())["library"]["catch2"]
        _, _, expect = list(consumer_profiles("catch2", pin))[-1]

        def status(**changes):
            run = {"result": 0, "stdout": expect["stdout"], "stderr": "", **changes}
            return audit_verdict("vm", (0, json.dumps(run).encode(), b""), Path("main.cpp"),
                                 expect, Path("."))["status"]

        self.assertEqual(status(), "PASS")
        for changes in (dict(result=1), dict(result=False), dict(stderr="warning"), dict(stdout=""),
                        dict(stdout=expect["stdout"].replace("1 assertion", "0 assertions"))):
            self.assertEqual(status(**changes), "DIFF")

    def test_upstream_resolution(self):
        issue = "CWG3189-20260519"
        record = dict(standard="future", base_standard="c++26", base_draft="n5050",
                      proposals=[], resolutions=[issue], result=0, stdout="", stderr="")

        def status(**changes):
            data = json.dumps(dict(record, **changes)).encode()
            return audit_verdict("vm", (0, data, b""), Path("main.cpp"), {"result": 0},
                                 Path("."), resolution=issue)["status"]

        self.assertEqual(status(), "PASS")
        for changes in (dict(standard="c++26"), dict(base_draft="n4950"),
                        dict(proposals=["P1280R2"]), dict(resolutions=[])):
            self.assertEqual(status(**changes), "ERROR")

    def test_upstream_cache_and_archive(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            options = SimpleNamespace(cache=root, fetch=False)
            pin = {"file": "example.h", "url": "https://example.invalid/example.h",
                   "sha256": hashlib.sha256(b"header").hexdigest()}
            with self.assertRaisesRegex(ValueError, "missing"):
                cached(options, pin)
            (root / "example.h").write_bytes(b"header")
            self.assertEqual(cached(options, pin), b"header")
            (root / "example.h").write_bytes(b"other")
            with self.assertRaisesRegex(ValueError, "mismatch"):
                cached(options, pin)
            for i, (path, kind) in enumerate([("ok.hpp", tarfile.REGTYPE),
                                               ("../other", tarfile.REGTYPE),
                                               ("link.hpp", tarfile.SYMTYPE)]):
                data = BytesIO()
                with tarfile.open(fileobj=data, mode="w:gz") as tar:
                    tar.addfile(tarfile.TarInfo("project/LICENSE"))
                    header = tarfile.TarInfo("project/include/" + path)
                    header.type = kind
                    tar.addfile(header)
                spec = {"headers": "project/include/", "license": "project/LICENSE"}
                output = root / str(i)
                if i:
                    with self.assertRaises(ValueError):
                        unpack(data.getvalue(), output, spec)
                else:
                    unpack(data.getvalue(), output, spec)
                    self.assertTrue((output / "include/ok.hpp").exists())

    @unittest.skipUnless(sys.platform == "darwin", "Darwin samples private process groups")
    def test_darwin_probe_limits(self):
        options = SimpleNamespace(timeout=5, memory_mib=32)
        python = [sys.executable, "-S", "-c"]
        with TemporaryDirectory() as work:
            self.assertEqual(audit.invoke([*python, "print(42)"], work, options),
                             (0, b"42\n", b""))
            # Check a compiler driver's child, not just the driver itself.
            child = [*python, "import time; data = b'x' * (24 * 1024**2); time.sleep(2)"]
            driver = f"import subprocess; subprocess.run({child!r}, check=True)"
            status, _, err = audit.invoke([*python, driver], work, options)
            self.assertEqual(status, -signal.SIGKILL)
            self.assertIn(b"resident memory limit", err)

            options.timeout = 0.1
            with self.assertRaises(subprocess.TimeoutExpired):
                audit.invoke([*python, "import time; time.sleep(2)"], work, options)

    def test_reference_stress_exclusion(self):
        for year in (20, 23, 26):
            case = replace(self.case, id="templates/dependent-value-recursive-default",
                           mode="run", year=year, code="", result=42)
            job = Invocation(case, "host", 0, reference="mock-compiler")
            with patch("runner.limits.capture") as launch:
                result = run_one(job, Path("bin"), "host", 1)
                self.assertEqual((result.status, result.phase), ("SKIP", "reference"))
                self.assertIn("stress", result.detail)
                launch.assert_not_called()
            self.assertTrue(any(not item.reference for item in
                                schedule([case], "host", ["vm"], [0], "mock-compiler")))

    def test_reference_memory_error(self):
        job = Invocation(self.case, "host", None, reference="mock-compiler")
        with patch("runner.limits.capture", side_effect=limits.MemoryLimit("memory limit")):
            result = run_one(job, Path("bin"), "host", 1)
        self.assertEqual((result.status, result.phase), ("ERROR", "reference"))
        self.assertIn("memory limit", result.detail)

    @unittest.skipUnless(os.name in ("posix", "nt"), "requires private groups or jobs")
    def test_compiler_group_cleanup(self):
        # A child surviving its driver would write the marker later.
        python = [sys.executable, "-S", "-c"]
        with TemporaryDirectory() as work:
            for mode in ("timeout", "exit"):
                child = [*python, f"import time; time.sleep(.5); open('{mode}', 'w').close()"]
                start = f"import subprocess, time; subprocess.Popen({child!r}); "
                if mode == "timeout":
                    with self.assertRaises(subprocess.TimeoutExpired):
                        limits.capture([*python, start + "time.sleep(3)"], work, .25)
                else:
                    self.assertEqual(limits.capture([*python, start + "print(42)"], work).stdout,
                                     b"42" + os.linesep.encode())
            time.sleep(.6)
            self.assertEqual(list(Path(work).iterdir()), [])

    @unittest.skipUnless(os.name == "nt", "requires a Windows job")
    def test_windows_compiler_limits(self):
        python = [sys.executable, "-I", "-S", "-c"]
        self.assertEqual(limits.MEMORY_LIMIT, "windows-job-commit")
        echo = ("import sys, os; sys.stdout.buffer.write(sys.stdin.buffer.read()); "
                "sys.stderr.buffer.write(os.environ['PROBE'].encode()); sys.exit(2)")
        result = limits.capture([*python, echo], data=b"a\0b\n", output_bytes=3,
                                env=dict(os.environ, PROBE="test"))
        self.assertEqual((result.returncode, result.stdout, result.stderr), (2, b"a\0b", b"tes"))
        with self.assertRaisesRegex(OSError, "output exceeds"):
            limits.capture([*python, "print('x' * 2**20)"], file_mib=1)
        allocation = "try: bytearray(128 * 1024**2)\nexcept MemoryError: print('limited')"
        result = limits.capture([*python, allocation], memory_mib=64)
        self.assertEqual((result.returncode, result.stdout.strip()), (0, b"limited"))

    @unittest.skipUnless(os.name == "nt", "requires a Windows job")
    def test_windows_compiler_exit_race(self):
        from runner import windows_job
        win = windows_job.win
        for state in (win.WAIT_OBJECT_0, win.WAIT_TIMEOUT):
            with self.subTest(state=state), \
                    patch.object(win, "WaitForSingleObject",
                                 side_effect=[win.WAIT_TIMEOUT, state]), \
                    patch.object(win, "TerminateProcess", side_effect=PermissionError):
                if state == win.WAIT_OBJECT_0:
                    windows_job.stop_process(42)
                else:
                    with self.assertRaises(PermissionError):
                        windows_job.stop_process(42)

    def test_bootstrap_stages(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            work = root / "work"
            work.mkdir()
            options = SimpleNamespace(sysroot=None, suite="bootstrap", stages=1, filter="",
                                      bootstrap_target=bootstrap.LINUX,
                                      pattern=re.compile(""), json=root / "out/report.json")
            self.assertIsNone(bootstrap.stage_directory(options))
            options.stages = 2
            with self.assertRaisesRegex(ValueError, "additional stages"):
                bootstrap.stage_directory(options)
            options.stages = 1
            options.sysroot = root / "sysroot"
            (options.sysroot / "usr/include").mkdir(parents=True)
            options.suite = "library"
            with self.assertRaisesRegex(ValueError, "bootstrap"):
                bootstrap.stage_directory(options)
            options.suite = "bootstrap"
            stage = bootstrap.stage_directory(options)
            self.assertEqual(stage.parent, options.json.parent.resolve())
            (root / "src").mkdir()
            (root / "src/entry.cpp").write_text("int main() {}")
            with patch.object(bootstrap, "check", return_value={"status": "DIFF"}) as run:
                rows = list(bootstrap.sources(root, work, root, stage, options))
            self.assertEqual(rows[0]["target"], "x86_64-linux")
            self.assertNotIn("object", rows[0])
            self.assertIn("-D_POSIX_C_SOURCE=200809L", run.call_args.kwargs["extra"])
            self.assertEqual(run.call_args.kwargs["object_file"], stage / "obj/src/entry.o")
            self.assertEqual(bootstrap.link_stage(root, work, stage, rows, options)["status"], "SKIP")
            options.filter = "entry"
            self.assertIn("filtered", bootstrap.link_stage(root, work, stage, rows, options)["reason"])

    def test_bootstrap_darwin(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            sdk = root / "sdk"
            (sdk / "usr/include").mkdir(parents=True)
            options = SimpleNamespace(bootstrap_target=bootstrap.DARWIN, suite="bootstrap",
                                      sysroot=sdk, stages=1, filter="", pattern=re.compile(""),
                                      json=root / "out/report.json")
            with self.assertRaisesRegex(ValueError, "macOS SDK"):
                bootstrap.stage_directory(options)
            (sdk / "usr/lib").mkdir()
            (sdk / "usr/lib/libSystem.tbd").touch()
            stage = bootstrap.stage_directory(options)
            (root / "src").mkdir()
            (root / "src/entry.cpp").write_text("int main() {}")
            with patch.object(bootstrap, "check", return_value={"status": "DIFF"}):
                row, = bootstrap.sources(root, root / "work", root, stage, options)
            self.assertEqual(row["target"], bootstrap.DARWIN)
            self.assertIn("-Ilib/cfcpp/runtime/darwin/bootstrap", row["flags"])
            self.assertNotIn("-D_DEFAULT_SOURCE=1", row["flags"])
            path = stage / "sample"
            for cpu, kind, size, obj, exe in ((0x0100000C, 1, 32, True, False),
                                               (0x0100000C, 2, 32, False, True),
                                               (0x01000007, 2, 32, False, False),
                                               (0x0100000C, 1, 20, False, False)):
                header = struct.pack("<4I", 0xFEEDFACF, cpu, 0, kind)
                path.write_bytes(header.ljust(size, b"\0"))
                self.assertEqual(audit.native_header(path, bootstrap.DARWIN, executable=False), obj)
                self.assertEqual(audit.native_header(path, bootstrap.DARWIN, executable=True), exe)
                self.assertFalse(audit.native_header(path, bootstrap.LINUX, executable=exe))

    def test_bootstrap_windows(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "src").mkdir()
            (root / "src/entry.cpp").write_text("int main() {}")
            for target in bootstrap.WINDOWS:
                options = SimpleNamespace(bootstrap_target=target, suite="bootstrap",
                                          sysroot=None, stages=1, filter="", pattern=re.compile(""),
                                          json=root / "report.json")
                with patch.object(bootstrap, "native_host", return_value=False):
                    with self.assertRaisesRegex(ValueError, "x64 Windows"):
                        bootstrap.stage_directory(options)
                with patch.object(bootstrap, "native_host", return_value=True):
                    stage = bootstrap.stage_directory(options)
                with patch.object(bootstrap, "check", return_value={"status": "DIFF"}):
                    row, = bootstrap.sources(root, root / target, root, stage, options)
                self.assertEqual(row["target"], target)
                self.assertFalse(any("POSIX" in f or "sysroot" in f for f in row["flags"]))
                path = stage / "file"
                coff = struct.pack("<HH16x", 0x8664, 1)
                big = struct.pack("<HHHH4x16s16xI8x", 0, 0xffff, 2, 0x8664,
                                  bytes.fromhex("c7a1bad1eebaa94baf20faf66aa4dcb8"), 65536)
                dos = struct.pack("<2s58xI", b"MZ", 64)
                def image(machine=0x8664, flags=2, magic=0x20b):
                    return dos + struct.pack("<4sHH12xHHH66xH", b"PE\0\0", machine, 3,
                                             240, flags, magic, 3)
                for data, obj, exe in ((coff, True, False), (big, True, False),
                                       (big[:40], False, False), (coff[:18], False, False),
                                       (image(), False, True), (image(0xaa64), False, False),
                                       (image(flags=0x2002), False, False),
                                       (image(magic=0x10b), False, False), (dos, False, False)):
                    path.write_bytes(data)
                    self.assertEqual(audit.native_header(path, target, executable=False), obj)
                    self.assertEqual(audit.native_header(path, target, executable=True), exe)

                work = root / target
                (work / "lib/cfcpp").mkdir(parents=True)
                rows = [{"status": "PASS", "object": "file", "object_sha256": digest(path)}]

                def invoke(args, cwd, opts, **kwargs):
                    self.assertEqual(cwd, stage)
                    if args[0] == root / "cfcpp":
                        self.assertIn("--stack-reserve=33554432", args)
                        self.assertIn("--windows-manifest=" + str(work / "src/tools/cfcpp.manifest"), args)
                        self.assertIn("bcrypt.lib", args)
                        self.assertEqual(args[-1], stage / "bin/cfcpp.exe")
                        args[-1].write_bytes(image())
                        return 0, b"", b""
                    if args[0] == stage / "smoke.exe":
                        return 42, b"", b""
                    self.assertEqual(args[0], stage / "bin/cfcpp.exe")
                    source = next(a for a in args[1:] if str(a).endswith(".cpp"))
                    self.assertFalse(source.isascii())
                    self.assertEqual((stage / source).read_text(), bootstrap.SMOKE)
                    self.assertFalse(any(str(a).startswith(("--stack-reserve=", "--windows-manifest="))
                                         for a in args))
                    if "--target=vm" in args:
                        return 0, b'{"standard":"c++23","result":42,"stdout":"","stderr":""}', b""
                    self.assertEqual(args[-1], stage / "smoke.exe")
                    args[-1].write_bytes(image())
                    return 0, b"", b""

                with (patch.object(bootstrap, "native_host", return_value=True),
                      patch.object(bootstrap, "invoke", invoke)):
                    result = bootstrap.link_stage(root, work, stage, rows, options)
                    self.assertEqual(result["status"], "PASS")
                    self.assertEqual(result["native_exit"], 42)

    def test_bootstrap_relative_paths(self):
        with TemporaryDirectory() as directory:
            work = Path(directory)
            src = work / "src"
            src.mkdir()
            source = src / "entry.cpp"
            source.write_text("int main() {}")
            stages = []

            def action(args, cwd, options, *, file_mib=64):
                self.assertEqual(cwd, work)
                stages.append(args[0].name)
                self.assertEqual(file_mib, 128 if args[0].name == "cfcpp-fe" else 64)
                if args[0].name == "cfcpp-opt":
                    return 0, b'{"valid":true}', b""
                self.assertIn("--resource-dir=lib/cfcpp", args)
                self.assertIn("-Isrc", args)
                self.assertIn(Path("src/entry.cpp"), args)
                check = {"format": "cfcpp.check/1", "sources": [{"status": "accepted"}]}
                return 0, json.dumps(check).encode(), b""

            with patch.object(audit, "invoke", action):
                result = audit.check(work, work, source, 23, [src], {}, None, bootstrap=True)
            self.assertEqual(result["status"], "PASS")
            self.assertEqual(stages, ["cfcpp", "cfcpp-check", "cfcpp-fe", "cfcpp-opt"])

    def test_bootstrap_rebuild(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            work = root / "work"
            source = work / "src/a.cpp"
            source.parent.mkdir(parents=True)
            source.write_text("int f() { return 42; }")
            binary = root / "stage1/bin"
            options = SimpleNamespace(bootstrap_target=bootstrap.LINUX, sysroot=Path("/"))
            obj = b"\x7fELF\x02\x01" + bytes(10) + b"\x01\x00>\x00"
            row = dict(id="src/a.cpp", source_sha256=bootstrap.digest(source), flags=["--sysroot=/"],
                       object="obj/src/a.o", object_sha256=hashlib.sha256(obj).hexdigest())

            def rebuild(payload):
                def action(args, cwd, opts):
                    self.assertEqual(cwd, work)
                    self.assertEqual(args[0], binary / "cfcpp")
                    self.assertIn("--sysroot=/", args)
                    self.assertIn(source.relative_to(work), args)
                    self.assertIn("--resource-dir=lib/cfcpp", args)
                    self.assertIn("-Isrc", args)
                    if payload:
                        args[-1].write_bytes(payload)
                    return 0, b"", b""

                with TemporaryDirectory(dir=root) as stage, patch.object(bootstrap, "invoke", action):
                    return list(bootstrap.rebuild(binary, work, Path(stage), [row], options, 2))[0]

            self.assertEqual(rebuild(None)["status"], "ERROR")
            self.assertEqual(rebuild(b"bad")["status"], "ERROR")
            self.assertTrue(rebuild(obj)["identical"])
            self.assertFalse(rebuild(obj + b"new")["identical"])
            source.write_text("changed")
            with self.assertRaisesRegex(ValueError, "source changed"):
                rebuild(obj)

    def test_bootstrap_link_and_smoke(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "lib/cfcpp").mkdir(parents=True)
            options = SimpleNamespace(bootstrap_target=bootstrap.LINUX, sysroot=Path("/"), filter="")
            rows = [{"status": "PASS", "object": "main.o",
                     "object_sha256": hashlib.sha256(b"obj").hexdigest()}]
            outputs = (b"no", b"\x7fELF\x02\x01" + bytes(10) + b"\x03\0\x3e\0")
            success = dict(standard="c++23", result=42, stdout="", stderr="")

            def run(n, executable, payload, exit_code=42, standalone=True):
                stage = root / str(n)
                stage.mkdir()
                (stage / "main.o").write_bytes(b"obj")

                def action(args, cwd, opts, **kwargs):
                    self.assertEqual(cwd, stage)
                    if args[0] == root / "cfcpp":
                        self.assertEqual(args[-1], stage / "bin/cfcpp")
                        if executable:
                            args[-1].write_bytes(executable)
                        return 0, b"", b""
                    if args[0] == stage / "smoke":
                        return exit_code, b"", b""
                    self.assertEqual(args[0], stage / "bin/cfcpp")
                    if "--target=x86_64-linux" in args:
                        self.assertEqual(args[-1], stage / "smoke")
                        if standalone:
                            args[-1].write_bytes(executable)
                        return 0, b"", b""
                    self.assertIn("--target=vm", args)
                    return 0, payload, b""

                with (patch.object(bootstrap, "invoke", action),
                      patch("platform.system", return_value="Linux"),
                      patch("platform.machine", return_value="x86_64")):
                    return bootstrap.link_stage(root, root, stage, rows, options)

            valid = json.dumps(success).encode()
            self.assertEqual(run(1, None, valid)["status"], "ERROR")
            self.assertEqual(run(2, outputs[0], valid)["status"], "ERROR")
            self.assertEqual(run(3, outputs[1], b"bad json")["status"], "ERROR")
            different = json.dumps(dict(success, result=41)).encode()
            self.assertEqual(run(4, outputs[1], different)["status"], "DIFF")
            result = run(5, outputs[1], valid)
            self.assertEqual(result["status"], "PASS")
            self.assertEqual(result["phase"], "native-run")
            self.assertEqual(result["native_exit"], 42)
            self.assertEqual(run(7, outputs[1], valid, 41)["status"], "DIFF")
            self.assertEqual(run(8, outputs[1], valid, -6)["status"], "ERROR")
            self.assertEqual(run(9, outputs[1], valid, standalone=False)["status"], "ERROR")
            self.assertEqual(result["execution"], success)
            options.sysroot = root
            self.assertEqual(run(6, outputs[1], valid)["phase"], "link")
            rows[0]["object_sha256"] = "0" * 64
            with self.assertRaisesRegex(ValueError, "object changed"):
                run(10, outputs[1], valid)

    def test_upstream_diagnostic(self):
        work, source = Path("/run"), Path("/run/fixture.cpp")
        loc = dict(self.record["location"], file=str(source))
        expected = {"line": 7, "code": self.case.code}

        def observe(stage, record, code=1):
            result = (code, b"", json.dumps(record).encode())
            return audit_verdict(stage, result, source, expected, work)["status"]

        record = dict(self.record, location=loc)
        self.assertEqual(observe("translation", record), "PASS")
        self.assertEqual(observe("preprocess", record), "DIFF")
        self.assertEqual(observe("translation", record, -9), "ERROR")
        self.assertEqual(observe("translation", record, 0), "DIFF")
        for change in [dict(location=dict(loc, line=1)), dict(code="E.other"),
                       dict(location=dict(loc, file="/run/wrong.cpp"))]:
            self.assertEqual(observe("translation", {**record, **change}), "DIFF")

    def test_reviewed_selection(self):
        other = replace(self.case, year=23)
        record = {"editions": {"c++20": {"evidence": [{"id": self.case.id}]}}}
        with patch("inventory.reviewed_cases", return_value={"one": record, "two": record}):
            self.assertEqual(selected_cases([self.case, other], {}, None), [self.case])
        self.assertEqual(selected_cases([self.case, other], {}, "^suite/"), [self.case, other])
        self.assertFalse(selected_cases([other], {}, "unknown"))

    def test_source_coverage(self):
        summary = {"lines": {"covered": 3, "count": 4}, "branches": {"covered": 2, "count": 6}}
        paths = ["src/front/parser.cpp", "src/base/base.cpp", "/usr/include/stdlib.h", "src2/tool.cpp"]
        files = [dict(filename=name, summary=summary) for name in paths]
        report = {"type": "llvm.coverage.json.export", "data": [{"files": files}]}
        result = summarize(report)
        self.assertEqual(set(result["files"]), set(paths[:2]))
        self.assertEqual(result["totals"]["lines"], {"covered": 6, "count": 8})
        self.assertEqual(result["totals"]["branches"], {"covered": 4, "count": 12})
        files.append(files[0])
        with self.assertRaisesRegex(ValueError, "duplicate"):
            summarize(report)
        files.pop()
        summary["branches"]["covered"] = 8
        with self.assertRaisesRegex(ValueError, "invalid branches"):
            summarize(report)
        files.clear()
        with self.assertRaisesRegex(ValueError, "no compiler"):
            summarize(report)

    def test_run_streams(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            path = root / "suite/stream.cpp"
            path.parent.mkdir()
            def fixture(value, mode="run"):
                metadata = ('/* cf-test\npurpose = "exact streams from metadata"\n'
                            'clauses = ["cstdio.syn"]\n'
                            f'mode = "{mode}"\nstdin = {json.dumps(value)}\n')
                if mode == "run":
                    metadata += 'result = 42\nhosted = true\n'
                path.write_text(metadata + '*/\nint main() { return 42; }\n')
                return load_cases(root)[0][0]
            self.assertEqual(fixture("a\0b\r\n").stdin.encode(), b"a\0b\r\n")
            self.assertEqual(fixture("").stdin, "")
            for invalid in [True, 42, ["a"]]:
                with self.assertRaises(ValueError):
                    fixture(invalid)
            with self.assertRaises(ValueError):
                fixture("unused", "accept")

    def test_external_encoding(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            path = root / "suite/encoding.cpp"
            path.parent.mkdir()
            def fixture(extra):
                path.write_text('/* cf-test\npurpose = "check implementation encoding"\n'
                                'clauses = ["wide.stream.objects"]\nmode = "run"\n'
                                'result = 42\n' + extra + '\n*/\nint main() { return 42; }\n')
                return load_cases(root)[0][0]
            for invalid in ['stdin_hex = ""', 'stdin_hex = "a"', 'stdin_hex = "00 80"',
                            'stdin_hex = 48', 'stdin_hex = "ff"\nstdin = ""',
                            'profile = "any"', 'profile = []']:
                with self.assertRaises(ValueError):
                    fixture(invalid)
            case = fixture('stdin_hex = "002AFF"\nprofile = "wide-utf8"')
            self.assertEqual(case.input_bytes, b"\0*\xff")
            jobs = list(schedule([case], "host", ["vm"], [0], "g++"))
            self.assertEqual([job.translation_only for job in jobs], [False, True])
            lookup = {20: {"wide.stream.objects": "1"}}
            actual, reference = [report_row(job, Verdict("PASS", "test"), lookup)
                                 for job in jobs]
            self.assertEqual(actual["profile"], "wide-utf8")
            self.assertEqual(actual["stdin_hex"], "002aff")
            self.assertEqual(actual["expect"]["result"], 42)
            self.assertEqual(reference["expect"], {"translation": "accepted"})

    def test_profile_reference_is_translation_only(self):
        case = replace(self.case, mode="run", code="", profile="wide-utf8")
        job = Invocation(case, "host", None, "g++")
        with patch("runner.limits.capture", return_value=CompletedProcess([], 0, b"", b"")) as compiler:
            outcome = run_one(job, Path("."), "host", 60)
            self.assertEqual(outcome.status, "PASS")
            compiler.assert_called_once()
            self.assertIn("-fsyntax-only", compiler.call_args.args[0])

    def test_multi_unit_metadata(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            directory = root / "suite"
            directory.mkdir()
            provider = directory / "provider.cppm"
            provider.write_text("export module provider;")
            path = directory / "test.cpp"
            def fixture(units):
                path.write_text('/* cf-test\npurpose = "import a module provider"\n'
                                'clauses = ["module.import"]\nmode = "accept"\n'
                                f'units = {json.dumps(units)}\n*/\nimport provider;\n')
                return load_cases(root)[0][0]
            case = fixture(["provider.cppm"])
            self.assertEqual(case.extra_sources(), [provider])
            self.assertEqual(dict(case.units)["provider.cppm"],
                             hashlib.sha256(provider.read_bytes()).hexdigest())
            for invalid in [["../provider.cppm"], [str(provider)], ["missing.cppm"],
                            ["test.cpp"], ["provider.cppm"] * 2, [42], "provider.cppm"]:
                with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                    fixture(invalid)
            provider.write_text("// cf-fail")
            with self.assertRaises(ValueError):
                fixture(["provider.cppm"])

    def test_nonmodule_translation_units(self):
        host = "x86_64-linux"
        case = replace(self.case, mode="run", result=42, units=(("helper.cc", "digest"),))
        self.assertFalse(case.uses_modules)
        job = Invocation(case, host, 0, reference="g++")
        replies = [CompletedProcess([], rc, b"", b"") for rc in (0, 0, 42)]
        with patch("runner.limits.capture", side_effect=replies) as calls:
            self.assertEqual(run_one(job, Path("bin"), host, 1).status, "PASS")
            compile_unit, link, run = (call.args[0] for call in calls.call_args_list)
            self.assertIn(Path("helper.cc"), compile_unit)
            self.assertNotIn("-fmodules-ts", compile_unit + link)
            self.assertIn(compile_unit[-1], link)
            self.assertEqual(run[0], link[-1])
            self.assertNotEqual(run[0].parent, calls.call_args_list[-1].args[1])

    def test_frontend_and_link_agree_on_runtime(self):
        host = "x86_64-linux"
        module = json.dumps({"format": "cfcpp.ir/1", "standard": "c++20", "target": host}).encode()
        root = Path("/sysroot")
        for hosted, flags in ((False, ["-ffreestanding"]), (True, [f"--sysroot={root}"])):
            case = replace(self.case, mode="run", result=0, hosted=hosted)
            job = Invocation(case, host, 0, sysroot=root if hosted else None)
            replies = (module, b'{"valid":true}', module, b"", b"")
            with patch("runner.execute.invoke",
                       side_effect=[CompletedProcess([], 0, data, b"") for data in replies]) as log:
                self.assertEqual(run_one(job, Path("bin"), host, 1).status, "PASS")
                run = log.call_args_list[-1]
                self.assertNotEqual(run.args[0][0].parent, run.args[1])
                for index, name in ((0, "cfcpp-fe"), (3, "cfcpp-codegen")):
                    command = log.call_args_list[index].args[0]
                    self.assertEqual(command[0].name, name)
                    self.assertEqual([arg for arg in command[1:] if str(arg).startswith(
                        ("-ffreestanding", "--sysroot="))], flags)

    def test_linker_diagnostic_on_stdout(self):
        host = "x86_64-windows-msvc"
        module = json.dumps({"format": "cfcpp.ir/1", "standard": "c++20", "target": host}).encode()
        job = Invocation(replace(self.case, mode="run", result=42), host, 0)
        replies = [CompletedProcess([], 0, data, b"")
                   for data in (module, b'{"valid":true}', module)]
        replies.append(CompletedProcess([], 1120, b"error LNK2019: unresolved external", b""))
        with patch("runner.execute.invoke", side_effect=replies):
            verdict = run_one(job, Path("bin"), host, 1)
        self.assertEqual((verdict.status, verdict.phase), ("FAIL", "link"))
        self.assertIn("LNK2019", verdict.detail)

    def test_same_verified_input_per_optimization_sweep(self):
        host = "x86_64-linux"
        module = json.dumps({"format": "cfcpp.ir/1", "standard": "c++20", "target": host}).encode()
        case = replace(self.case, mode="run", code="", result=0)
        jobs = list(schedule([case], host, [host, "vm"], [0, 2], "ref"))
        groups = list(sweeps(jobs, False))
        self.assertEqual([len(group) for group in groups], [2, 2, 1])
        self.assertEqual(list(sweeps(jobs, True)), [(job,) for job in jobs])
        translation = Translation()
        replies = (module, b'{"valid":true}', module, b"", b"", module, b"", b"")
        with patch("runner.execute.invoke",
                   side_effect=[CompletedProcess([], 0, data, b"") for data in replies]) as log:
            for job in groups[0]:
                self.assertEqual(run_one(job, Path("bin"), host, 1, translation).status, "PASS")
            self.assertEqual(translation.digest, hashlib.sha256(module).hexdigest())
            self.assertEqual(log.call_count, 8)
            for index, opt in ((2, "-O0"), (5, "-O2")):
                self.assertIn(opt, log.call_args_list[index].args[0])
                self.assertEqual(log.call_args_list[index].args[3], module)
            self.assertNotEqual(log.call_args_list[2].args[1], log.call_args_list[5].args[1])
            for other in (groups[1][0], replace(job, sysroot=Path("different")),
                          replace(job, case=replace(case, year=26))):
                result = run_one(other, Path("bin"), host, 1, translation)
                self.assertEqual(result.status, "ERROR")
                self.assertIn("incompatible", result.detail)
            self.assertEqual(log.call_count, 8)

    def test_invalid_translation_is_never_shared(self):
        job = Invocation(replace(self.case, mode="run", code=""), "vm", 0)
        translation = Translation()
        proc = CompletedProcess([], 0, b'{"format":"invalid","standard":"c++20","target":"vm"}', b"")
        with patch("runner.execute.invoke", return_value=proc) as invoke:
            for level in (0, 2):
                result = run_one(replace(job, level=level), Path("bin"), "host", 1, translation)
                self.assertEqual((result.status, result.phase), ("ERROR", "front"))
            self.assertEqual(invoke.call_count, 2)
            self.assertIsNone(translation.module)
            self.assertFalse(translation.digest)

    def test_cross_libc_selection(self):
        cross, host = "riscv64-linux", "x86_64-linux"
        targets = [host, cross, "vm", "aarch64-windows"]
        with TemporaryDirectory() as work:
            option = cross + "=" + work
            roots = runtime_roots([option], targets, host)
            case = replace(self.case, mode="run", hosted=True)
            jobs = list(schedule([case, replace(case, hosted=False)], host, targets,
                                 [0, 2], "/ref", roots))
            with_root = [job for job in jobs if job.sysroot]
            self.assertEqual(len(with_root), 2)
            for job in with_root:
                self.assertEqual(job.case, case)
                self.assertEqual(job.target, cross)
                self.assertEqual(job.sysroot, Path(work).resolve())
                self.assertFalse(job.reference)
            for invalid in ([option, option], ["vm=" + work], [host + "=" + work],
                            [cross + "="], ["aarch64-windows=" + work]):
                with self.assertRaises(ValueError):
                    runtime_roots(invalid, targets, host)

    def test_future_isolation(self):
        c = replace(self.case, year=26)
        with self.assertRaises(ValueError):
            list(schedule([self.case], "host", ["vm"], [0], "", future=True))
        with self.assertRaises(ValueError):
            list(schedule([c], "host", ["vm"], [0], "/ref", future=True))
        plain = next(schedule([c], "host", ["vm"], [0], ""))
        variant = next(schedule([c], "host", ["vm"], [0], "", future=True))
        ordinary = {"target": "vm", "standard": "c++26", "format": "cfcpp.ir/1"}
        experiment = dict(ordinary, standard="future", base_standard="c++26",
                          base_draft="n5050", proposals=[])
        self.assertTrue(plain.check_module(ordinary))
        self.assertFalse(plain.check_module(experiment))
        self.assertFalse(plain.check_module(dict(ordinary, proposals=[])))
        self.assertTrue(variant.check_module(experiment))
        self.assertFalse(variant.check_module(ordinary))
        self.assertFalse(variant.check_module(dict(experiment, proposals=["P9999R0"])))
        row = report_row(variant, Verdict("PASS", "check"), {26: {"dcl.pre": "9"}})
        self.assertEqual(row["configuration"], "cfcpp.future.vm")
        self.assertEqual(row["draft"], "n5050")

    def test_reference_features(self):
        case = replace(self.case, year=23, mode="run",
                       reference_requires=(("__cpp_lib_allocate_at_least", 202302),))
        available = {"__cplusplus": 202302, "__cpp_lib_allocate_at_least": 202302}
        self.assertFalse(reference_skip(case, available))
        self.assertIn("edition", reference_skip(case, {}))
        self.assertIn("absent", reference_skip(case, {"__cplusplus": 202302}))
        self.assertIn("202207", reference_skip(case, dict(available, __cpp_lib_allocate_at_least=202207)))
        jobs = list(schedule([case], "host", ["vm"], [0], "ref", reference_args=["-stdlib=libc++"]))
        self.assertEqual(jobs[0].reference_args, ())
        self.assertEqual(jobs[1].reference_args, ("-stdlib=libc++",))

    def test_provisional_reference(self):
        case = replace(self.case, year=26)
        features = {"__cplusplus": 202400}
        self.assertEqual(reference_mode(26, features), "draft")
        self.assertIn("edition", reference_skip(case, features))
        self.assertFalse(reference_skip(case, features, True))
        self.assertIn("edition", reference_skip(case, {"__cplusplus": 202302}, True))
        self.assertEqual(reference_mode(26, {"__cplusplus": 202603}), "advertised")
        case = replace(case, reference_requires=(("__cpp_lib_hive", 202502),))
        self.assertIn("absent", reference_skip(case, features, True))

    def test_gnu_reference_primary_location(self):
        job = Invocation(self.case, "host", None, "g++")
        for message, status in ((b"fixture.cpp:7:2: error: bad", "PASS"),
                                (b"fixture.cpp:7: error: bad", "PASS"),
                                (b"fixture.cpp:7:8: note: here\nfixture.cpp:3: error: bad", "FAIL"),
                                (b"fixture.cpp:7: warning: bad", "FAIL"),
                                (b"otherfixture.cpp:7: error: bad", "FAIL")):
            with patch("runner.limits.capture", return_value=CompletedProcess([], 1, b"", message)):
                self.assertEqual(run_one(job, Path("bin"), "host", 1).status, status)

    def test_msvc_editions(self):
        def probe(value, ignored=""):
            text = (f'CFCPP_PROBE "__cplusplus" {value}L\r\n'
                    'CFCPP_PROBE "_MSC_VER" 1952\r\n')
            warning = f"cl: warning D9002 : /std:{ignored}" if ignored else ""
            return CompletedProcess([], 0, text.encode(), warning.encode())

        standards = {}
        replies = [probe(202002), probe(201402, "c++23"), probe(202302),
                   probe(201402, "c++26"), probe(202400)]
        with patch("runner.limits.capture", side_effect=replies) as compiler:
            available = probe_reference("cl", ["/DTEST"], [], "msvc", standards=standards)
        self.assertEqual(standards, {20: "c++20", 23: "c++23preview", 26: "c++latest"})
        self.assertEqual(reference_mode(26, available[26]), "draft")
        for call in compiler.call_args_list:
            flags = call.args[0]
            for flag in ("/EP", "/Zc:__cplusplus", "/Zc:preprocessor", "/DTEST", "/permissive-"):
                self.assertIn(flag, flags)
        with patch("runner.limits.capture", return_value=probe(201402, "c++20")):
            self.assertEqual(probe_reference("cl", [], [], "msvc", [20]), {20: {}})
        with patch("runner.limits.capture", return_value=CompletedProcess([], 1, b"", b"bad")):
            with self.assertRaisesRegex(ValueError, "MSVC"):
                probe_reference("cl", [], [], "msvc", [20])

    def test_msvc_reference_target(self):
        gnu = "x86_64-windows-gnu"
        msvc_target = "x86_64-windows-msvc"
        case = replace(self.case, mode="run")
        jobs = list(schedule([case], gnu, [gnu, msvc_target], [0], "cl",
                             reference_kind="msvc"))
        self.assertEqual([(job.target, job.reference) for job in jobs],
                         [(gnu, ""), (msvc_target, ""), (msvc_target, "cl")])
        row = report_row(jobs[-1], Verdict("PASS", "reference-execute"),
                         {20: {"dcl.pre": "9.1"}})
        self.assertEqual(row["target"], msvc_target)
        self.assertEqual(row["configuration"], "reference.c++20." + msvc_target + ".O0")
        for host, ref, kind, expected in ((gnu, "g++", "gnu", gnu),
                                          (gnu, "cl", "msvc", msvc_target),
                                          (msvc_target, "cl", "msvc", msvc_target),
                                          ("x86_64-linux", "clang++", "gnu", "x86_64-linux")):
            job, = schedule([self.case], host, ["vm"], [0], ref, reference_kind=kind,
                            reference_only=True)
            self.assertEqual((job.target, job.level), (expected, None))

    def test_msvc_primary_location(self):
        job = Invocation(self.case, "host", None, "cl.exe", reference_kind="msvc")
        for message, status in ((b"fixture.cpp(7,2): error C2338: bad", "PASS"),
                                (b"fixture.cpp(7): fatal error C1189: bad", "PASS"),
                                (b"fixture.cpp(7): warning C4996: bad", "FAIL"),
                                (b"fixture.cpp(7): note: here\nfixture.cpp(3): error C2039: bad", "FAIL"),
                                (b"fixture.cpp(7): fatal error C1001: compiler fault", "ERROR"),
                                (b"fixture.cpp(7): fatal error C1060: heap limit", "ERROR"),
                                (b"otherfixture.cpp(7): error C2607: bad", "FAIL")):
            for stdout, stderr in ((message, b""), (b"", message)):
                with patch("runner.limits.capture", return_value=CompletedProcess([], 2, stdout, stderr)):
                    verdict = run_one(job, Path("bin"), "host", 1)
                self.assertEqual(verdict.status, status)
                if status == "PASS":
                    self.assertEqual(verdict.reference_diagnostic["match"], "expected-line")
                    self.assertIn(verdict.code, ("C2338", "C1189"))
        self.assertEqual(msvc.decode("目录".encode(), Path("目录")), "目录")
        if os.name == "nt":
            name = "目录".encode("mbcs", "replace")
            self.assertEqual(msvc.decode(name), name.decode("mbcs"))

    def test_msvc_primary_module(self):
        with TemporaryDirectory() as work:
            root = Path(work)
            path = root / "suite/api.cpp"
            path.parent.mkdir()
            header = ('/* cf-test\npurpose = "compile the primary module interface"\n'
                      'clauses = ["dcl.pre"]\nmode = "accept"\n*/\n')
            path.write_text(header + "int value();\n")
            self.assertFalse(load_cases(root)[0][0].primary_module_token)
            path.write_text(header + "export module demo;\n")
            case = load_cases(root)[0][0]
            self.assertTrue(case.primary_module_token)
            job, = schedule([case], "host", [], [0], "cl.exe", reference_kind="msvc")
            built = CompletedProcess([], 0, b"", b"")

            def capture(args, *unused, **kwargs):
                if "/scanDependencies" in args:
                    out = args[args.index("/scanDependencies") + 1]
                    out.write_text(json.dumps({"rules": [rule]}), encoding="utf-8-sig")
                return built

            for rule, switch in (({"provides": [{"is-interface": True,
                                                 "logical-name": "demo"}]}, "/interface"),
                                 ({"provides": [{"is-interface": False,
                                                 "logical-name": "demo:impl"}]},
                                  "/internalPartition"),
                                 ({"provides": []}, None), ({}, None)):
                with self.subTest(rule=rule), patch("runner.limits.capture",
                                                    side_effect=capture) as compiler:
                    self.assertEqual(run_one(job, root, "host", 20).status, "PASS")
                    scan, main = compiler.call_args_list
                    self.assertIn("/scanDependencies", scan.args[0])
                    self.assertEqual(scan.args[0][-1], path)
                    self.assertEqual(main.args[0][-1], path)
                    self.assertIn("/Zs", main.args[0])
                    for flag in ("/internalPartition", "/interface"):
                        self.assertEqual(flag in main.args[0], flag == switch)
            failed = CompletedProcess([], 2, b"api.cpp(1): error C1000: scan failed", b"")
            with patch("runner.limits.capture", return_value=failed) as compiler:
                verdict = run_one(job, root, "host", 20)
                self.assertEqual((verdict.status, verdict.phase), ("ERROR", "reference-unit"))
                compiler.assert_called_once()

    def test_msvc_reference(self):
        case = replace(self.case, mode="run", code="", stdout="ok\n", result=42, stdin="data",
                       units=(("part.cppm", "c" * 64), ("m.cppm", "a" * 64),
                              ("impl.cppu", "b" * 64)))
        job, = schedule([case], "host", [], [0], "cl.exe", reference_kind="msvc")
        self.assertEqual(job.level, 0)
        built = CompletedProcess([], 0, b"", b"")
        ran = CompletedProcess([], 42, b"ok\r\n", b"")

        def capture(args, *unused, **kwargs):
            if "/scanDependencies" in args:
                out = args[args.index("/scanDependencies") + 1]
                partition = args[-1].name == "part.cppm"
                unit = {"logical-name": "m:hidden" if partition else "m",
                        "is-interface": not partition}
                out.write_text(json.dumps({"rules": [{"provides": [unit]}]}),
                               encoding="utf-8-sig")
            return built if len(args) > 1 else ran

        with patch("runner.limits.capture", side_effect=capture) as compiler:
            self.assertEqual(run_one(job, Path("."), "host", 20).status, "PASS")
        scan, part, scan_module, module, implementation, main, execute = compiler.call_args_list
        self.assertIn("/scanDependencies", scan.args[0])
        self.assertIn("/internalPartition", part.args[0])
        self.assertIn("/ifcOutput", part.args[0])
        self.assertNotIn("/interface", part.args[0])
        self.assertIn("/scanDependencies", scan_module.args[0])
        self.assertIn("/reference", module.args[0])
        self.assertEqual(main.args[0].count("/reference"), 2)
        self.assertIn("/interface", module.args[0])
        self.assertIn("/ifcOutput", module.args[0])
        self.assertNotIn("/interface", implementation.args[0])
        self.assertIn("/reference", implementation.args[0])
        self.assertIn("/reference", main.args[0])
        self.assertIn("/Od", main.args[0])
        self.assertEqual(execute.args[3], b"data")
        failed = CompletedProcess([], 2, b"partition scan failed", b"")
        with patch("runner.limits.capture", return_value=failed) as compiler:
            verdict = run_one(job, Path("."), "host", 20)
            self.assertEqual((verdict.status, verdict.phase), ("ERROR", "reference-unit"))
            compiler.assert_called_once()
        job = replace(job, case=replace(case, profile="wide-utf8", units=()))
        with patch("runner.limits.capture", return_value=built) as compiler:
            self.assertEqual(run_one(job, Path("."), "host", 20).phase, "reference-translate")
            compiler.assert_called_once()
            self.assertIn("/Zs", compiler.call_args.args[0])

    @unittest.skipUnless(os.name == "nt" and shutil.which("cl.exe") and os.environ.get("LIB"),
                         "requires a Visual Studio developer shell")
    def test_msvc_installed(self):
        cl = shutil.which("cl.exe")
        standards = {}
        features = probe_reference(cl, [], [], "msvc", [20], standards)
        if reference_mode(20, features[20]) != "advertised":
            self.skipTest("cl does not advertise C++20")
        with TemporaryDirectory(prefix="cl reference ") as work:
            directory = Path(work)
            (directory / "answer.cppm").write_text(
                "export module answer;\nexport int value() { return 42; }\n")
            path = directory / "main.cpp"
            path.write_text("import answer;\nint main() { return value(); }\n")
            case = replace(self.case, path=path, mode="run", code="", result=42,
                           units=(("answer.cppm", "a" * 64),))
            job = Invocation(case, "host", 0, cl, reference_kind="msvc",
                             reference_standard=standards[20])
            verdict = run_one(job, Path("."), "host", 30)
            self.assertEqual((verdict.status, verdict.phase), ("PASS", "reference-execute"),
                             verdict.detail)
            (directory / "part.cppm").write_text(
                "module answer:hidden;\nint helper() { return 42; }\n")
            (directory / "answer.cppm").write_text(
                "export module answer;\nimport :hidden;\nexport int value() { return helper(); }\n")
            case = replace(case, units=(("part.cppm", "b" * 64), *case.units))
            verdict = run_one(replace(job, case=case), Path("."), "host", 30)
            self.assertEqual((verdict.status, verdict.phase), ("PASS", "reference-execute"),
                             verdict.detail)
            path.write_text("\nstatic_assert(false);\n")
            job = replace(job, case=replace(self.case, path=path, line=2), level=None)
            verdict = run_one(job, Path("."), "host", 30)
            self.assertEqual((verdict.status, verdict.engine), ("PASS", "msvc"), verdict.detail)
            self.assertEqual(verdict.reference_diagnostic["match"], "expected-line")
            path.write_text("export module sample;\nstatic_assert(false);\n")
            job = replace(job, case=replace(job.case, primary_module_token=True))
            verdict = run_one(job, Path("."), "host", 30)
            self.assertEqual((verdict.status, verdict.engine), ("PASS", "msvc"), verdict.detail)
            self.assertEqual(verdict.reference_diagnostic["match"], "expected-line")
            path.write_text("export module sample;\nexport int value();\n")
            job = replace(job, case=replace(job.case, mode="accept", code="", line=0))
            verdict = run_one(job, Path("."), "host", 30)
            self.assertEqual(verdict.status, "PASS", verdict.detail)

    def test_differential_rows(self):
        key = self.case.id, "c++20"
        row = dict(mode=self.case.mode, source_sha256="digest", unit_sha256={}, observations={})
        checked = dict(row, mode="vm-ub", observations={})
        rows = {key: row, ("other", "c++20"): checked}
        result = dict(id=key[0], standard=key[1], source_sha256="digest", unit_sha256={},
                      status="PASS", phase="reference", expect={"line": 7})
        join({"results": [result]}, rows, "gcc", True)
        self.assertEqual(row["observations"]["gcc"]["expect"], {"line": 7})
        self.assertFalse(checked["observations"])
        for invalid in ([], [result, result], [dict(result, source_sha256="stale")],
                        [dict(result, unit_sha256={"provider.cppm": "stale"})]):
            with self.assertRaises(ValueError):
                join({"results": invalid}, rows, "clang", True)
        with self.assertRaises(ValueError):
            join({"results": [result]}, rows, "cfcpp", False)

    def test_edg_profile_isolation(self):
        self.assertFalse(edg_gnu_flags({}))
        with TemporaryDirectory() as root:
            env = dict(EDG_USE_SYSTEM_HEADERS="1", EDG_GCC_VER_SCRAPE="140200",
                       EDG_GCC_INCL_SCRAPE=root)
            self.assertEqual(edg_gnu_flags(env),
                             ["--g++", "--gnu_version=140200", "--sys_include", root])
        self.assertFalse(edg_gnu_flags(env))
        with patch.dict(os.environ, EDG_USE_SYSTEM_HEADERS="1", EDG_BASE="base"):
            with reference_environment("edg"):
                self.assertNotIn("EDG_USE_SYSTEM_HEADERS", os.environ)
                self.assertEqual(os.environ["EDG_BASE"], "base")
            with reference_environment("edg-gnu"):
                self.assertEqual(os.environ["EDG_USE_SYSTEM_HEADERS"], "1")

    def test_reference_failure_categories(self):
        here = b"fixture.cpp:7:1: error: failure\n"
        elsewhere = b"other.cpp:7:1: error: failure\n"
        note = b"fixture.cpp:7:1: note: why\n"
        for status, message, expected in [
                (0, b"", "accepted"), (1, here, "expected-line"),
                (1, elsewhere + here, "expected-line"), (1, elsewhere + note, "different-file"),
                (1, b"fixture.cpp:71: error: failure\n" + note, "different-line"),
                (1, b"other/fixture.cpp:7: error: failure\n", "different-file"),
                (1, b"fixture.cpp:7: fatal error: failure\n", "expected-line"),
                (1, b"unlocated error\n" + note, "no-location")]:
            proc = CompletedProcess([], status, b"", message)
            verdict = negative_reference(self.case, proc, "reference")
            self.assertEqual(verdict.reference_diagnostic["match"], expected)
            self.assertEqual(verdict.status, "PASS" if expected == "expected-line" else "FAIL")
        fault = CompletedProcess([], 2, b"", here)
        self.assertEqual(negative_reference(self.case, fault, "reference").status, "ERROR")

    def test_edg_reference_diagnostics(self):
        job = Invocation(self.case, "host", None, "cpfe", reference_kind="edg")
        target = b'"fixture.cpp", line 7: error #2933: invalid invocation\n'
        other = b'"other.cpp", line 7: error #2933: invalid invocation\n'
        for status, diagnostic, expected in [
            (2, target, "PASS"), (2, other, "FAIL"), (0, b"", "FAIL"),
            (2, other + target.replace(b"error", b"note"), "FAIL"),
            (2, target.replace(b"line 7", b"line 71"), "FAIL"),
            (0, target.replace(b"error", b"warning"), "FAIL"),
            (4, b'catastrophic error #1696: cannot open source file "version"', "SKIP"),
            (4, b'"fixture.cpp", line 7: catastrophic error #35: #error directive: stop', "PASS"),
            (4, target, "ERROR"),
            (4, b"Command-line error: invalid flag", "ERROR"),
            (2, target + b"Compilation aborted.", "ERROR"), (-11, target, "ERROR")
        ]:
            with self.subTest(diagnostic=diagnostic, status=status):
                proc = CompletedProcess([], status, b"", diagnostic)
                with patch("runner.limits.capture", return_value=proc) as invoke:
                    verdict = run_one(job, Path("."), "host", 1)
                    self.assertEqual(verdict.status, expected)
                    if expected == "PASS":
                        self.assertEqual(verdict.reference_diagnostic["match"], "expected-line")
                        self.assertEqual(verdict.code, "35" if status == 4 else "2933")
                    self.assertIn("--strict", invoke.call_args.args[0])
                    self.assertEqual(invoke.call_args.args[0][-4:-1],
                                     ["--instantiate", "used", "--no_code_gen"])

    def test_edg_instantiation_policy(self):
        for options in (("--instantiate", "none"), ("-tall",), ("-tlocal",),
                        ("--instantiate=local",), ("-t", "used")):
            self.assertEqual(edg.translation_flags(options), ["--no_code_gen"])
        self.assertEqual(edg.translation_flags(("--g++", "-trace")),
                         ["--instantiate", "used", "--no_code_gen"])

    def test_edg_translation_and_execution(self):
        case = replace(self.case, mode="run", code="", stdout="ok\n", result=42)
        jobs = list(schedule([case], "host", ["host", "vm"], [0, 2], "cpfe",
                             reference_kind="edg", reference_only=True))
        self.assertEqual(len(jobs), 1)
        translated = CompletedProcess([], 0, b"", b"")
        with patch("runner.limits.capture", return_value=translated) as invoke:
            verdict = run_one(jobs[0], Path("."), "host", 1)
            row = report_row(jobs[0], verdict, {20: {"dcl.pre": "9"}})
            self.assertEqual(row["expect"], {"translation": "accepted"})
            self.assertEqual(row["engine"], "edg-frontend")
            self.assertEqual(invoke.call_args.args[0][-4:-1],
                             ["--instantiate", "used", "--no_code_gen"])
            self.assertEqual(invoke.call_count, 1)
        job = replace(jobs[0], reference_kind="edg-run", reference="eccp",
                      reference_args=("--g++",))
        for out, expected in ((b"ok\n", "PASS"), (b"ok", "FAIL")):
            proc = CompletedProcess([], 42, out, b"")
            with patch("runner.limits.capture", side_effect=[translated, proc]) as invoke:
                verdict = run_one(job, Path("."), "host", 1)
                self.assertEqual((verdict.status, verdict.engine), (expected, "edg-native"))
                self.assertEqual(invoke.call_count, 2)
                flags = invoke.call_args_list[0].args[0]
                self.assertIn("--strict_gnu", flags)
                self.assertNotIn("--strict", flags)
                self.assertNotIn("--no_code_gen", flags)
                self.assertNotIn("--instantiate", flags)
        for mode in VM_MODES:
            self.assertFalse(list(schedule([replace(case, mode=mode)], "host", ["vm"], [0],
                                           "eccp", reference_kind="edg-run", reference_only=True)))
        modular = replace(case, clauses=("module.unit",))
        with patch("runner.limits.capture") as invoke:
            result = run_one(replace(job, case=modular), Path("."), "host", 1)
            self.assertEqual(result.status, "SKIP")
            invoke.assert_not_called()

    def test_reference_program_signal(self):
        case = replace(self.case, mode="run", code="", result=42)
        job = Invocation(case, "host", 0, "eccp", reference_kind="edg-run")
        events = [CompletedProcess([], 0, b"", b""),
                  CompletedProcess([], -6, b"", b"terminate called")]
        with patch("runner.limits.capture", side_effect=events):
            result = run_one(job, Path("."), "host", 1)
        self.assertEqual((result.status, result.phase, result.code, result.engine),
                         ("FAIL", "reference-execute", "signal.6", "edg-native"))
        self.assertIn("terminate called", result.detail)
        self.assertEqual(compare(replace(case, result=-6), -6, b"", b"").status, "PASS")
        self.assertFalse(compare(case, 1, b"", b"", "reference-execute").code)

    def test_edg_probe(self):
        output = b'CFCPP_PROBE "__EDG_VERSION__" 700\nCFCPP_PROBE "__cplusplus" 202400L\n'
        with patch("runner.limits.capture", return_value=CompletedProcess([], 0, output, b"")):
            values = edg.probe("cpfe", (), "", [26])
            self.assertIn("edition", reference_skip(replace(self.case, year=26), values[26]))
        with patch("runner.limits.capture", return_value=CompletedProcess([], 4, b"", b"")):
            with self.assertRaisesRegex(ValueError, "EDG_BASE"):
                edg.probe("cpfe", (), "", [23])

    def test_negative_oracle(self):
        serialize = lambda: json.dumps(self.record).encode()
        self.assertEqual(self.verdict(serialize()), "PASS")
        self.assertEqual(self.verdict(b"", 0), "FAIL")
        self.assertEqual(self.verdict(serialize(), -11), "ERROR")
        self.assertEqual(self.verdict(serialize() + b"\n" + serialize()), "ERROR")
        self.assertEqual(self.verdict(b"not structured"), "ERROR")
        for key, value in [("line", 6), ("column", 1), ("file", "wrong.hpp")]:
            before = self.record["location"][key]
            self.record["location"][key] = value
            self.assertEqual(self.verdict(serialize()), "FAIL")
            self.record["location"][key] = before
        self.record["code"] = "E.parse"
        self.assertEqual(self.verdict(serialize()), "FAIL")
        self.record["code"] = "E.input"
        self.assertEqual(self.verdict(serialize()), "ERROR")

    def test_execution_oracle(self):
        case = replace(self.case, mode="run", stdout="hi\n", result=4)
        self.assertEqual(compare(case, 4, b"hi\n", b"").status, "PASS")
        for args in [(5, b"hi\n", b""), (4, b"hi", b""), (4, b"hi\n", b"x")]:
            self.assertEqual(compare(case, *args).status, "FAIL")

    def test_windows_text_output(self):
        case = replace(self.case, mode="run", stdout="hi\n\0", stderr="\r!\n", result=4)
        for out, err in [(b"hi\n\0", b"\r!\n"), (b"hi\r\n\0", b"\r!\r\n")]:
            self.assertEqual(compare(case, 4, out, err, windows_text=True).status, "PASS")
        self.assertEqual(compare(case, 4, b"hi\r\n\0", b"\r!\n").status, "FAIL")
        for out in (b"hi\r\0", b"hi\r\r\n\0", b"hi\r\n"):
            self.assertEqual(compare(case, 4, out, b"\r!\n", windows_text=True).status, "FAIL")

    def test_known_failure_narrowness(self):
        gap = Gap("front", "E.parse", "feature missing", "virtual method")
        failure = Verdict("FAIL", "front", "unsupported virtual method", "E.parse")
        self.assertEqual(outcome(failure, gap).status, "XFAIL")
        for other in [replace(failure, code="E.sema"), replace(failure, phase="execute"),
                      replace(failure, detail="missing brace")]:
            self.assertEqual(outcome(other, gap).status, "FAIL")
        for status in ("SKIP", "ERROR"):
            self.assertEqual(outcome(replace(failure, status=status), gap).status, status)
        self.assertEqual(outcome(Verdict("PASS", "execute"), gap).status, "XPASS")

    def test_no_native_or_reference_ub_execution(self):
        jobs = list(schedule([replace(self.case, mode=mode) for mode in VM_MODES],
                             "host", ["host", "vm"], [0, 2], "g++"))
        self.assertEqual(len(jobs), 2 * len(VM_MODES))
        self.assertTrue(all(job.target == "vm" and not job.reference for job in jobs))

    def test_reports_distinguish_gaps(self):
        results = [dict(status=s, id="case", configuration="cfg", clauses={}, phase="front",
                        detail="<failure>\x00") for s in ["PASS", "FAIL", "ERROR", "XFAIL", "XPASS", "SKIP"]]
        with TemporaryDirectory() as tmp:
            dest = Path(tmp) / "results" / "report.xml"
            write(dest, junit({"results": results, "counts": counts(results)}))
            root = ET.parse(dest).getroot()
        self.assertEqual(root.find("testcase/failure").text, "<failure>?")
        self.assertEqual(root.attrib["tests"], "6")
        self.assertEqual(root.attrib["failures"], "2")
        self.assertEqual(root.attrib["skipped"], "2")
        self.assertEqual(root.attrib["errors"], "1")

    def test_worker_limits(self):
        self.assertEqual(worker_count(None, None), 4)
        self.assertEqual(worker_count(3, None), 3)
        self.assertEqual(worker_count(None, "msvc"), 1)
        for platform, kind, workers in (("nt", "msvc", 2), ("posix", "msvc", 1),
                                        ("nt", "gnu", 1), ("posix", "gnu", 1),
                                        ("nt", "edg-run", 1)):
            with self.subTest(platform=platform, kind=kind), patch("run.os.name", platform):
                self.assertEqual(worker_count(2, kind), workers)

    @unittest.skipUnless(os.name == "nt", "requires private Windows jobs")
    def test_windows_parallel_jobs(self):
        # Each job gets its own inherited handles, directory and environment.
        source = ("import os, sys\n"
                  "data = sys.stdin.buffer.read()\n"
                  "open('data', 'wb').write(data)\n"
                  "sys.stderr.write(os.environ['PROBE'])\n"
                  "sys.stdout.buffer.write(open('data', 'rb').read())\n")

        def echo(i):
            with TemporaryDirectory() as cwd:
                data = bytes([i, 0, 255])
                result = limits.capture([sys.executable, "-I", "-S", "-c", source], cwd=cwd,
                                        env=dict(os.environ, PROBE=str(i)), data=data)
                self.assertEqual((result.returncode, result.stdout, result.stderr),
                                 (0, data, str(i).encode()))
                return i

        with ThreadPoolExecutor(max_workers=2) as pool:
            self.assertEqual(list(bounded_map(pool, echo, range(6), 4)), list(range(6)))

    def test_bounded_submission(self):
        items = iter(range(10))
        seen = []

        def source():
            for i in items:
                seen.append(i)
                yield i

        with ThreadPoolExecutor(max_workers=2) as pool:
            output = bounded_map(pool, lambda i: i * i, source(), 4)
            self.assertEqual(next(output), 0)
            self.assertEqual(seen, list(range(4)))
            self.assertEqual(list(output), [i * i for i in range(1, 10)])
            self.assertEqual(list(bounded_map(pool, int, [], 2)), [])

    def test_live_progress(self):
        rows = [dict(status=s, id=f"case-{i}", configuration="cfg")
                for i, s in enumerate(["PASS", "ERROR", "PASS", "XFAIL", "FAIL", "SKIP", "PASS"])]
        stream = StringIO()
        self.assertEqual(list(progress(rows, 0, len(rows), stream)), rows)
        self.assertEqual(stream.getvalue(), "")
        self.assertEqual(list(progress(rows, 3, len(rows), stream)), rows)
        records = [json.loads(line) for line in stream.getvalue().splitlines()]
        self.assertEqual([r["completed"] for r in records], [0, 2, 3, 5, 6, 7])
        for record in records:
            self.assertEqual(record["format"], "cfcpp.progress/1")
            self.assertEqual(record["total"], len(rows))
            self.assertEqual(record["counts"], counts(rows[:record["completed"]]))
        self.assertEqual(records[1]["id"], "case-1")
        self.assertEqual(records[-1]["status"], "PASS")

    def test_edition_index(self):
        cases, data = load_cases()
        load_gaps(cases)
        reviewed_cases(cases, data, {})
        self.assertNotIn("expr.assign", data[23])
        self.assertEqual(data[26]["expr.assign"], "7.6.19")
        self.assertNotIn("cpp.embed", data[20])
        self.assertEqual(data[26]["cpp.embed"], "15.4")


if __name__ == "__main__":
    unittest.main(verbosity=2)
