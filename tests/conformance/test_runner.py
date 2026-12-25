"""Regression tests for the test oracles themselves."""
from dataclasses import replace
from concurrent.futures import ThreadPoolExecutor
from io import StringIO
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
from runner import edg
from runner.snapshot import snapshot, TOOLS
from subprocess import CompletedProcess
import unittest
from unittest.mock import patch
import xml.etree.ElementTree as ET

from inventory import edition, observations, requirements, reviewed_cases
from runner.execute import Invocation, Translation, Verdict, compare, diagnostic, outcome, run_one
from runner.plan import Case, Gap, load_cases, load_gaps, VM_MODES
from run import (bounded_map, counts, junit, progress, schedule, sweeps, runtime_roots,
                 report_row, reference_skip, write)


class TestHarness(unittest.TestCase):
    def setUp(self):
        self.case = Case("suite/example", Path("fixture.cpp"), "", "unit test", 20, "diagnose",
                         ("dcl.pre",), "E.static_assert", 7, 3)
        self.record = {"code": self.case.code, "severity": "error", "message": "assertion failed",
                       "location": {"file": "fixture.cpp", "line": 7, "column": 3}}

    def verdict(self, data, rc=1):
        p = CompletedProcess([], rc, b"", data)
        return diagnostic(p, "check", self.case, True).status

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

    def test_snapshot_isolated(self):
        with TemporaryDirectory() as work:
            prefix = Path(work)
            source = prefix / "install/bin"
            source.mkdir(parents=True)
            (source / "cfcpp").write_bytes(b"first compiler")
            for name in TOOLS[1:]:
                (source / name).symlink_to("cfcpp")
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
            case = replace(self.case, path=file, sha256=hashlib.sha256(file.read_bytes()).hexdigest())
            root = prefix / "snapshot"
            root.mkdir()
            binary, frozen, hashes = snapshot(source, [case], root, base)
            (base.parent / "emulate.py").write_bytes(b"changed test model")
            self.assertEqual((root / "models/emulate.py").read_bytes(), b"test model")
            (source / "cfcpp").write_bytes(b"second compiler")
            (headers / "string").write_bytes(b"second header")
            file.write_bytes(b"second case")
            self.assertEqual((binary / "cfcpp-fe").read_bytes(), b"first compiler")
            self.assertEqual((root / "lib/cfcpp/c++/include/string").read_bytes(), b"first header")
            self.assertEqual(frozen[0].path.read_bytes(), b"first case")
            self.assertEqual(hashes["tools"]["cfcpp-vm"], hashes["tools"]["cfcpp"])
            second = prefix / "new"
            second.mkdir()
            with self.assertRaises(ValueError):
                snapshot(source, [case], second, base)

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
        with patch("runner.execute.invoke", return_value=CompletedProcess([], 0, b"", b"")) as compiler:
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
        with patch("runner.execute.invoke", side_effect=replies) as calls:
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
        for hosted, flags in ((False, ["-ffreestanding"]), (True, ["--sysroot=/sysroot"])):
            case = replace(self.case, mode="run", result=0, hosted=hosted)
            job = Invocation(case, host, 0, sysroot=Path("/sysroot") if hosted else None)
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
                with patch("runner.execute.invoke", return_value=proc) as invoke:
                    verdict = run_one(job, Path("."), "host", 1)
                    self.assertEqual(verdict.status, expected)
                    if expected == "PASS":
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
        with patch("runner.execute.invoke", return_value=translated) as invoke:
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
            with patch("runner.execute.invoke", side_effect=[translated, proc]) as invoke:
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
        with patch("runner.execute.invoke") as invoke:
            result = run_one(replace(job, case=modular), Path("."), "host", 1)
            self.assertEqual(result.status, "SKIP")
            invoke.assert_not_called()

    def test_reference_program_signal(self):
        case = replace(self.case, mode="run", code="", result=42)
        job = Invocation(case, "host", 0, "eccp", reference_kind="edg-run")
        events = [CompletedProcess([], 0, b"", b""),
                  CompletedProcess([], -6, b"", b"terminate called")]
        with patch("runner.execute.invoke", side_effect=events):
            result = run_one(job, Path("."), "host", 1)
        self.assertEqual((result.status, result.phase, result.code, result.engine),
                         ("FAIL", "reference-execute", "signal.6", "edg-native"))
        self.assertIn("terminate called", result.detail)
        self.assertEqual(compare(replace(case, result=-6), -6, b"", b"").status, "PASS")
        self.assertFalse(compare(case, 1, b"", b"", "reference-execute").code)

    def test_edg_probe(self):
        output = b'CFCPP_PROBE "__EDG_VERSION__" 700\nCFCPP_PROBE "__cplusplus" 202400L\n'
        with patch("runner.edg.subprocess.run", return_value=CompletedProcess([], 0, output, b"")):
            values = edg.probe("cpfe", (), "", [26])
            self.assertIn("edition", reference_skip(replace(self.case, year=26), values[26]))
        with patch("runner.edg.subprocess.run", return_value=CompletedProcess([], 4, b"", b"")):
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
