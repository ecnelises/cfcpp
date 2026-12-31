#!/usr/bin/env python3
"""End-to-end tests. Execute from the source root with make test."""
import copy
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

BIN = Path(sys.argv.pop(1) if len(sys.argv) > 1 else "build/bin").resolve()
ROOT = Path(__file__).resolve().parents[1]
LOOP = ROOT / "tests/ir/loop.json"
TOOL_TIMEOUT = int(os.environ.get("CFCPP_TEST_TIMEOUT", "20"))
if TOOL_TIMEOUT <= 0:
    raise ValueError("CFCPP_TEST_TIMEOUT must be a positive number of seconds")


def command(name):
    path = BIN / ("cfcpp" + ("-" + name if name else ""))
    if os.name == "nt" and name in ("sysroot", "verify"):
        return [sys.executable, str(path) + ".py"]
    return [str(path)]


def tool(name, *args, input=None, ok=True, cwd=None):
    cmd = [*command(name), *map(str, args)]
    # Preserve line endings, embedded NULs and exact JSON Lines size limits.
    data = input.encode() if input is not None else None
    p = subprocess.run(cmd, input=data, capture_output=True, timeout=TOOL_TIMEOUT, cwd=cwd)
    if p.returncode != (0 if ok else 1):
        stdout = p.stdout[-2000:].decode(errors="replace")
        stderr = p.stderr[:2000].decode(errors="replace")
        raise AssertionError(f"{cmd} returned {p.returncode}\n{stdout}\n{stderr}")
    return (p.stdout if ok else p.stderr).decode()


class Driver(unittest.TestCase):
    def test_llvm_unit_results(self):
        from llvm_cmake_check import unit_results

        cases = [{"name": "Run", "status": "RUN", "result": "COMPLETED"},
                 {"name": "Skip", "status": "RUN", "result": "SKIPPED"},
                 {"name": "DISABLED_Off", "status": "NOTRUN", "result": "SUPPRESSED"}]
        counts = {"tests": 3, "failures": 0, "errors": 0, "disabled": 1}
        suite = dict(counts, name="Group", testsuite=cases)
        data = dict(counts, testsuites=[suite])
        self.assertEqual(unit_results("Example", data),
                         {"passed": ["Group.Run"], "skipped": ["Group.Skip"],
                          "disabled": ["Group.DISABLED_Off"]})
        for change in (lambda d, s, t: d.update(errors=1),
                       lambda d, s, t: d.update(tests=4),
                       lambda d, s, t: s.update(disabled=0),
                       lambda d, s, t: s.update(failures=1),
                       lambda d, s, t: t.pop(),
                       lambda d, s, t: t[1].update(name="Run"),
                       lambda d, s, t: t[0].update(result="SKIPPED"),
                       lambda d, s, t: t[0].update(result="UNKNOWN"),
                       lambda d, s, t: t[0].update(failures=[{"failure": "bad"}])):
            with self.subTest(line=change.__code__.co_firstlineno):
                bad = copy.deepcopy(data)
                group, = bad["testsuites"]
                change(bad, group, group["testsuite"])
                with self.assertRaises(ValueError):
                    unit_results("Example", bad)

    def test_implicit_array_lifetime_limit(self):
        # Compact arrays without extended owners must still use a counted loop.
        plain = "struct S{int n=42;}; S a[66000]{};"
        shared = "int n; struct S{const int& x=n;}; S a[66000]{};"
        separate = "struct S{const int& x=42;}; S a[65537]{};"
        for source in (plain, shared):
            tool("", "--target=vm", "-fsyntax-only", "-", input=source)
        diagnostic = tool("", "--target=vm", "-fsyntax-only", "-", input=separate, ok=False)
        self.assertIn("E.init.limit", diagnostic)

    def test_windows_link_machine(self):
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for flag in ("/machine:arm64", "/machine:", "/MACHINE:X86", "/Machine:x64,bad",
                         "/INCREMENTAL:", "/incremental:yes", "/INCREMENTAL:NO,extra"):
                error = tool("", flag, "--target=" + target, "missing.obj", ok=False)
                self.assertIn("E.driver.pe", error)
            error = tool("", "--target=" + target, "/MACHINE:X64", "-c", "-", ok=False)
            self.assertIn("E.driver.pe", error)
        for flags in (("/MaChInE:x64", "--target=x86_64-linux"),
                      ("--target=vm", "/machine:x64"),
                      ("/Incremental:No", "--target=x86_64-linux")):
            self.assertIn("E.driver.pe", tool("", *flags, "missing.obj", ok=False))
        self.assertIn("E.driver.target.abi",
                      tool("", "/machine:x64", "--target=x86_64-windows", ok=False))
        error = tool("", "-c", "--", "/machine:x64", ok=False)
        self.assertNotIn("E.driver.pe", error)
        self.assertIn("E.driver.pe", tool("", "--driver-mode=cl", "a.obj", "/link",
                                          "/INCREMENTAL:YES", ok=False))

    def test_section_retention_flags(self):
        for target in ("vm", "aarch64-darwin"):
            error = tool("", "--target=" + target, "-Wl,--gc-sections", "missing.o", ok=False)
            self.assertIn("E.driver.sections", error)
        error = tool("", "--target=x86_64-windows-msvc", "-Wl,--no-gc-sections",
                     "-c", "-", ok=False)
        self.assertIn("E.driver.sections", error)
        error = tool("", "--driver-mode=cl", "a.obj", "/link", "/OPT:REF,ICF", ok=False)
        self.assertIn("E.driver.cl", error)
        error = tool("", "-Wl,--gc-sections,--unknown", "a.obj", ok=False)
        self.assertIn("unknown option", error)

    def test_explicit_windows_target(self):
        old = "x86_64-windows"
        gnu = old + "-gnu"
        msvc = old + "-msvc"
        names = tool("", "--list-targets").splitlines()
        self.assertNotIn(old, names)
        self.assertIn(gnu, names)
        self.assertIn(msvc, names)
        self.assertNotEqual(json.loads(tool("", "--version", "--json"))["host"], old)
        for name in ("", "fe", "check", "opt", "vm", "codegen", "cl", "scan-deps"):
            error = tool(name, "--target=" + old, "--json", "--version", ok=False)
            self.assertEqual(json.loads(error)["code"], "E.driver.target.abi")
            self.assertIn(gnu, error)
            self.assertIn(msvc, error)
        for flags in (["--target", old], ["-target", old], ["-target=" + old],
                      ["--target=" + old, "--target=" + gnu]):
            self.assertIn("E.driver.target.abi", tool("", *flags, "--version", ok=False))
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            (base / "options").write_text("--target=" + old + " -c missing.cpp -o obj")
            self.assertIn("E.driver.target.abi", tool("", "@options", ok=False, cwd=base))
            self.assertFalse((base / "obj").exists())

    def test_legacy_windows_artifacts(self):
        old = "x86_64-windows"
        gnu = "--target=" + old + "-gnu"
        msvc = "--target=" + old + "-msvc"
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)

            def historical(file):
                path = base / file
                image = json.loads(path.read_bytes())
                self.assertEqual(image["target"], old + "-gnu")
                image["target"] = old
                path.write_text(json.dumps(image))

            tool("fe", gnu, "-", "-o", "old.cfir", input="int main(){return 42;}", cwd=base)
            historical("old.cfir")
            module = json.loads(tool("opt", "old.cfir", cwd=base))
            self.assertEqual(module["target"], old + "-gnu")
            self.assertEqual(json.loads(tool("vm", "old.cfir", cwd=base))["result"], 42)
            tool("", gnu, "-c", "old.cfir", cwd=base)
            error = tool("", msvc, "-c", "old.cfir", cwd=base, ok=False)
            self.assertIn("input target does not match", error)
            (base / "m.cppm").write_text("export module M;\nexport int answer(int);\n")
            (base / "client.cpp").write_text("import M;\nstatic_assert(sizeof(answer(0)) == 4);\n")
            for mode in ([], ["--module-import-only"], ["--module-semantic-only"]):
                tool("", gnu, "--precompile", *mode, "m.cppm", "-o", "M.cfmi", cwd=base)
                historical("M.cfmi")
                flags = ("--module-file=M.cfmi", "-fsyntax-only", "client.cpp")
                tool("", gnu, *flags, cwd=base)
                self.assertIn("E.module.target", tool("", msvc, *flags, cwd=base, ok=False))
            tool("", gnu, "-fsyntax-only", "--odr-output=old.cfodr", "-",
                 input="int value() { return 42; }", cwd=base)
            historical("old.cfodr")
            tool("", gnu, "-fsyntax-only", "old.cfodr", cwd=base)
            self.assertIn("E.odr.target", tool("", msvc, "-fsyntax-only", "old.cfodr",
                                               cwd=base, ok=False))

    def test_dependency_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            for folder in ("sys", "inc dir"):
                (base / folder).mkdir()
            (base / "inc dir" / "user #$.hpp").write_text(
                '#pragma once\n#include <vendor.hpp>\ninline int f() { return N; }\n')
            (base / "sys" / "vendor.hpp").write_text('#include <detail.hpp>\n')
            (base / "inc dir" / "detail.hpp").write_text("#define N 42\n")
            (base / "query.hpp").write_text("")
            (base / "data.bin").write_bytes(bytes([42, 0]))
            src = base / "a file.cpp"
            src.write_text(
                '#include <user #$.hpp>\n#include <user #$.hpp>\n'
                '#if !__has_include("query.hpp")\n#error missing\n#endif\n'
                '#if 0\n#include <inactive.hpp>\n#endif\n'
                'int values[] = {\n#embed "data.bin"\n};\nint g() { return f(); }\n')
            flags = ("-std=c++26", "-I", "inc dir", "-isystem", "sys", src.name)
            common = [r"a\ file.cpp", r"inc\ dir/user\ \#$$.hpp", "query.hpp", "data.bin"]
            vendor = ["sys/vendor.hpp", r"inc\ dir/detail.hpp"]
            for option in ("-M", "-MM"):
                data = tool("", *flags, option, "-MT", "one two", "-MQbuilt #$ file",
                            "-MP", cwd=base)
                self.assertTrue(data.startswith(r"one two built\ \#$$\ file: "))
                self.assertNotIn("inactive.hpp", data)
                for name in common:
                    self.assertEqual(data.count(name), 1 if name == common[0] else 2)
                for name in vendor:
                    self.assertEqual(name in data, option == "-M")
                self.assertIn("\ndata.bin:\n", data)
            self.assertFalse((base / "a file.obj").exists())
            out = base / "file.d"
            tool("", *flags, "-c", "-MD", "-MF", out.name, "-o", "a file.obj", cwd=base)
            data = out.read_text()
            self.assertTrue(data.startswith(r"a\ file.obj: "))
            for name in common + vendor:
                self.assertEqual(data.count(name), 1)
            tool("", *flags, "-MMD", "-MFfile.d", "-MTobj", "-fsyntax-only", cwd=base)
            self.assertEqual(out.read_text(), "obj: " + " \\\n  ".join(common) + "\n")
            (base / "other.cpp").write_text("int x;\n")
            tool("", *flags, "-MD", "-c", "other.cpp", cwd=base)
            self.assertIn("data.bin", (base / "a file.d").read_text())
            self.assertNotIn("data.bin", (base / "other.d").read_text())
            for opts in (["-MF", "a.d"], ["-MMD", "-MF", "other.cpp"],
                         ["-MD", "-MF", "other.obj", "--target=x86_64-windows-gnu"],
                         ["-MD", "-MFsame.d", src.name], ["-MMD", "-MQ", ""]):
                with self.subTest(opts=opts):
                    self.assertIn("E.driver", tool("", "-c", "other.cpp", *opts,
                                                   cwd=base, ok=False))
            self.assertEqual((base / "other.cpp").read_text(), "int x;\n")
            self.assertIn("E.driver.dependencies",
                          tool("", *flags, "-M", "-MFdata.bin", ok=False, cwd=base))
            self.assertEqual((base / "data.bin").read_bytes(), bytes([42, 0]))

    def test_forced_includes(self):
        with tempfile.TemporaryDirectory(prefix="cfcpp forced ") as tmp:
            root = Path(tmp)
            for folder in ("src", "inc", "sys"):
                (root / folder).mkdir()
            (root / "config.hpp").write_text(
                '#pragma once\n#if !defined(BASE) || defined(OLD)\n#error macros\n#endif\n'
                '#define VALUE (BASE + 1)\n')
            (root / "src/config.hpp").write_text('#error source-relative lookup\n')
            (root / "src/chosen.hpp").write_text('#error source-relative fallback\n')
            (root / "inc/chosen.hpp").write_text(
                '#if VALUE != 41\n#error order\n#endif\n#include "more.hpp"\n')
            (root / "inc/more.hpp").write_text('#define ANSWER (VALUE + 1)\n')
            (root / "sys/system forced.hpp").write_text('#define READY 1\n')
            src = "src/test.cpp"
            (root / src).write_text(
                'static_assert(__LINE__ == 1 && READY && ANSWER == 42);\n'
                'int main() { return ANSWER; }\n')
            args = ["-include", "config.hpp", "-includechosen.hpp", "--include=config.hpp",
                    "-include", "system forced.hpp", "-DBASE=40", "-DOLD", "-UOLD",
                    "-Iinc", "-isystem", "sys"]
            (root / "flags.rsp").write_text(subprocess.list2cmdline(args), encoding="utf-8-sig")
            report = json.loads(tool("", "--run", "--json", "@flags.rsp", src, cwd=root))
            self.assertEqual(report["result"], 42)
            for option in ("-M", "-MM"):
                deps = tool("", *args, option, src, cwd=root)
                for file in (src, "config.hpp", "inc/chosen.hpp", "inc/more.hpp"):
                    self.assertEqual(deps.count(file), 1)
                self.assertEqual(r"sys/system\ forced.hpp" in deps, option == "-M")
            rule = json.loads(tool("scan-deps", "--format=full", *args, src, cwd=root))["rules"][0]
            self.assertEqual(rule["files"], [src, "config.hpp", "inc/chosen.hpp",
                                             "inc/more.hpp", "sys/system forced.hpp"])
            self.assertEqual(rule["includes"][0]["from"], src)
            self.assertEqual(rule["includes"][2]["from"], "inc/chosen.hpp")
            self.assertIn("main", tool("", *args, "-E", src, cwd=root))
            tool("", "-include", str(root / "inc/more.hpp"), "-DVALUE=41", "-fsyntax-only",
                 "-", input="static_assert(ANSWER == 42);", cwd=root)
            for bad in (["-include"], ["--include="], ["-include", "missing.hpp", src]):
                self.assertIn("error", tool("", "-E", *bad, cwd=root, ok=False))

    def test_cl_forced_includes(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for folder in ("src", "inc"):
                (root / folder).mkdir()
            (root / "config.hpp").write_text("#error working directory\n")
            (root / "src/config.hpp").write_text('#pragma once\n#include "nested.hpp"\n')
            (root / "src/nested.hpp").write_text("#define BASE 40\n")
            (root / "inc/other file.hpp").write_text(
                '#if BASE != 40\n#error order\n#endif\n#define VALUE (BASE + 2)\n')
            for file in ("one", "two"):
                (root / f"src/{file}.cpp").write_text("static_assert(VALUE == 42);\n")
            opts = ["/Iinc", "/FIconfig.hpp", "/FI", "other file.hpp", "/FIconfig.hpp"]
            tool("", "--driver-mode=cl", *opts, "/Zs", "src/one.cpp", "src/two.cpp", cwd=root)
            notes = tool("cl", *opts, "/showIncludes", "/c", "src/one.cpp", cwd=root)
            self.assertEqual(notes.splitlines(), [
                "Note: including file: " + str(root / "src/config.hpp"),
                "Note: including file:  " + str(root / "src/nested.hpp"),
                "Note: including file: " + str(root / "inc/other file.hpp")])
            self.assertIn("missing argument", tool("cl", "/FI", cwd=root, ok=False))

    def test_forced_include_header_unit(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "config.hpp").write_text("#define PRIMARY 42\n")
            (root / "unit.hpp").write_text(
                "#ifdef PRIMARY\n#error primary prefix inside header unit\n#endif\n"
                "inline int get(int i) { return i; }\n")
            (root / "main.cpp").write_text(
                'import "unit.hpp";\nint main() { return get(PRIMARY); }\n')
            run = tool("", "--run", "--json", "-include", "config.hpp", "main.cpp", cwd=root)
            self.assertEqual(json.loads(run)["result"], 42)

    def test_scan_object_and_dependencies(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "nested.hpp").write_text("#define NEED_DETAIL 1\n")
            (root / "config file.hpp").write_text('#include "nested.hpp"\n')
            src = root / "a file.cppm"
            src.write_text('module;\n#include "config file.hpp"\n'
                           'export module Service;\n#if NEED_DETAIL\n'
                           'export import :detail;\n#endif\n')
            name = "dir with spaces/a file.cppm.obj"
            for fmt in ("p1689", "full"):
                tool("", "--scan-deps", "--scan-object", name, "--format=" + fmt,
                     "-MD", "-MF", "scan.d", "-MQ", "out file.ddi", "-o", "out file.ddi",
                     src.name, cwd=root)
                rule, = json.loads((root / "out file.ddi").read_text())["rules"]
                self.assertEqual(rule["primary-output"], name)
                self.assertEqual(rule["provides"][0]["logical-name"], "Service")
                self.assertEqual(rule["requires"][0]["logical-name"], "Service:detail")
                text = (root / "scan.d").read_text()
                self.assertTrue(text.startswith(r"out\ file.ddi: a\ file.cppm"), text)
                self.assertIn(r"config\ file.hpp", text)
                self.assertIn("nested.hpp", text)
            rule, = json.loads(tool("scan-deps", "--scan-object=" + name, src.name,
                                    cwd=root))["rules"]
            self.assertEqual(rule["primary-output"], name)
            for flags in (("--scan-object=",), ("--scan-object=a.obj", src.name),
                          ("-M",), ("-MD", "-MF", "-"),
                          ("-o", src.name), ("--scan-object=a.obj", "-o", "a.obj"),
                          ("-MD", "-MF", "scan.ddi", "-o", "scan.ddi"),
                          ("-MD", "-MF", "a.obj", "--scan-object=a.obj")):
                err = tool("scan-deps", *flags, src.name, cwd=root, ok=False)
                self.assertIn("E.driver.dependencies", err, flags)
            err = tool("", "-c", "--scan-object=a.obj", src.name, cwd=root, ok=False)
            self.assertIn("E.driver.dependencies", err)

    def test_header_unit_and_bmi_dependencies(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            (base / "h.hpp").write_text("inline int answer() { return 42; }\n")
            (base / "a.cpp").write_text('import "h.hpp";\nint main(){ return answer(); }\n')
            tool("", "-c", "-MD", "a.cpp", cwd=base)
            self.assertIn("h.hpp", (base / "a.d").read_text())
            (base / "m.cppm").write_text("export module M;\nexport int value() { return 42; }\n")
            tool("", "--precompile", "m.cppm", "-o", "M.cfmi", cwd=base)
            (base / "a.cpp").write_text("import M;\nint main(){ return value(); }\n")
            tool("", "-MD", "-c", "a.cpp", "--module-path=.", cwd=base)
            self.assertIn("M.cfmi", (base / "a.d").read_text())

    def test_show_includes(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            (base / "nested.hpp").write_text("#define VALUE 42\n")
            (base / "h.hpp").write_text('#pragma once\n#include "nested.hpp"\n')
            (base / "source.cpp").write_text(
                '#include "h.hpp"\n#include "h.hpp"\nstatic_assert(VALUE == 42);\n')
            notes = tool("cl", "/showIncludes", "/c", "source.cpp", cwd=base)
            self.assertEqual(notes.splitlines(),
                             ["Note: including file: " + str(base / "h.hpp"),
                              "Note: including file:  " + str(base / "nested.hpp")])

    def test_warning_output(self):
        for mode, flags, quiet in [
            ([], ["-std=c++23", "--target=vm", "-fsyntax-only"], "-w"),
            (["--driver-mode=cl"], ["/std:c++23preview", "/Zs"], "/w"),
            (["--driver-mode=cl"], ["/std:c++23preview", "/Zs"], "/W0"),
            (["--driver-mode=cl"], ["/std:c++23preview", "/Zs"], "-W0"),
        ]:
            for fmt in ([], ["--json"]):
                with self.subTest(quiet=quiet, fmt=fmt):
                    args = [*command(""), *mode, *flags, *fmt]
                    source = b"#warning warning_marker\n"
                    loud = subprocess.run([*args, "-"], input=source, capture_output=True,
                                          timeout=TOOL_TIMEOUT, check=True)
                    self.assertIn(b"warning_marker", loud.stderr)
                    silent = subprocess.run([*args, quiet, "-"], input=source,
                                            capture_output=True, timeout=TOOL_TIMEOUT,
                                            check=True)
                    self.assertEqual(silent.stderr, b"")
                    self.assertEqual(silent.stdout, loud.stdout)
                    if fmt:
                        self.assertEqual(json.loads(loud.stderr)["code"], "W.cpp")
                        self.assertEqual(json.loads(silent.stdout)["sources"][0]["warnings"], 1)
                    errors = tool("", *mode, quiet, *flags, *fmt, "-", ok=False,
                                  input="#warning warning_marker\n#error required_marker\n")
                    self.assertNotIn("warning_marker", errors)
                    self.assertIn("required_marker", errors)
                    if fmt:
                        self.assertEqual(json.loads(errors)["code"], "E.cpp")
        errors = tool("", "-w", "-Wunknown-cfcpp", "-fsyntax-only", "-", input="", ok=False)
        self.assertIn("-Wunknown-cfcpp", errors)

    def test_cl_arguments(self):
        with tempfile.TemporaryDirectory(prefix="cfcpp switches ") as tmp:
            base = Path(tmp)
            (base / "inc dir").mkdir()
            (base / "inc dir" / "config.hpp").write_text(
                "#if !defined(_WIN64) || !defined(_MT) || !defined(_DLL) || defined(OLD)\n"
                "#error wrong environment\n#endif\nstatic_assert(VALUE == 42);\n")
            src = base / "a.b file.cpp"
            src.write_text('#include "config.hpp"\nint answer() { return VALUE; }\n')
            other = base / "client.cpp"
            other.write_text("int answer(); int main() { return answer(); }\n")
            opts = ["/nologo", "/MD", "/EHsc", "/GR", "/utf-8", "/permissive-",
                    "/Zc:__cplusplus", "/I", "inc dir", "/DVALUE=42", "/D", "OLD", "/UOLD"]
            for flag, value in [("20", 202002), ("23preview", 202302), ("latest", 202400)]:
                out = tool("", "--driver-mode=cl", *opts, "/std:c++" + flag, "/Zs", "-",
                           input=f"static_assert(__cplusplus >= {value}L);", cwd=base)
                self.assertEqual(out, "")
            output = base / "obj dir"
            output.mkdir()
            args = [*opts, "/O2", "/std:c++20", "/c", src.name, other.name,
                    "/Fo" + output.name + os.sep]
            (base / "options file.rsp").write_text(subprocess.list2cmdline(args),
                                                   encoding="utf-8-sig")
            tool("cl", "@options file.rsp", cwd=base)
            for path in (output / "a.b file.obj", output / "client.obj"):
                self.assertEqual(path.read_bytes()[:2], b"\x64\x86")
            tool("", "--driver-mode=cl", *opts, "/Od", "/c", src.name,
                 "/Fo:single unit", cwd=base)
            self.assertEqual((base / "single unit.obj").read_bytes()[:2], b"\x64\x86")
            (base / "old.c").write_text("template<class T> struct A {};\n")
            self.assertIn("E.driver.cl", tool("cl", "/Zs", "old.c", ok=False, cwd=base))
            tool("cl", "/Zs", "/TP", "old.c", cwd=base)

    def test_windows_default_libraries(self):
        source = "__declspec(dllexport) int answer() { return 42; }\n"
        for abi, flags, hosted in (("msvc", [], True), ("gnu", [], False),
                                   ("msvc", ["-ffreestanding"], False),
                                   ("msvc", ["-nostdlib"], False)):
            with self.subTest(abi=abi, flags=flags):
                asm = tool("", "--target=x86_64-windows-" + abi, *flags,
                           "-S", "-o", "-", "-", input=source).lower()
                self.assertIn("/export:", asm)
                for lib in ("msvcrt", "vcruntime", "ucrt", "kernel32", "synchronization", "oldnames"):
                    self.assertEqual("/defaultlib:" + lib in asm, hosted)
        with tempfile.TemporaryDirectory() as tmp:
            for flags in ([], ["/Zl"]):
                value = int(bool(flags))
                check = f"#if defined(_VC_NODEFAULTLIB) != {value}\n#error /Zl\n#endif\n"
                tool("cl", "/nologo", "/MD", *flags, "/c", "/Foone.obj", "-",
                     input=check + source, cwd=tmp)
                obj = (Path(tmp) / "one.obj").read_bytes().lower()
                self.assertIn(b"/export:", obj)
                self.assertEqual(b"/defaultlib:" in obj, not flags)

    def test_driver_rejects_unsupported_modes(self):
        self.assertIn("unsupported driver mode", tool("", "--driver-mode=c", ok=False))
        for flags in (["/TC"], ["/MT"], ["/MDd"], ["/GR-"], ["/Zi"], ["/W4"],
                      ["/WX"], ["/std:c++17"], ["/Fo", "/c"], ["/link", "/DEBUG"],
                      ["/c", "/Fofile", "-o", "other"], ["/c", "/Feprogram"],
                      ["/c", "a.cpp", "b.cpp", "/Foone.obj"], ["--target=vm"]):
            with self.subTest(flags=flags):
                error = tool("", "--driver-mode=cl", *flags, ok=False)
                self.assertIn("E.driver.", error)

    def test_response_and_multiple_sources(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            src = base / "name one.cpp"
            code = "static_assert(VALUE == 42); int f() {return VALUE;}\n"
            src.write_text(code)
            (base / "two.cpp").write_text("int f(); int main(){return f();}\n")
            (base / "options").write_text("-std=c++2a -x c++ -D VALUE=42\n")
            rsp = base / "sources.rsp"
            rsp.write_text("@options 'name one.cpp' two.cpp")
            tool("", "--driver-mode=g++", "--target=x86_64-windows-gnu", "-c", "@sources.rsp",
                 cwd=base)
            for path in (base / "name one.obj", base / "two.obj"):
                self.assertEqual(path.read_bytes()[:2], b"\x64\x86")
            tool("", "-std=c++2b", "-S", "-DVALUE=42", src.name, "two.cpp", cwd=base)
            self.assertTrue(all((base / path).stat().st_size for path in ("name one.s", "two.s")))
            tool("", "-fsyntax-only", "-DVALUE=42", src, cwd=base)
            tool("", "-fsyntax-only", "--", "two.cpp", cwd=base)
            self.assertIn("E.driver.response", tool("cl", "@sources.rsp", cwd=base, ok=False))
            for invalid in ("@sources.rsp", '"bad', "a\0b", "@missing"):
                rsp.write_text(invalid)
                self.assertIn("E.driver.response", tool("", "@sources.rsp", cwd=base, ok=False))
            rsp.write_text("-c -DVALUE=42 name\\ one.cpp")
            for path in (src.name, "./sources.rsp"):
                self.assertIn("E.driver.output", tool("", "@sources.rsp", "-o", path,
                                                       cwd=base, ok=False))
            self.assertEqual(src.read_text(), code)
            self.assertEqual(rsp.read_text(), "-c -DVALUE=42 name\\ one.cpp")
            (base / "sub").mkdir()
            (base / "sub" / "same.cpp").write_text("int x;\n")
            (base / "same.cpp").write_text("int y;\n")
            self.assertIn("E.driver.output",
                          tool("cl", "/c", "same.cpp", "sub/same.cpp", cwd=base, ok=False))
            self.assertFalse((base / "same.obj").exists())

    def test_response_quoting(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "source dir").mkdir()
            (root / "headers").mkdir()
            (root / "headers" / "value.hpp").write_text("constexpr int n = 42;\n")
            (root / "source dir" / "test.cpp").write_text(
                "#include <value.hpp>\nstatic_assert(n == 42);\n")
            opts = root / "args.rsp"
            (root / "nested.rsp").write_text("@args.rsp")
            opts.write_text(r"-Iheaders source\ dir/tes\t.cpp")
            tool("", "-fsyntax-only", "--rsp-quoting=posix", "@nested.rsp", cwd=root)
            self.assertIn("E.driver.response", tool("", "--rsp-quoting=bad",
                                                   "@nested.rsp", ok=False, cwd=root))
            opts.write_text('-Iheaders "source dir/test.cpp"')
            tool("", "-fsyntax-only", "--rsp-quoting=windows", "@nested.rsp", cwd=root)
            if os.name == "nt":
                (root / "other dir").mkdir()
                args = [r"-I.\headers", "-Iother dir\\", r"source dir\test.cpp"]
                opts.write_text(subprocess.list2cmdline(args))
                tool("", "-fsyntax-only", "@nested.rsp", cwd=root)
                tool("", "-fsyntax-only", "--rsp-quoting=windows", "@nested.rsp", cwd=root)
                tool("cl", "/Zs", "@args.rsp", cwd=root)

    def test_records_example(self):
        source = ROOT / "examples/records.cpp"
        expected = "1 lime\n3 apple\n3 olive\n"
        with tempfile.TemporaryDirectory() as tmp:
            program = Path(tmp) / "records"
            tool("", "-std=c++23", "-O2", source, "-o", program)
            native = subprocess.run([program], check=True, text=True, capture_output=True, timeout=15)
            self.assertEqual((native.stdout, native.stderr), (expected, ""))
        cf = tool("fe", "--target=vm", source)
        self.assertEqual(json.loads(tool("opt", "--verify", "-", input=cf)), {"valid": True})
        optimized = tool("opt", "-O2", "-", input=cf)
        result = json.loads(tool("vm", "--json", "-", input=optimized))
        self.assertEqual((result["result"], result["stdout"], result["stderr"]), (0, expected, ""))

    def test_x86_cpuid(self):
        source = """
#ifdef INTRIN_FIRST
#include <intrin.h>
#endif
#include <cpuid.h>
#include <intrin.h>
int main() {
  int basic[4], extra[4];
  __cpuid(basic, 0);
  __cpuidex(extra, 0, 0);
  unsigned a, b, c, d, vendor;
  if (!__get_cpuid(0, &a, &b, &c, &d) || a != __get_cpuid_max(0, &vendor) ||
      b != vendor || a != unsigned(basic[0]) || b != unsigned(basic[1]) ||
      c != unsigned(extra[2]) || d != unsigned(extra[3]))
    return 1;
  unsigned limit = a;
  unsigned raw[4] = {};
  int n = 0;
  __cpuid(0, raw[n++], raw[1], raw[2], raw[3]);
  if (n != 1 || a != raw[0] || b != raw[1] || c != raw[2] || d != raw[3])
    return 2;
  if (limit >= 7) {
    __cpuidex(extra, 7, 1);
    if (!__get_cpuid_count(7, 1, &a, &b, &c, &d) || a != unsigned(extra[0]) ||
        b != unsigned(extra[1]) || c != unsigned(extra[2]) || d != unsigned(extra[3]))
      return 3;
  }
  a = 3; b = 4; c = 5; d = 6;
  if (__get_cpuid_count(0x3fffffffu, 1, &a, &b, &c, &d) ||
      a != 3 || b != 4 || c != 5 || d != 6)
    return 4;
  __cpuid_count(0x80000000u, 0, a, b, c, d);
  return a == __get_cpuid_max(0x80000000u, nullptr) ? 42 : 5;
}
"""
        raw = "void read(int *p, int n) { __builtin_cfcpp_x86_cpuid(p, n, 0); }"
        x64 = "--target=x86_64-windows-msvc"
        module = json.loads(tool("fe", x64, "-", input=raw))
        op = next(i for f in module["functions"] for i in f["code"] if i["op"] == "x86_cpuid")
        self.assertEqual(len(op["args"]), 3)
        for bad in (dict(imm=1), dict(args=op["args"][::-1]), dict(extra=1)):
            original = op.copy()
            op.update(bad)
            error = tool("opt", "--verify", "-", input=json.dumps(module), ok=False)
            self.assertIn("invalid x86-64 CPUID", error)
            op.clear()
            op.update(original)
        module["target"] = "vm"
        error = tool("opt", "--verify", "-", input=json.dumps(module), ok=False)
        self.assertIn("invalid x86-64 CPUID", error)
        for buf in ("const int *", "char *", "double *"):
            tool("", x64, "-fsyntax-only", "-", input=raw.replace("int *", buf), ok=False)
        bad = "constexpr int f(){int a[4]={};__builtin_cfcpp_x86_cpuid(a,0,0);return a[0];}"
        tool("", x64, "-fsyntax-only", "-", input=bad + "static_assert(f()>=0);", ok=False)

        host = json.loads(tool("", "--version", "--json"))["host"]
        hosts = ("x86_64-windows-gnu", "x86_64-windows-msvc") if host in (
            "x86_64-windows-gnu", "x86_64-windows-msvc") else (host,)
        with tempfile.TemporaryDirectory() as folder:
            for target in tool("", "--list-targets").splitlines():
                with self.subTest(target=target):
                    flag = "--target=" + target
                    if not target.startswith("x86_64-"):
                        err = tool("", flag, "--json", "-fsyntax-only", "-", input=raw, ok=False)
                        self.assertEqual(json.loads(err)["code"], "E.builtin.cpuid")
                        continue
                    if target not in hosts:
                        tool("", flag, "-O2", "-c", "-", "-o", Path(folder) / (target + ".o"),
                             input=source)
                        continue
                    for level, flags in (("-O0", ()), ("-O2", ("-DINTRIN_FIRST",))):
                        exe = Path(folder) / (target + level + (".exe" if os.name == "nt" else ""))
                        tool("", flag, level, *flags, "-", "-o", exe, input=source)
                        p = subprocess.run([exe], capture_output=True, timeout=TOOL_TIMEOUT)
                        self.assertEqual(p.returncode, 42, p.stderr)

    def test_x86_timestamp(self):
        source = r"""
#include <intrin.h>
using U = unsigned long long;
static_assert(__has_builtin(__builtin_ia32_rdtsc));
static_assert(__has_builtin(__builtin_ia32_rdtscp));
static_assert(__has_builtin(__builtin_readcyclecounter));
template<class T> U read_counter(T *low, T *high) {
  __asm__ volatile("lfence\n\t" "rdtsc; lfence" : "=d"(*high), "=a"(*low) :: "memory");
  return (U(*high) << 32) | *low;
}
int main() {
  unsigned lo = 0, hi = 0;
  U wide[3] = {~0ull, ~0ull, ~0ull};
  if (!read_counter(&lo, &hi) || !read_counter(wide, wide + 1) ||
      wide[0] >> 32 || wide[1] >> 32)
    return 1;
  int i = 0, j = 1;
  asm __volatile__("rdtsc" : "=a"(wide[i++]), "=d"(wide[j++]));
  if (i != 1 || j != 2 || wide[0] >> 32 || wide[1] >> 32)
    return 2;
  __asm("nop; pause; sfence; mfence");
  asm volatile("" ::: "memory");
  if (!__rdtsc() || !__builtin_readcyclecounter())
    return 3;
  int features[4];
  __cpuid(features, int(0x80000000u));
  if (unsigned(features[0]) >= 0x80000001u) {
    __cpuid(features, int(0x80000001u));
    if (features[3] & (1 << 27)) {
      volatile U aux = ~0ull;
      asm volatile("rdtscp" : "=c"(aux), "=d"(hi), "=a"(lo) : : "cc");
      unsigned words[3] = {7, 0, 51};
      if ((aux >> 32) || !(lo || hi) || !__rdtscp(words + 1) ||
          words[0] != 7 || words[2] != 51)
        return 4;
    }
  }
  return 42;
}
"""
        flag = "--target=x86_64-windows-msvc"
        raw = ('void stamp(unsigned *aux){ __builtin_ia32_rdtsc(); '
               '__builtin_ia32_rdtscp(aux); asm volatile("lfence"); }')
        ir = tool("fe", flag, "-", input=raw)
        module = json.loads(tool("opt", "-O2", "-", input=ir))
        code = [op for f in module["functions"] for op in f["code"]
                if op["op"].startswith("x86_")]
        self.assertEqual([i["op"] for i in code], ["x86_timestamp", "x86_timestamp", "x86_hint"])
        self.assertEqual([len(i.get("args", [])) for i in code], [0, 1, 0])
        for index, bad in ((0, {"imm": 1}), (1, {"extra": 1}),
                           (2, {"imm": -1}), (2, {"imm": 999})):
            op = code[index]
            original = op.copy()
            op.update(bad)
            message = tool("opt", "--verify", "-", input=json.dumps(module), ok=False)
            self.assertIn("invalid x86-64", message)
            op.clear()
            op.update(original)
        for args, error in (
            ('"unknown"', "instruction"),
            ('"rdtsc" : "=a"(lo)', "output"),
            ('"rdtsc" : "=a"(lo), "=d"(1)', "output"),
            ('"rdtsc" : "=a"(lo), "=d"(fixed)', "output"),
            ('"rdtsc" : "=a"(lo), "=d"(tiny)', "output"),
            ('"rdtsc" : "=a"(lo), "=a"(hi)', "constraint"),
            ('"rdtscp" : "=a"(lo), "=d"(hi)', "output"),
            ('"rdtsc" : "=r"(lo), "=d"(hi)', "constraint"),
            ('"pause" :: "r"(lo)', "constraint"),
            ('"pause" ::: "rax"', "clobber"),
        ):
            text = 'void f(){int lo,hi; const int fixed=0; char tiny; asm(' + args + ');}'
            result = tool("", flag, "-fsyntax-only", "-", input=text, ok=False)
            self.assertIn("E.asm." + error, result)
        tool("", flag, "-fsyntax-only", "-", ok=False,
             input="static_assert(__builtin_ia32_rdtsc() != 0);")
        tool("", flag, "-fsyntax-only", "-", ok=False, input=raw.replace("unsigned", "const int"))
        host = json.loads(tool("", "--version", "--json"))["host"]
        hosts = ("x86_64-windows-gnu", "x86_64-windows-msvc") if host in (
            "x86_64-windows-gnu", "x86_64-windows-msvc") else (host,)
        with tempfile.TemporaryDirectory() as folder:
            for target in tool("", "--list-targets").splitlines():
                flag = "--target=" + target
                if not target.startswith("x86_64-"):
                    tool("", flag, "-fsyntax-only", "-",
                         input="static_assert(!__has_builtin(__builtin_readcyclecounter));")
                    self.assertIn("E.builtin.timestamp", tool("", flag, "-fsyntax-only",
                                                              "-", input=raw, ok=False))
                    self.assertIn("E.asm.target", tool("", flag, "-fsyntax-only", "-",
                                                       input='void f(){asm("rdtsc");}', ok=False))
                elif target in hosts:
                    for opt in ("-O0", "-O2"):
                        exe = Path(folder) / (target + opt + (".exe" if os.name == "nt" else ""))
                        tool("", flag, opt, "-", "-o", exe, input=source)
                        result = subprocess.run([exe], capture_output=True, timeout=TOOL_TIMEOUT)
                        self.assertEqual(result.returncode, 42, result.stderr)
                else:
                    tool("", flag, "-O2", "-c", "-", "-o", Path(folder) / (target + ".o"),
                         input=source)

    def test_format_attribute(self):
        declarations = """
__attribute__((format(printf, 1, 2))) int f(const char *, ...);
int f(const char *, ...) { return 42; }
void log(int, char *, ...) __attribute__((__format__(__scanf__, 2, 3)));
[[gnu::format(gnu_printf, 1, 0)]] void with_list(const char *, void *);
struct X {
  __attribute__((format(printf, 2, 3))) void report(const char *, ...) const;
  static void s(const char *, ...);
};
__attribute__((format(printf, 1, 2))) void X::s(const char *, ...) {}
[[using gnu: format(strftime, 1, 0)]] void date(const char *);
int main() { return f("%d", 42); }
"""
        result = tool("", "--target=vm", "--run", "--json", "-", input=declarations)
        self.assertEqual(json.loads(result)["result"], 42)
        target = "--target=x86_64-windows-gnu"
        for name in ("__MINGW_PRINTF_FORMAT", "__MINGW_SCANF_FORMAT"):
            text = "void f(const char *, ...) __attribute__((format(" + name + ", 1, 2)));"
            tool("", target, "-fsyntax-only", "-", input=text)
        for arguments, decl in (
                ("printf, 0, 2", "void f(const char *, ...);"),
                ("printf, 2, 3", "void f(const char *, ...);"),
                ("printf, 1, 2", "void f(int *, ...);"),
                ("printf, 1, 2", "void f(const char *);"),
                ("printf, 1, 2", "void f(const char *, int, ...);"),
                ("printf, 1, 0", "int n;"),
                ("strftime, 1, 2", "void f(const char *, ...);"),
                ("unknown, 1, 2", "void f(const char *, ...);")):
            text = f"__attribute__((format({arguments}))) {decl}"
            self.assertIn("E.attribute.format", tool("", "-fsyntax-only", "-", input=text, ok=False))
        for text in ("void f(char *, ...) __attribute__((format(printf, 1)));",
                     "void f(char *) __attribute__((format(printf, 1, 0), unknown));"):
            tool("", "-fsyntax-only", "-", input=text, ok=False)

    def test_ms_atomic_declarations(self):
        source = """
extern "C" long _InterlockedExchangeAdd(volatile long *, long);
extern "C" short _InterlockedCompareExchange16(volatile short *, short, short);
extern "C" int __iso_volatile_load32(const volatile int *);
extern "C" void __iso_volatile_store32(volatile int *, int);
extern "C" void _ReadWriteBarrier();
long test(volatile long *n, volatile short *s, volatile int *p) {
  __iso_volatile_store32(p, __iso_volatile_load32(p));
  _ReadWriteBarrier();
  _InterlockedCompareExchange16(s, 3, 0);
  return _InterlockedExchangeAdd(n, 1);
}
"""
        wrong = """
extern "C" long _InterlockedExchangeAdd(volatile int *, long);
long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *) { return 42; }
extern "C" int __iso_volatile_load32(const int *);
extern "C" void __iso_volatile_store32(volatile int *, unsigned);
long test(volatile long *n, int *p) {
  __iso_volatile_store32(p, __iso_volatile_load32(p));
  return _InterlockedExchangeAdd(p, 3) + _InterlockedIncrement(n) + _InterlockedDecrement(n);
}
"""
        def operations(source, *extra):
            raw = tool("fe", "--target=x86_64-windows-msvc", *extra, "-", input=source)
            ir = json.loads(tool("opt", "-O2", "-", input=raw))
            return [op["op"] for fn in ir["functions"] for op in fn["code"]
                    if op["op"].startswith("atomic_") or op["op"] == "x86_hint"
                    or op.get("volatile")]

        self.assertEqual(operations(source), [])
        self.assertEqual(operations(wrong, "-fms-extensions"), [])
        self.assertEqual(operations(source, "-fms-extensions"),
                         ["load", "store", "x86_hint", "atomic_compare",
                          "atomic_load", "atomic_compare"])

    def test_windows_fastfail(self):
        declarations = 'extern "C" void __fastfail(unsigned);'
        invoke = 'extern "C" void stop(unsigned n) { __fastfail(n); }'
        source = "#include <intrin.h>\n" + invoke
        for suffix in ("gnu", "msvc"):
            flag = "--target=x86_64-windows-" + suffix
            raw = tool("fe", flag, "-fms-extensions", "-", input=source)
            module = json.loads(tool("opt", "-O2", "-", input=raw))
            code = next(f["code"] for f in module["functions"] if f["name"] == "stop")
            trap = next(op for op in code if op["op"] == "trap")
            self.assertEqual(len(trap["args"]), 1)
            trap["args"] *= 2
            self.assertIn("invalid trap", tool("opt", "--verify", "-",
                                              input=json.dumps(module), ok=False))
            with tempfile.TemporaryDirectory() as tmp:
                for level in ("-O0", "-O2"):
                    obj = Path(tmp) / "stop.obj"
                    tool("", flag, "-fms-extensions", level, "-c", "-", "-o", obj, input=source)
                    data = obj.read_bytes()
                    self.assertIn(b"\xcd\x29", data)
                    self.assertNotIn(b"__fastfail\0", data)
            for decl, extra in ((declarations, ()),
                                ('extern "C" void __fastfail(int);', ("-fms-extensions",)),
                                ('extern "C" void __fastfail(unsigned) {}', ("-fms-extensions",))):
                ir = json.loads(tool("fe", flag, *extra, "-", input=decl + invoke))
                body = next(f["code"] for f in ir["functions"] if f["name"] == "stop")
                self.assertFalse(any(op["op"] == "trap" and op.get("args") for op in body))

    def test_windows_vector_declarations(self):
        vector = """
union __declspec(intrin_type) __declspec(align(16)) __m128i { int words[4]; };
extern "C" int _mm_movemask_epi8(__m128i);
extern "C" int mask(__m128i v) { return _mm_movemask_epi8(v); }
"""
        scan = """
extern "C" unsigned char _BitScanForward(unsigned long*, unsigned long);
extern "C" unsigned char scan(unsigned long *p, unsigned long m) {
    return _BitScanForward(p, m);
}
"""
        for abi in ("gnu", "msvc"):
            def ops(source, fn, *opts):
                module = json.loads(tool("fe", "--target=x86_64-windows-" + abi,
                                         *opts, "-", input=source))
                body = next(f["code"] for f in module["functions"] if f["name"] == fn)
                return [op["op"] for op in body]

            ms = "-fms-extensions"
            self.assertIn("ctz", ops(scan, "scan", ms))
            self.assertIn("call", ops(scan, "scan"))
            self.assertIn("call", ops(scan.replace("unsigned long);", "unsigned int);"),
                                      "scan", ms))
            self.assertNotIn("call", ops(vector, "mask", ms))
            for source in (vector.replace("__declspec(intrin_type)", ""),
                           vector.replace("words[4]", "words[8]"),
                           vector.replace("__m128i);", "__m128i) { return 42; }")):
                self.assertIn("call", ops(source, "mask", ms))

    def test_ms_intrinsic_declarations(self):
        flag = "--target=x86_64-windows-msvc"
        declarations = """
extern "C" void __cpuid(int*, int);
extern "C" void __cpuidex(int*, int, int);
extern "C" unsigned long long __rdtsc();
extern "C" unsigned long long __rdtscp(unsigned*);
int read(unsigned *aux, int *words) {
  ::__cpuid(words, 0);
  ::__cpuidex(words, 1, 0);
  return ::__rdtsc() != ::__rdtscp(aux);
}
"""
        ordinary = """
extern "C" unsigned long long __rdtsc() { return 42; }
extern "C" void __cpuid(unsigned*, long);
void __cpuidex(int*, int, int);
int f(unsigned *p, int *q) { __cpuid(p, 1); __cpuidex(q, 0, 1); return __rdtsc(); }
"""

        def instructions(text, *opts):
            module = json.loads(tool("fe", flag, *opts, "-", input=text))
            return [op["op"] for f in module["functions"] for op in f["code"]
                    if op["op"].startswith("x86_")]

        self.assertEqual(instructions(declarations), [])
        self.assertEqual(instructions(ordinary, "-fms-extensions"), [])
        self.assertEqual(instructions(declarations, "-fms-extensions"),
                         ["x86_cpuid", "x86_cpuid", "x86_timestamp", "x86_timestamp"])

    def test_algorithm_prefix_iterators(self):
        source = ROOT / "tests/programs/algorithm-prefix-iterators.cpp"
        for year in (20, 23, 26):
            for opt in ("-O0", "-O2"):
                report = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}",
                              opt, source)
                self.assertEqual(json.loads(report)["result"], 42)

    def test_incomplete_member_cleanup(self):
        source = ROOT / "tests/programs/incomplete-member-cleanup.cpp"
        for year in (20, 23, 26):
            for opt in ("-O0", "-O2"):
                report = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}",
                              opt, source)
                self.assertEqual(json.loads(report)["result"], 42)

    def test_bit_builtins(self):
        source = ROOT / "tests/programs/bit-builtins.cpp"
        for year in (20, 23, 26):
            for opt in ("-O0", "-O2"):
                report = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}",
                              opt, source)
                self.assertEqual(json.loads(report)["result"], 42)
        for expression in ("__builtin_ffs()", "__builtin_popcount(1, 2)",
                           "__builtin_clz((int*)0)", "__builtin_parity(S{})"):
            text = f"struct S{{}}; auto v = {expression};"
            tool("", "-fsyntax-only", "-", input=text, ok=False)
        for name in ("__builtin_clz", "__builtin_ctzl", "__builtin_clzll"):
            for text in (f"constexpr auto n = {name}(0);",
                         f"constexpr int f(int x) {{ return {name}(x); }} static_assert(f(0));"):
                error = tool("", "-fsyntax-only", "-", input=text, ok=False)
                self.assertIn("E.constexpr", error)
            text = f"int main() {{ volatile unsigned x = 0; return {name}(x); }}"
            for opt in ("-O0", "-O2"):
                error = tool("", "--target=vm", "--run", opt, "-", input=text, ok=False)
                self.assertIn("E.vm.ub.bit-count", error)

    def test_floating_builtins(self):
        source = r"""
#if !__has_builtin(__builtin_nan) || !__has_builtin(__builtin_nansf) || !__has_builtin(__builtin_huge_vall)
#error missing floating point constant
#endif
static_assert(__is_same(decltype(__builtin_nanf("")), float));
static_assert(__is_same(decltype(__builtin_nan("")), double));
static_assert(__is_same(decltype(__builtin_nanl("")), long double));
static_assert(__is_same(decltype(__builtin_nansl("")), long double));
using U = unsigned long long;
static_assert(__builtin_bit_cast(unsigned, __builtin_inff()) == 0x7f800000u);
static_assert(__builtin_inf() == __builtin_huge_val());
static_assert(__builtin_infl() == __builtin_huge_vall());
static_assert(__builtin_huge_valf() == __builtin_inff());
static_assert(__builtin_bit_cast(unsigned, __builtin_nanf("0")) == 0x7fc00000u);
static_assert(__builtin_bit_cast(unsigned, __builtin_nansf("1")) == 0x7f800001u);
static_assert(__builtin_bit_cast(U, __builtin_nan("05" "2")) == 0x7ff800000000002aULL);
static_assert(__builtin_bit_cast(U, __builtin_nans("42")) == 0x7ff000000000002aULL);
#if __SIZEOF_LONG_DOUBLE__ == 8
static_assert(__builtin_bit_cast(U, __builtin_nanl("0X2A")) == 0x7ff800000000002aULL);
static_assert(__builtin_bit_cast(U, __builtin_nansl("")) == 0x7ff4000000000000ULL);
#endif
static_assert(__builtin_nanl("42") != __builtin_nanl("42"));
static_assert(__builtin_bit_cast(U, __builtin_nan("18446744073709551615")) ==
              0x7fffffffffffffffULL);
float signal_value() { return __builtin_nansf("0x400001"); }
int main() {
  auto d = __builtin_nans("");
  auto zero = __builtin_nansf("0");
  return __builtin_bit_cast(unsigned, signal_value()) == 0x7f800001 &&
                 __builtin_bit_cast(unsigned, zero) == 0x7fa00000 &&
                 __builtin_bit_cast(U, d) == 0x7ff4000000000000ULL
             ? 42
             : 1;
}
"""
        for abi in ("gnu", "msvc"):
            tool("", "--target=x86_64-windows-" + abi, "-fsyntax-only", "-", input=source)
        for year in (20, 23, 26):
            for opt in ("-O0", "-O2"):
                result = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}",
                              opt, "-", input=source)
                self.assertEqual(json.loads(result)["result"], 42)
        for payload in ('1', 's', 'L"0"', 'u8"0"', '"0"_x', '"0x"', '"09"', '"-1"',
                        '"18446744073709551616"'):
            text = f'const char *s = ""; auto v = __builtin_nan({payload});'
            self.assertIn("E.builtin.nan", tool("", "-fsyntax-only", "-", input=text, ok=False))
        for expr in ("__builtin_inf(1)", "__builtin_nansf()", '__builtin_nanl("", 1)'):
            tool("", "-fsyntax-only", "-", input=f"auto v = {expr};", ok=False)

    def test_string_builtins(self):
        source = ROOT / "tests/programs/string-builtins.cpp"
        for year in (20, 23, 26):
            for opt in ("-O0", "-O2"):
                report = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}",
                              opt, source)
                self.assertEqual(json.loads(report)["result"], 42)
        for expr in ('__builtin_strlen(L"x")', '__builtin_strcmp("a", 7)',
                     '__builtin_wmemchr(L"a", 0)', '__builtin_strlen("a", 2)',
                     '__builtin_memcmp("a", "b", "1")'):
            tool("", "-fsyntax-only", "-", input=f"auto v = {expr};", ok=False)
        for expr in ('__builtin_strlen(a)', '__builtin_strncmp(a, "abc", 3)',
                     '__builtin_memchr(a, 0, 3)', '__builtin_memcmp(a, "abc", 3)',
                     '__builtin_strlen(non_const)'):
            text = ("constexpr char a[] = {'a','b'}; char non_const[] = \"a\";"
                    f"constexpr auto v = {expr};")
            self.assertIn("E.constexpr", tool("", "-fsyntax-only", "-", input=text, ok=False))

    def test_ms_lambda_specifiers(self):
        for spec in ("() static", "static", "constexpr", "static constexpr noexcept"):
            source = "int main() { return [] " + spec + " { return 42; }(); }"
            for abi in ("gnu", "msvc"):
                opts = ["--target=x86_64-windows-" + abi, "-std=c++20", "-fsyntax-only", "-"]
                self.assertIn("E.version", tool("", *opts, input=source, ok=False))
                tool("", "-fms-extensions", *opts, input=source)
            tool("", "-std=c++23", "-fsyntax-only", "-", input=source)
        for spec in ("static static", "mutable mutable", "constexpr consteval",
                     "consteval consteval", "static mutable"):
            source = "int main() { return []() " + spec + " { return 42; }(); }"
            for mode in ("-std=c++20", "-std=c++23", "-std=c++26"):
                error = tool("", "--target=x86_64-windows-msvc", mode, "-fms-extensions",
                             "-fsyntax-only", "-", input=source, ok=False)
                self.assertIn("E.lambda.", error)

    def test_windows_novtable(self):
        source = """
struct Interface {
  int value;
  Interface() : value(4) {}
  virtual int read() const = 0;
  virtual ~Interface() { value = 0; }
};
struct Derived : Interface {
  int read() const override { return value * 10 + 2; }
};
int get(Interface &x) { return x.read(); }
int main() { Derived d; return get(d); }
"""
        named = source.replace("struct Interface", "struct __declspec(novtable) Interface")
        flag = "--target=x86_64-windows-msvc"

        def references(text):
            ir = json.loads(tool("fe", flag, "-", input=text))
            return [op.get("symbol", "") for f in ir["functions"] for op in f["code"]
                    if op["op"] == "addr" and ".vtable." in op.get("symbol", "")]

        ordinary = references(source)
        suppressed = references(named)
        interface = ".vtable." + b"Interface".hex() + "."
        derived = ".vtable." + b"Derived".hex() + "."
        self.assertTrue(any(interface in name for name in ordinary))
        self.assertFalse(any(interface in name for name in suppressed))
        self.assertTrue(any(derived in name for name in suppressed))
        for invalid in ("union __declspec(novtable) U { int i; };",
                        "__declspec(novtable) int n;", "__declspec(novtable) void fn();"):
            self.assertIn("E.windows.declspec", tool("", flag, "-fsyntax-only", "-",
                                                      input=invalid, ok=False))

        # Import an interface without its source or a token replay fallback.
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root / "Service.cppm"
            path.write_text("export module Service;\nexport " + named.split("struct Derived")[0])
            tool("", flag, "--precompile", "--module-semantic-only", path.name,
                 "-o", "Service.cfmi", cwd=root)
            path.unlink()
            body = "import Service;\nstruct Derived" + named.split("struct Derived")[1]
            tool("", flag, "--module-path=.", "-fsyntax-only", "-", input=body, cwd=root)
            self.assertIn('"novtable"', (root / "Service.cfmi").read_text())

    def test_ms_integer_suffixes(self):
        source = ROOT / "tests/abi/msvc_literal_width.cpp"
        for abi in ("gnu", "msvc"):
            flag = "--target=x86_64-windows-" + abi
            for edition in (20, 23, 26):
                tool("", flag, "-fms-extensions", f"-std=c++{edition}", "-fsyntax-only", source)
            for suffix in ("i8", "ui16", "I32", "UI64"):
                tool("", flag, "-fsyntax-only", "-", input=f"auto n=4{suffix};", ok=False)
            for token in ("1i128", "1i8u", "1ui32L", "1.5i64", "18446744073709551616ui64"):
                tool("", flag, "-fms-extensions", "-fsyntax-only", "-",
                     input=f"auto n={token};", ok=False)
            tool("", flag, "-fsyntax-only", "-", input="#if 3i64\n#endif\n", ok=False)
        tool("cl", "/Zs", "/std:c++20", source)

    def test_literal_type_intrinsic(self):
        source = r"""
#if !__has_builtin(__is_literal_type)
#error Missing literal-type query
#endif
struct X { int n; ~X() {} };
struct B { int a; constexpr ~B() {} };
struct Good : B { mutable int n; };
struct Bad : X { int value; };
struct Ref { X &ref; };
struct Self { Self *p; };
struct Mixed { int n; volatile int v; };
struct HasCtor { HasCtor(int); constexpr HasCtor() {} };
struct NoCtor { NoCtor(int); };
struct Private { private: int n = 1; };
struct Template { template<class T> constexpr Template(T) {} };
union Union { volatile int i; B b; };
union NoVariant { volatile int i; volatile long x; };
struct VBase {};
struct Derived : virtual VBase {};
struct Wrapper { Derived d[2]; };
static_assert(__is_literal_type(Derived) == (__cplusplus >= 202603L));
static_assert(__is_literal_type(Wrapper) == (__cplusplus >= 202603L));
static_assert(__is_literal_type(void));
static_assert(__is_literal_type(volatile int[3]));
static_assert(__is_literal_type(X&&) && __is_literal_type(X*));
static_assert(!__is_literal_type(X[]) && !__is_literal_type(X));
static_assert(!__is_literal_type(int()));
static_assert(__is_literal_type(Ref) && __is_literal_type(Self));
static_assert(__is_literal_type(B) && __is_literal_type(Good));
static_assert(!__is_literal_type(Bad) && !__is_literal_type(Mixed));
static_assert(__is_literal_type(Private) && __is_literal_type(Template));
static_assert(__is_literal_type(HasCtor) && !__is_literal_type(NoCtor));
static_assert(__is_literal_type(Union) && !__is_literal_type(NoVariant));
static_assert(__is_literal_type(decltype([n=7]{return n;})));
template<class T> concept Lit = __is_literal_type(T);
static_assert(Lit<Good> && !Lit<Bad>);
int main() { return 42; }
"""
        for year in (20, 23, 26):
            report = tool("", "--run", "--json", "--target=vm", f"-std=c++{year}", "-",
                          input=source)
            self.assertEqual(json.loads(report)["result"], 42)
        for operand in ("X", "X[]", "X[3]", "int, int"):
            tool("", "-fsyntax-only", "-", ok=False,
                 input=f"struct X; bool b = __is_literal_type({operand});")

    def test_type_intrinsics(self):
        names = """
is_integral is_floating_point is_enum is_scoped_enum is_union is_class is_arithmetic
is_fundamental is_scalar is_compound is_signed is_unsigned is_trivial
is_trivially_copyable has_unique_object_representations is_destructible
is_nothrow_destructible is_trivially_destructible is_polymorphic is_abstract is_final
has_virtual_destructor is_standard_layout is_empty is_aggregate is_void is_nullptr
is_array is_bounded_array is_unbounded_array is_pointer is_reference is_lvalue_reference
is_rvalue_reference is_member_pointer is_member_function_pointer
is_member_object_pointer is_const is_volatile is_function is_object is_pod is_same
is_same_as is_base_of is_layout_compatible is_pointer_interconvertible_base_of
is_convertible is_convertible_to is_nothrow_convertible
reference_constructs_from_temporary reference_converts_from_temporary is_assignable
is_trivially_assignable is_nothrow_assignable is_constructible
is_trivially_constructible is_nothrow_constructible underlying_type make_signed
make_unsigned add_pointer add_lvalue_reference add_rvalue_reference decay remove_const
remove_volatile remove_cv remove_cvref remove_pointer remove_reference_t remove_extent
remove_all_extents remove_reference builtin_is_implicit_lifetime
""".split()
        probes = "".join(f"static_assert(__has_builtin(__{name}));\n" for name in names)
        source = probes + """
static_assert(!__has_builtin(__is_constructible_extra));
static_assert(!__has_builtin(__remove_extent_extra));
struct A { int n; };
struct Incomplete;
template<class T> struct Deferred { using X = typename T::missing; };
enum class Enum : unsigned short {};
static_assert(__is_same(__underlying_type(Enum), unsigned short));
static_assert(__is_same_as(A, A) && !__is_same(const A, A));
static_assert(__is_scoped_enum(Enum) && !__is_member_pointer(int *));
static_assert(__is_member_object_pointer(int A::*) && __is_member_function_pointer(int(A::*)() const));
static_assert(__is_function(int() const) && !__is_object(int()) && __is_object(Incomplete));
static_assert(__is_const(const int[2]) && !__is_volatile(volatile int *));
static_assert(__is_pointer(A*) && __is_nullptr(decltype(nullptr)));
static_assert(__is_reference(int&&) && __is_rvalue_reference(int&&) && __is_lvalue_reference(int&));
static_assert(__is_void(const void) && __is_bounded_array(A[2]) && __is_unbounded_array(A[]));
static_assert(__is_class(Deferred<int>) && __is_same(Deferred<int>, Deferred<int>));
static_assert(__is_base_of(Incomplete, Incomplete) && !__is_constructible(Incomplete[]));
static_assert(__is_same(__remove_cvref(const int &), int));
static_assert(__is_same(__remove_cv(const volatile int[]), int[]));
static_assert(__is_same(__remove_const(const volatile int), volatile int));
static_assert(__is_same(__remove_volatile(const volatile int), const int));
static_assert(__is_same(__remove_reference_t(int&&), __remove_reference(int&)));
static_assert(__is_same(__remove_pointer(int *const), int));
static_assert(__is_same(__remove_extent(const int[][2]), const int[2]));
static_assert(__is_same(__remove_all_extents(const int[][2]), const int));
static_assert(__is_same(__add_pointer(int&), int*));
static_assert(__is_same(__add_lvalue_reference(int&&), int&));
static_assert(__is_same(__add_lvalue_reference(const void), const void));
static_assert(__is_same(__add_rvalue_reference(A&), A&));
static_assert(__is_same(__decay(int(&)[4]), int*));
static_assert(__is_same(__decay(int(double)), int(*)(double)));
static_assert(__is_same(__make_signed(const unsigned int), const int));
static_assert(__is_same(__make_unsigned(short), unsigned short));
template<class T> using Underlying = __underlying_type(T);
template<class T> concept EnumLike = requires { typename Underlying<T>; };
static_assert(EnumLike<Enum> && !EnumLike<A>);
template<class T, class... Args>
    requires __is_constructible(T, Args...) && __is_same(T, int)
int make(Args... args) { return T(args...); }
template<class T> int make(...) { return 1; }
int main() { return make<int>(41) + make<A>(7); }
"""
        for year in ("20", "23", "26"):
            with self.subTest(year=year):
                result = tool("", "--target=vm", "-std=c++" + year, "--run", "--json", "-",
                              input=source)
                self.assertEqual(json.loads(result)["result"], 42)
        for operand in ("__is_class(int, float)", "__is_same(int)", "__is_same(int, int, int)"):
            error = tool("", "-fsyntax-only", "-", input=f"static_assert({operand});", ok=False)
            self.assertIn("E.trait", error)
        for operand in ("__is_trivially_copyable(A)", "__is_base_of(B, A)",
                        "__has_unique_object_representations(A[])"):
            source = f"struct A; struct B {{}}; bool test = {operand};"
            error = tool("", "-fsyntax-only", "-", input=source, ok=False)
            self.assertIn("E.trait.incomplete", error)
        self.assertIn("E.trait", tool("", "-fsyntax-only", "-", ok=False,
                                      input="using T = __underlying_type(int);"))

    def test_builtin_template_arguments(self):
        head = """
template<class T, T... I> struct Sequence {
  static constexpr int count = sizeof...(I);
  static constexpr T sum = (0 + ... + I);
};
"""
        source = head + """
#if !__has_builtin(__make_integer_seq) || !__has_builtin(__type_pack_element)
#error missing builtin templates
#endif
template<class T, T N> using Make = __make_integer_seq<Sequence, T, N>;
template<class T, T... I> using Shift = Sequence<T, (I + 1)...>;
template<int I, class... T> using Pick = __type_pack_element<I, T...>;
template<int N> concept Valid = requires { typename Make<int, N>; };
template<int I, class... T> concept Index = requires {
  typename __type_pack_element<I, T...>;
};
template<class T> auto test(T) -> __type_pack_element<1, T>;
constexpr int test(...) { return 42; }

static_assert(Valid<0> && !Valid<-1>);
static_assert(Index<1, int, int> && !Index<1, int>);
static_assert(__is_same(Make<long, 0>, Sequence<long>));
static_assert(__is_same(Make<short, 3>, Sequence<short, 0, 1, 2>));
using Entry = ::__make_integer_seq<Shift, int, 6>;
static_assert(Entry::sum == 21);
static_assert(__is_same(Pick<1, void, const int &>, const int &));
static_assert(__is_same(Pick<0, int[4], char>, int[4]));
static_assert(__is_same(Pick<1, char, int(int)>, int(int)));
static_assert(test(1) == 42);
int main() { return Make<unsigned, 42>::count; }
"""
        for year in ("20", "23", "26"):
            with self.subTest(year=year):
                output = tool("", "--target=vm", "-std=c++" + year, "--run", "--json", "-",
                              input=source)
                self.assertEqual(json.loads(output)["result"], 42)
        for operand, code in (
                ("__make_integer_seq<Sequence, int, -1>", "E.template.pack"),
                ("__make_integer_seq<Sequence, int, 65537>", "E.template.limit"),
                ("__make_integer_seq<Sequence, unsigned char, 256>", "E.init.narrowing"),
                ("__make_integer_seq<int, int, 2>", "E.template"),
                ("__make_integer_seq<Sequence, int>", "E.template"),
                ("__type_pack_element<2, int, int>", "E.template.pack.index"),
                ("__type_pack_element<0>", "E.template.pack.index")):
            err = tool("", "-fsyntax-only", "-", input=head + f"using X = {operand};", ok=False)
            self.assertIn(code, err)

    def test_current_frame_address(self):
        source = """
#if !__has_builtin(__builtin_frame_address)
#error missing probe
#endif
int inspect(void *parent, int depth) {
    void *p = __builtin_frame_address(1 - 1);
    if (!p || p == parent || p != __builtin_frame_address(0)) return 1;
    if (depth && inspect(p, depth - 1) != 42) return 2;
    return p == __builtin_frame_address(0) ? 42 : 3;
}
int main() { return inspect(__builtin_frame_address(0), 4); }
"""
        source_ir = tool("fe", "--target=vm", "-", input=source)
        module = json.loads(source_ir)
        instruction = next(i for f in module["functions"] for i in f["code"]
                           if i["op"] == "frame_address")
        self.assertEqual(instruction["type"], "ptr")
        for level in ("-O0", "-O2"):
            optimized = tool("opt", level, "-", input=source_ir)
            result = json.loads(tool("vm", "--json", "-", input=optimized))
            self.assertEqual(result["result"], 42)
        instruction["type"] = "i32"
        error = tool("opt", "--verify", "-", input=json.dumps(module), ok=False)
        self.assertIn("invalid frame address", error)
        for operand in ("n", "1", "-1", "0.0"):
            bad = "void *bad(int n) { return __builtin_frame_address(" + operand + "); }"
            err = tool("", "--json", "-fsyntax-only", "-", input=bad, ok=False)
            self.assertEqual(json.loads(err)["code"], "E.builtin.frame")
        err = tool("", "--json", "-fsyntax-only", "-", ok=False,
                   input="constexpr void *p = __builtin_frame_address(0);")
        self.assertEqual(json.loads(err)["code"], "E.constexpr")

        self.check_builtin_targets(source)

    def test_gnu_sync_builtins(self):
        source = """
#if !__has_builtin(__sync_synchronize) || !__has_builtin(__sync_val_compare_and_swap)
#error missing compare-and-swap or fence
#endif
#if !__has_builtin(__sync_bool_compare_and_swap) || !__has_builtin(__sync_lock_release)
#error missing comparison or release
#endif
#if !__has_builtin(__sync_lock_test_and_set)
#error missing exchange
#endif
template<class T> bool update(volatile T *p, T from, T to) {
    T previous = __sync_val_compare_and_swap(p, from, to);
    if (previous != from || *p != to) return false;
    if (__sync_val_compare_and_swap(p, from, from) != to || *p != to) return false;
    if (__sync_bool_compare_and_swap(p, from, from) || *p != to) return false;
    return __sync_bool_compare_and_swap(p, to, from) && *p == from;
}
int main() {
    volatile signed char a = -1;
    volatile unsigned short b = 65534;
    volatile unsigned c = 41;
    volatile long long d = -10000000000LL;
    if (!update<signed char>(&a, -1, -7) ||
        !update<unsigned short>(&b, 65534, 1) ||
        !update<unsigned>(&c, 41, 42) ||
        !update<long long>(&d, -10000000000LL, 10000000000LL)) return 1;
    int x = 1, y = 2;
    int *volatile pointer = &x;
    if (!update<int *>(&pointer, &x, &y)) return 2;
    if (__sync_lock_test_and_set(&pointer, &y) != &x || pointer != &y) return 3;
    __sync_lock_release(&pointer);
    __sync_synchronize();
    if (pointer != nullptr) return 4;
    int values[2] = {3, 4};
    int i = 0, j = 3, k = 7, unused = 0;
    if (__sync_val_compare_and_swap(values + i++, j++, k++, unused++) != 3)
        return 5;
    if (i != 1 || j != 4 || k != 8 || unused != 0 || values[0] != 7) return 6;
    return 42;
}
"""
        module = tool("fe", "--target=vm", "-", input=source)
        ops = {item["op"] for f in json.loads(module)["functions"] for item in f["code"]}
        self.assertLessEqual({"atomic_fence", "atomic_compare", "atomic_store",
                              "atomic_exchange"}, ops)
        for level in ("-O0", "-O2"):
            data = tool("opt", level, "-", input=module)
            result = json.loads(tool("vm", "--json", "-", input=data))
            self.assertEqual(result["result"], 42)
        for bad in ("const int x = 1; __sync_val_compare_and_swap(&x, 1, 2);",
                    "float x = 1; __sync_bool_compare_and_swap(&x, 1, 2);",
                    "struct S { int x; }; S s{}; __sync_lock_release(&s);",
                    "__sync_lock_test_and_set(0, 1);"):
            err = tool("", "--json", "-fsyntax-only", "-", input="void f() {" + bad + "}",
                       ok=False)
            self.assertEqual(json.loads(err)["code"], "E.atomic", bad)
        self.check_builtin_targets(source)

    def test_clear_padding(self):
        source = (ROOT / "tests/programs/clear-padding.cpp").read_text(encoding="utf-8")
        for edition in ("20", "23", "26"):
            for level in ("-O0", "-O2"):
                result = tool("", "--run", "--json", "-std=c++" + edition, level, "-",
                              input=source)
                self.assertEqual(json.loads(result)["result"], 42)
        for bad in ("int n; __builtin_clear_padding(n);",
                    "const int n = 0; __builtin_zero_non_value_bits(&n);",
                    "void *p = nullptr; __builtin_clear_padding(p);",
                    "struct Forward; Forward *p = nullptr; __builtin_zero_non_value_bits(p);",
                    "struct Owner { ~Owner() {} }; Owner o; __builtin_clear_padding(&o);",
                    "void func(); __builtin_zero_non_value_bits(&func);"):
            error = tool("", "--json", "-fsyntax-only", "-", input="void f() {" + bad + "}",
                         ok=False)
            self.assertEqual(json.loads(error)["code"], "E.builtin.padding", bad)
        for name in ("::unknown_padding", "ns::__builtin_clear_padding"):
            code = "namespace ns {} template<class T> void f(T *p) { " + name + "(p); }"
            error = tool("", "--json", "-fsyntax-only", "-", input=code, ok=False)
            self.assertEqual(json.loads(error)["code"], "E.lookup.name", name)
        self.check_builtin_targets(source)

    def test_gnu_sync_updates(self):
        source = (ROOT / "tests/programs/sync-updates.cpp").read_text(encoding="utf-8")
        for edition in ("20", "23", "26"):
            for level in ("-O0", "-O2"):
                result = tool("", "--run", "--json", "-std=c++" + edition, level, "-",
                              input=source)
                self.assertEqual(json.loads(result)["result"], 42)
        for bad in ("const int x = 1; __sync_add_and_fetch(&x, 1);",
                    "bool x = true; __sync_fetch_and_nand(&x, false);",
                    "float x = 1; __sync_fetch_and_add(&x, 1);",
                    "int *p = nullptr; __sync_fetch_and_sub(&p, 1.5);",
                    "__sync_fetch_and_or(1, 3);"):
            err = tool("", "--json", "-fsyntax-only", "-", input="void f() {" + bad + "}",
                       ok=False)
            self.assertEqual(json.loads(err)["code"], "E.atomic", bad)
        self.check_builtin_targets(source, host_options=("-DTEST_THREADS=1",))

    def check_builtin_targets(self, source, *, host_options=()):
        host = json.loads(tool("", "--version", "--json"))["host"]
        hosts = ("x86_64-windows-gnu", "x86_64-windows-msvc") if host in (
            "x86_64-windows-gnu", "x86_64-windows-msvc") else (host,)
        with tempfile.TemporaryDirectory() as tmp:
            for target in tool("", "--list-targets").splitlines():
                if target == "vm":
                    continue
                with self.subTest(target=target):
                    flag = "--target=" + target
                    if target == "wasm64":
                        path = Path(tmp) / "builtin.wasm"
                        tool("", flag, "-O2", "-", "-o", path, input=source)
                        self.assertEqual(path.read_bytes()[:4], b"\0asm")
                        continue
                    if target not in hosts:
                        tool("", flag, "-O2", "-c", "-", "-o", Path(tmp) / (target + ".o"),
                             input=source)
                        continue
                    for opt in ("-O0", "-O2"):
                        program = Path(tmp) / (target + opt + (".exe" if os.name == "nt" else ""))
                        tool("", flag, opt, *host_options, "-", "-o", program, input=source)
                        result = subprocess.run([program], capture_output=True, timeout=TOOL_TIMEOUT)
                        self.assertEqual(result.returncode, 42, result.stderr)

    def test_postfix_after_builtin(self):
        source = """struct Item { int n; };
int main() {
    Item a{10}, b{20}, c{0};
    int x = __builtin_launder(&a)->n;
    int y = __builtin_cfcpp_start_lifetime_as(&b, 1, true, false, false)[0].n;
    return x + y + __builtin_cfcpp_construct_at(&c) Item{12}->n;
}
"""
        for level in ("-O0", "-O2"):
            result = tool("", "--run", "--json", "-std=c++23", level, "-", input=source)
            self.assertEqual(json.loads(result)["result"], 42)
        tool("", "-fsyntax-only", "-", input="void f(){__builtin_cfcpp_exception(get_terminate)();}")
        bad = source.replace("__builtin_launder(&a)", "__builtin_launder(42)")
        problem = tool("", "-fsyntax-only", "--json", "-std=c++23", "-", input=bad, ok=False)
        self.assertEqual(json.loads(problem)["code"], "E.lifetime.type")

    def test_lifetime_observations(self):
        src = ROOT / "examples/range-lifetime.cpp"
        for year, draft, result in [(20, "n4861", 1), (23, "n4950", 0), (26, "n5050", 0)]:
            flags = ("--run", "--json", f"-std=c++{year}", "-O2", src)
            plain = json.loads(tool("", *flags))
            observed = json.loads(tool("", "--trace-lifetime", *flags))
            log = observed.pop("lifetime")
            self.assertEqual(plain, observed)
            self.assertEqual(plain["result"], result)
            self.assertEqual((log["format"], log["draft"], log["truncated"]),
                             ("cfcpp.lifetime/1", draft, False))
            events = log["events"]
            self.assertEqual([e["id"] for e in events], [1, 2, 3])
            decision, first, second = events
            self.assertEqual(decision["cleanup"], "full-expression" if result else "range-scope")
            self.assertEqual(decision["type"], "Guard")
            self.assertLess(int(first["step"]), int(second["step"]))
            end, read = (first, second) if result else (second, first)
            self.assertEqual((end["kind"], end["cause"]), ("lifetime.end", decision["id"]))
            self.assertEqual((read["kind"], read["decimal"]), ("return.read", str(result)))
        self.assertIn("--trace-lifetime requires", tool("", "--trace-lifetime", src, ok=False))

    def test_guest_clock_ids(self):
        source = ROOT / "tests/programs/clock_ids.cpp"
        for target in ("vm", "aarch64-darwin", "x86_64-linux"):
            with self.subTest(target=target):
                cf = tool("fe", "--target=" + target, "-std=c++26", source)
                self.assertEqual(json.loads(tool("vm", "-", input=cf))["result"], 42)

    def test_checked_function(self):
        code = 'extern "C" int twice(int x) { return 2*x; }'
        result = json.loads(tool("", "--run", "--entry=twice", "--arg=21", "--json", "-", input=code))
        self.assertEqual(result["result"], 42)

    def test_expected_errors(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            missing = root / "absent"
            source = "int main(){return 0;}"
            checks = [
                ("", ["-std=c++17", "-"], "unsupported language"),
                ("", ["--target=unknown", "-"], "unsupported target"),
                ("", ["--target"], "missing argument"),
                ("", ["-o"], "missing argument"),
                ("", ["-D"], "missing argument"),
                ("", ["--entry"], "missing argument"),
                ("", [missing], "cannot open"),
                ("opt", [missing], "cannot open"),
                ("", ["-c", "-", "-o", missing / "test.o"], "cannot write"),
                ("", ["--target=vm", "-", "-o", root], "cannot write"),
                ("", ["--ld=" + str(missing), "-", "-o", root / "test"], "cannot run"),
                ("", ["--run", "--stdin=" + str(missing), "-"], "cannot open"),
            ]
            for name, args, message in checks:
                with self.subTest(name=name, args=args):
                    err = json.loads(tool(name, "--json", *args, input=source, ok=False))
                    self.assertEqual(err["severity"], "error")
                    self.assertEqual(err["code"], "E.driver")
                    self.assertIn(message, err["message"])
            err = json.loads(tool("vm", "--json", "-", input="{", ok=False))
            self.assertEqual(err["code"], "E.input")
            self.assertIn("JSON", err["message"])

    def test_split_arguments(self):
        with tempfile.TemporaryDirectory() as work:
            root = Path(work)
            (root / "some file.h").write_text("constexpr int n=TOTAL;\n")
            output = root / "saved image.cfvm"
            source = '#include "some file.h"\nextern "C" int value(){return n;}'
            tool("", "-target", "vm", "-D", "TOTAL=42", "-I", root, "--entry", "value",
                 "-o", output, "-", input=source)
            self.assertEqual(json.loads(tool("vm", output))["result"], 42)

    def test_system_include_paths(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, value in (("user headers", 1), ("sys a", 2), ("sys b", 4),
                                ("res/c++/include", 8), ("after a", 16), ("after b", 32)):
                folder = root / name
                folder.mkdir(parents=True)
                (folder / "order.h").write_text(f"#define VALUE {value}\n")
            (root / "order.h").write_text("#define VALUE 64\n")
            (root / "after b/last.h").write_text("constexpr int last = 42;\n")
            source = "#include <order.h>\nint main(){return VALUE;}"
            (root / "main.cpp").write_text(source)
            system = ["-isystem", "sys a", "-isystemsys b"]
            after = ["-idirafter", "after a", "-idirafterafter b"]
            cases = [
                (after + system + ["-I", "user headers"], 1),
                (after + system, 2),
                (after + system[2:], 4),
                (after, 8),
                (after + ["-nostdinc"], 16),
                (after[2:] + ["-nostdinc"], 32),
                (after + system + ["-nostdinc"], 2),
            ]
            for flags, expected in cases:
                with self.subTest(flags=flags):
                    result = tool("", "--run", "--json", "--resource-dir=res", *flags,
                                  "main.cpp", cwd=root)
                    self.assertEqual(json.loads(result)["result"], expected)
            (root / "main.cpp").write_text(source.replace("<order.h>", '"order.h"'))
            result = tool("", "--run", "--json", *system, *after, "main.cpp", cwd=root)
            self.assertEqual(json.loads(result)["result"], 64)
            source = """#if !__has_include(<last.h>)
#error missing last.h
#endif
import <last.h>;
int main(){return last;}"""
            result = tool("", "--run", "--json", *after, "-nostdinc", "-", input=source, cwd=root)
            self.assertEqual(json.loads(result)["result"], 42)
            for option in ("-isystem", "-idirafter"):
                failure = tool("", "--json", "-fsyntax-only", option, ok=False)
                self.assertIn("missing argument", json.loads(failure)["message"])

    def test_system_throw_specifications(self):
        # The Windows SDK uses the pre-C++20 exception specification.
        # Translate it only after macro expansion in the system header.
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "sdk").mkdir()
            header = """#define SAFE throw()
#line 20 "user.cpp"
using Handler = int (*)() SAFE;
inline int get() SAFE {return 42;}
struct A { int read() const & throw(
) {return get();} };
template<class T> T echo(T t) SAFE {return t;}
inline int maybe(bool b) { if (b) throw 1; return get(); }
"""
            (root / "sdk/old.h").write_text(header)
            (root / "sdk/dynamic.h").write_text("int f() throw(int);")
            (root / "user.h").write_text('#line 1 "sdk/old.h"\nint f() throw();')
            check = """
int get() noexcept;
static_assert(noexcept(get()));
static_assert(noexcept(A{}.read()));
static_assert(noexcept(echo(42)));
static_assert(!noexcept(maybe(false)));
int run() { Handler h=&get; return h(); }
"""
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                for option in ("-isystem", "-idirafter"):
                    flags = ("--target=" + target, option, "sdk")
                    for year in (20, 23, 26):
                        for line in ("#include <old.h>", "import <old.h>;"):
                            with self.subTest(target=target, option=option, year=year, line=line):
                                tool("", *flags, f"-std=c++{year}", "-fsyntax-only", "-",
                                     cwd=root, input=line + "\n" + check)
                    pp = tool("", *flags, "-E", "-", cwd=root, input="#include <old.h>\n")
                    self.assertIn("throw()", "".join(pp.split()))
                    self.assertNotIn("noexcept", pp)
                    for source in ("int f() throw();", "#include <dynamic.h>",
                                   "#include <../user.h>", "#include <old.h>\nint outside() SAFE;",
                                   "#include <old.h>\nint get() noexcept(false);"):
                        tool("", *flags, "-fsyntax-only", "-", cwd=root, input=source, ok=False)
                    tool("", *flags, "-fsyntax-only", "sdk/old.h", cwd=root, ok=False)
                tool("", "--target=" + target, "-I", "sdk", "-fsyntax-only", "-",
                     cwd=root, input="#include <old.h>\n", ok=False)
            for target in ("vm", "x86_64-linux", "aarch64-darwin"):
                tool("", "--target=" + target, "-isystem", "sdk", "-fsyntax-only", "-",
                     cwd=root, input="#include <old.h>\n", ok=False)

    def test_system_header_macros(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "sdk").mkdir()
            protected = ('#pragma push_macro("constexpr")\n#undef constexpr\n'
                         '#pragma pop_macro("constexpr")\n')
            (root / "sdk/shield.h").write_text(protected + "constexpr int n=42;\n")
            (root / "sdk/plain.h").write_text("#undef constexpr\n")
            (root / "sdk/define.h").write_text('#pragma push_macro("constexpr")\n#define constexpr 1\n')
            (root / "sdk/features.h").write_text("#define __STDC_ISO_10646__ 202012L\n")
            (root / "escape.h").write_text('#line 1 "sdk/shield.h"\n' + protected)
            win = ["-fsyntax-only", "--target=x86_64-windows-msvc", "--json"]
            for option in ("-isystem", "-idirafter"):
                flags = [option, "sdk"]
                for directive in ("#include <shield.h>", "import <shield.h>;"):
                    tool("", *win, *flags, "-", cwd=root,
                         input=directive + "\nstatic_assert(n==42);")
                tool("", "--target=vm", "-fsyntax-only", *flags, "-", cwd=root,
                     input="#include <features.h>\nstatic_assert(__STDC_ISO_10646__==202012L);")
                for name in ("plain.h", "define.h", "../escape.h"):
                    msg = tool("", *win, *flags, "-", input=f"#include <{name}>\n", cwd=root, ok=False)
                    self.assertEqual(json.loads(msg)["code"], "E.cpp.macro")
                msg = tool("", *win, *flags, "sdk/shield.h", cwd=root, ok=False)
                self.assertEqual(json.loads(msg)["code"], "E.cpp.macro")
            for target, flags in (("vm", ["-isystem", "sdk"]), ("x86_64-windows-gnu", ["-I", "sdk"])):
                failure = tool("", "--target=" + target, "-fsyntax-only", "--json", *flags, "-",
                               cwd=root, input="#include <shield.h>\n", ok=False)
                self.assertEqual(json.loads(failure)["code"], "E.cpp.macro")


class IR(unittest.TestCase):
    def test_program_reachability(self):
        left = """
extern "C" {
int offset;
int tick() { return 2; }
int boot = tick();
static int local(int n) { return n + boot; }
int (*dispatch)(int) = local;
int idle;
extern int unavailable();
int never() { return unavailable(); }
int api() { return idle; }
}
"""
        right = """
extern "C" {
extern int (*dispatch)(int);
static int local(int n) { return n - 2; }
int execute() { return dispatch(local(42)); }
}
int main() { return execute(); }
"""
        def names(module):
            return {d["name"] for kind in ("data", "functions") for d in module[kind]}

        with tempfile.TemporaryDirectory() as tmp:
            for target in ("vm", "x86_64-linux", "aarch64-darwin", "x86_64-windows-gnu",
                           "x86_64-windows-msvc"):
                flags = ("--target=" + target, "--emit-ir")
                files = [Path(tmp) / name for name in ("left.cfir", "right.cfir")]
                for text, path in zip((left, right), files):
                    tool("", *flags, "-", "-o", path, input=text)
                with self.subTest(target=target):
                    normal = json.loads(tool("", *flags, *files))
                    self.assertLessEqual({"idle", "api", "never", "offset"}, names(normal))
                    for level in ("-O0", "-O2"):
                        data = tool("", *flags, level, "--gc-ir", *files)
                        pruned = json.loads(data)
                        self.assertTrue({"never", "idle", "api", "offset"}.isdisjoint(names(pruned)))
                        self.assertLessEqual({"main", "dispatch", "boot", "tick", "execute"},
                                             names(pruned))
                        self.assertNotIn("unavailable", data)
                        self.assertTrue(json.loads(tool("opt", "--verify", input=data))["valid"])
                        self.assertEqual(json.loads(tool("vm", level, input=data))["result"], 42)
                    kept = json.loads(tool("", *flags, "--gc-ir", "--keep-symbol=api", *files))
                    self.assertLessEqual({"api", "idle"}, names(kept))
                    self.assertNotIn("offset", names(kept))
                    custom = tool("", *flags, "--gc-ir", "--entry=execute", *files)
                    self.assertNotIn("main", names(json.loads(custom)))
                    self.assertEqual(json.loads(tool("vm", "--entry=execute", input=custom))["result"], 42)
                    # A live undefined reference remains a real reference.
                    live = tool("", *flags, "--gc-ir", "--keep-symbol=never", *files)
                    self.assertIn("unavailable", live)
                    error = tool("", *flags, "--gc-ir", *files, files[0], ok=False)
                    self.assertIn("E.link.odr", error)

    def test_program_reachability_roots(self):
        flags = ("--target=vm", "--emit-ir")
        for extra, code in (
            (("--gc-ir", "--entry=unknown"), "E.link.root"),
            (("--gc-ir", "--keep-symbol=unknown"), "E.link.root"),
            (("--keep-symbol=main",), "E.driver.gc"),
            (("--gc-ir", "--keep-symbol="), "E.driver.gc"),
            (("--gc-ir", "-fsyntax-only"), "E.driver.gc"),
        ):
            error = tool("", *flags, *extra, "-", input="int main() {return 42;}", ok=False)
            self.assertIn(code, error)
        source = """
extern "C" {
__declspec(dllexport) int exported() { return 42; }
__declspec(dllexport) int exported_data;
__declspec(dllimport) int imported();
int unused() {return imported();}
}
int main() {return 42;}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            data = tool("", "--target=" + target, "--emit-ir", "--gc-ir", "-", input=source)
            module = json.loads(data)
            self.assertEqual(set(module["dll_exports"]), {"exported", "exported_data"})
            self.assertNotIn("imported", data)
            self.assertNotIn("unused", data)
            self.assertTrue(json.loads(tool("opt", "--verify", input=data))["valid"])

        error = tool("", *flags, "--gc-ir", "--entry=counter", "-",
                     input='extern "C" {int counter;} int main(){return 42;}', ok=False)
        self.assertIn("E.link.root", error)

    def test_program_reachability_lifetime(self):
        source = """
int state;
struct Tracker {
  Tracker() { state += 1; }
  ~Tracker() { state -= 1; }
};
Tracker first;
thread_local Tracker second;
struct Interface { virtual int run(int) = 0; };
struct Concrete : Interface { int run(int n) override { return n + state; } };
int execute(Interface *value) { return value->run(40); }
int main() {
  Concrete item;
  auto *selected = &second;
  return selected ? execute(&item) : 0;
}
"""
        for target in ("vm", "x86_64-linux", "aarch64-darwin", "x86_64-windows-gnu",
                       "x86_64-windows-msvc"):
            with self.subTest(target=target):
                flags = ("--target=" + target, "--emit-ir")
                normal = json.loads(tool("", *flags, "-", input=source))
                data = tool("", *flags, "--gc-ir", "-", input=source)
                def callbacks(module):
                    return {f["name"] for f in module["functions"]
                            if f.get("startup") or f["name"].startswith("__cf_tls_")}
                self.assertTrue(callbacks(normal))
                self.assertEqual(callbacks(normal), callbacks(json.loads(data)))
                self.assertTrue(json.loads(tool("opt", "--verify", input=data))["valid"])
                if target == "vm":
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=data))["result"], 42)

    def test_sysroot(self):
        pins = json.loads(tool("sysroot", "--list"))
        self.assertEqual({p["target"] for p in pins},
                         {"x86_64-linux", "aarch64-linux", "riscv64-linux"})
        with tempfile.TemporaryDirectory() as tmp:
            work = Path(tmp)
            out = work / "root"
            target = pins[0]
            flags = ["--offline", "--cache", work, "--target", target["target"], "-o", out]
            diagnostic = json.loads(tool("sysroot", *flags, ok=False))
            self.assertIn("missing", diagnostic["error"])
            archive = work / Path(target["archives"][0]["url"]).name
            archive.write_bytes(b"invalid")
            diagnostic = json.loads(tool("sysroot", *flags, ok=False))
            self.assertIn("integrity", diagnostic["error"])
            self.assertFalse(out.exists())
            out.mkdir()
            (out / "keep").write_text("user content")
            diagnostic = json.loads(tool("sysroot", *flags, ok=False))
            self.assertIn("exists", diagnostic["error"])
            self.assertEqual((out / "keep").read_text(), "user content")

    def test_pipe(self):
        for level in ("-O0", "-O1", "-O2"):
            module = tool("opt", level, LOOP)
            self.assertTrue(json.loads(tool("opt", "--verify", input=module))["valid"])
            for n in (0, 1, 100, -7):
                r = tool("vm", "--entry=sum", f"--arg={n}", input=module)
                self.assertEqual(json.loads(r)["result"], n * (n + 1) // 2 if n > 0 else 0)
            self.assertEqual(json.loads(tool("vm", input=module))["result"], 45)

    def test_refinement_inputs(self):
        # Export does not require a solver. Check the files consumed by
        # independent proof tools even on hosts without a Z3 installation.
        source = ROOT / "tests/verification/scalars.cpp"
        data = tool("fe", "--target=x86_64-linux", source)
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            options = ("--function", "twice", "--emit", root, "--emit-only")
            exported = json.loads(tool("verify", "-", *options, input=data))
            self.assertEqual(exported["format"], "cfcpp.refinement/1")
            self.assertEqual(exported["scope"], "selected")
            self.assertEqual(exported["counts"], {"EMITTED": 1})
            row, = exported["functions"]
            self.assertEqual(row["name"], "twice")
            self.assertNotIn("solver", exported)
            for item, keys, suffix in ((exported, ("source", "target"), ".cfir"),
                                       (row, ("domain", "violation"), ".smt2")):
                for key in keys:
                    digest = item[key + "_sha256"]
                    content = (root / (digest + suffix)).read_bytes()
                    self.assertEqual(hashlib.sha256(content).hexdigest(), digest)
                    if suffix == ".smt2":
                        self.assertIn(b"(set-logic QF_BV)", content)
                        self.assertEqual(content.count(b"(check-sat)"), 1)
                    else:
                        self.assertTrue(json.loads(tool("opt", "--verify", "-", input=content.decode()))["valid"])
            target = root / (exported["target_sha256"] + ".cfir")
            explicit = json.loads(tool("verify", "--against", target, *options, "-", input=data))
            self.assertEqual(explicit["functions"], exported["functions"])
            changed = root / "different.cfir"
            candidate = json.loads(data)
            candidate["target"] = "aarch64-windows"
            changed.write_text(json.dumps(candidate))
            for payload, flags, reason in (
                    (data, ("--against", changed), "interfaces"),
                    (data, ("--function", "missing"), "unknown function"),
                    (data, ("--against", root / "absent.cfir"), "absent.cfir"),
                    (tool("fe", "--target=vm", source), (), "native CFIR"),
                    ("{}", (), "cfcpp-opt")):
                proc = subprocess.run([*command("verify"), "-", *options, *flags],
                                      input=payload, capture_output=True, text=True, timeout=TOOL_TIMEOUT)
                self.assertEqual(proc.returncode, 2)
                report = json.loads(proc.stdout)
                self.assertEqual(report["status"], "ERROR")
                self.assertIn(reason, report["reason"])

    def test_dominating_stack_store(self):
        source = """
extern "C" {
int plus(int x) { return x + 1; }
int branch(int x, int n) {
  int y = plus(x);
  if (n) return y + x;
  return y - x;
}
int loop(int x, int n) {
  int sum = 0;
  for (int i = 0; i < n; ++i) sum += x;
  return sum;
}
int conditional(int n) {
  int x;
  if (n) x = 21;
  else x = 10;
  return x + x;
}
int partial(int n) {
  int x;
  if (n) x = 42;
  return x;
}
void adjust(int &x) { x = 42; }
int escaped(int n) {
  int x = 1;
  if (n) adjust(x);
  return x;
}
int observed(int n) {
  volatile int x = 42;
  if (n) return x;
  return 0;
}
int nested(int n, int x) {
  if (n <= 0) return 0;
  int y = plus(x);
  if (n == 1) return y + x;
  return y;
}
}
int main() {
  return branch(20, 1) == 41 && branch(20, 0) == 1 && loop(6, 7) == 42 &&
         conditional(0) == 20 && conditional(1) == 42 && partial(1) == 42 &&
         escaped(1) == 42 && escaped(0) == 1 && observed(1) == 42 &&
         nested(0, 20) == 0 && nested(1, 20) == 41 && nested(2, 20) == 21 ? 42 : 0;
}
"""
        for target in ("vm", "x86_64-linux", "aarch64-darwin",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            raw = tool("fe", "--target=" + target, "-", input=source)
            for level in ("-O1", "-O2"):
                with self.subTest(target=target, level=level):
                    ir = tool("opt", level, "-", input=raw)
                    functions = {f["name"]: [i["op"] for i in f["code"]]
                                 for f in json.loads(ir)["functions"]}
                    self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
                    # No forwarding from an arm that can be bypassed, from
                    # multiple definitions, or through escaped/volatile cells.
                    for name in ("partial", "conditional", "escaped", "observed"):
                        self.assertIn("load", functions[name])
                        self.assertIn("store", functions[name])
                    if target == "vm" or level == "-O1":
                        self.assertIn("load", functions["branch"])
                        continue
                    for name in ("branch", "nested"):
                        self.assertTrue({"load", "store", "alloc"}.isdisjoint(functions[name]))
                        self.assertEqual(functions[name].count("call"), 1)
                    # Only the two mutable induction variables need homes.
                    self.assertEqual(functions["loop"].count("alloc"), 2)

    def test_inline_leaves(self):
        source = """
static int local(int v) {return v + 1;}
inline int plus(int a, int b) {return a + b;}
template<class T> constexpr T&& forward(T& x) {return static_cast<T&&>(x);}
struct R {
  int n, m;
  constexpr int size() const {return m - n;}
  constexpr int& operator*() {return n;}
  void set(int x) {m = x;}
};
extern "C" int use(R& obj) {
  int q = local(obj.size());
  obj.set(q);
  return plus(*obj, forward(q));
}
extern "C" int folded() {return plus(local(41), 0);}
extern "C" {
  int side();
  inline int duplicate(int v) {return v + v;}
  inline int ignore(int x) {return 0;}
  inline int twice(int x) {return duplicate(x);}
  int once() {int x = twice(side()); return x + ignore(side());}
  inline void touch(volatile int &x) {x = x + 1;}
  int access(volatile int &x) {touch(x); return x;}
  inline double divide(double x) {return 1.0 / x;}
  int effect(double x) {divide(x); return 0;}
  int common() {return 0;}
  int nonlocal() {return common();}
  inline int vari(int n, ...) {return n;}
  int extra() {return vari(1, 2);}
  int indirect(int (*f)(int)) {return f(3);}
  using Fn = int(*)(int);
  Fn address() {return &duplicate;}
  [[gnu::noinline]] inline int keep1(int);
  inline int keep1(int x) {return x;}
  __attribute__((__noinline__)) static int keep2(int x) {return x;}
  static int keep3(int x) __attribute__((noinline)) {return x;}
  [[clang::noinline]] inline int keep4(int x) {return x;}
  inline int stack(int n) {volatile int value = n; return value;}
  int out(int x) {return stack(x);}
  inline int branch(int x) {return x ? 1 : 2;}
  int paths(int x) {return branch(x);}
  int keep() {return keep1(1) + keep2(2) + keep3(3) + keep4(4);}
}
"""
        windows = """
extern "C" {
  __declspec(noinline) inline int keep_decl(int);
  inline int keep_decl(int x) {return x;}
  __declspec(dllexport) inline int keep_exp(int x) {return x;}
  int preserved() {return keep_decl(1) + keep_exp(2);}
}
"""

        def optimize(raw, level):
            result = json.loads(tool("opt", "-O" + str(level), "-", input=raw))
            return {f["name"]: f["code"] for f in result["functions"]}

        def calls(body):
            return [x["symbol"] for x in body if x["op"] == "call"]

        for target in ("x86_64-linux", "aarch64-darwin",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                win = "windows" in target
                raw = tool("fe", "--target=" + target, "-", input=source + (windows if win else ""))
                for level in (0, 1):
                    self.assertEqual(len(calls(optimize(raw, level)["folded"])), 2)
                functions = optimize(raw, 2)
                self.assertEqual(calls(functions["use"]), [])
                self.assertEqual([x["op"] for x in functions["folded"]], ["const", "ret"])
                self.assertEqual(functions["folded"][0]["imm"], 42)
                self.assertEqual(calls(functions["once"]), ["side", "side"])
                self.assertEqual([x["op"] for x in functions["access"] if x.get("volatile")],
                                 ["load", "store", "load"])
                self.assertIn("div", [x["op"] for x in functions["effect"]])
                self.assertEqual(calls(functions["nonlocal"]), ["common"])
                self.assertEqual(calls(functions["extra"]), ["vari"])
                self.assertIn("indirect", [x["op"] for x in functions["indirect"]])
                self.assertEqual(calls(functions["out"]), ["stack"])
                self.assertEqual(calls(functions["paths"]), ["branch"])
                self.assertIn("duplicate", functions)
                self.assertIn("duplicate", [x.get("symbol") for x in functions["address"]])
                self.assertEqual(len(calls(functions["keep"])), 4)
                if win:
                    self.assertEqual(calls(functions["preserved"]), ["keep_decl", "keep_exp"])

                image = json.loads(raw)
                image["functions"].reverse()
                self.assertEqual(calls(optimize(json.dumps(image), 3)["once"]), ["side", "side"])
                if win:
                    # Even if a producer marked the original ODR definition, a
                    # later library fallback must remain replaceable at link time.
                    for fn in image["functions"]:
                        if fn["name"] == "duplicate":
                            self.assertTrue(fn["inline_candidate"])
                            fn["library_fallback"] = True
                    self.assertEqual(calls(optimize(json.dumps(image), 2)["twice"]), ["duplicate"])

                for fn in image["functions"]:
                    fn.pop("inline_candidate", None)
                legacy = optimize(json.dumps(image), 2)
                self.assertEqual(len(calls(legacy["folded"])), 2)
        for target in ("vm", "wasm64"):
            raw = tool("fe", "--target=" + target, "-", input=source)
            self.assertEqual(len(calls(optimize(raw, 2)["folded"])), 2)

    def test_inline_forward_branches(self):
        source = """
extern "C" {
inline int pick(bool choose, const volatile int *a, const volatile int *b) {
  if (choose) return *a;
  return *b;
}
inline int select(int k, int a, int b) {
  if (k == 0) return a;
  if (k == 1) return b;
  return a + b;
}
inline int checked(unsigned i, int* a) {
  if (i >= 2) __builtin_trap();
  return a[i];
}
inline void mark(int n, volatile int& v) {
  if (n) v = n;
}
inline int repeated(int &n) {
  while (n > 0) --n;
  return n;
}
inline int next(int n);
int no_calls(int n, int* a, volatile int& v) {
  mark(n, v);
  int x = pick(n, a, a + 1);
  int y = pick(!n, a, a + 1);
  return select(n, x, y) + checked(n, a);
}
int tail(bool n, const volatile int *a, const volatile int *b) {
  return pick(n, a, b);
}
int loop(int &n) {return repeated(n);}
int sibling(int n) {return next(n);}
int other(int n);
inline int next(int n) {if (n) return other(n); return 0;}
}
"""

        def optimized(image):
            result = json.loads(tool("opt", "-O2", "-", input=json.dumps(image)))
            return {f["name"]: f["code"] for f in result["functions"]}

        def calls(code):
            return [x["symbol"] for x in code if x["op"] == "call"]

        for target in ("x86_64-linux", "aarch64-darwin", "aarch64-linux",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                image = json.loads(tool("fe", "--target=" + target, "-", input=source))
                # Give separate callees the same sparse labels in reverse
                # order. Clones must not share labels with one another.
                for f in image["functions"]:
                    if f["name"] not in {"pick", "mark", "select", "checked"}:
                        continue
                    for x in f["code"]:
                        if x["op"] in {"label", "jump", "branch"}:
                            x["imm"] = (1 << 31) - x["imm"]
                        if x["op"] == "branch":
                            x["extra"] = (1 << 31) - x["extra"]
                fns = optimized(image)
                body = fns["no_calls"]
                self.assertEqual(calls(body), [])
                self.assertEqual([x["op"] for x in body if x.get("volatile")],
                                 ["store", "load", "load", "load", "load"])
                self.assertIn("trap", [x["op"] for x in body])
                tail = fns["tail"]
                self.assertEqual(calls(tail), [])
                self.assertEqual(sum(x["op"] == "ret" for x in tail), 2)
                self.assertNotIn("alloc", [x["op"] for x in tail])
                self.assertEqual(calls(fns["loop"]), ["repeated"])
                self.assertEqual(calls(fns["sibling"]), ["next"])
                image["functions"].reverse()
                self.assertEqual(optimized(image)["no_calls"], body)

    def test_integer_reductions(self):
        source = """extern "C" {
          int side();
          int effects(int n) {
            volatile int v = n;
            int first = v;
            int second = side();
            return (first & 0) | (second * 0);
          }
          int equal(int n) { return n / n; }
          unsigned shared(unsigned x, unsigned y) { return 8 + x / 8 + y % 8 + x * 8; }
          int signed_ops(int x, int y) { return x / 8 + y % 8; }
          double floating(double x) { return x * 0.0 + x / x; }
          bool compare(double x) { return x == x; }
          int narrow(int x) { return int((signed char)x); }
          int check(int x) { return 0 * (1 / x); }
        }"""
        def optimized(target):
            module = tool("fe", "--target=" + target, "-", input=source)
            return tool("opt", "-O2", "-", input=module)

        native = optimized("x86_64-linux")
        functions = {f["name"]: f["code"] for f in json.loads(native)["functions"]}
        effects = functions["effects"]
        self.assertEqual([i["op"] for i in effects if i.get("volatile")], ["store", "load"])
        self.assertEqual([i["symbol"] for i in effects if i["op"] == "call"], ["side"])
        operations = {name: [x["op"] for x in code] for name, code in functions.items()}
        self.assertFalse({"and", "or", "mul"}.intersection(operations["effects"]))
        self.assertEqual(operations["equal"], ["const", "ret"])
        self.assertEqual(functions["equal"][0]["imm"], 1)
        self.assertEqual(operations["check"], ["const", "ret"])
        self.assertEqual(operations["narrow"].count("cast"), 2)
        self.assertIn("eq", operations["compare"])
        self.assertTrue({"div", "mul"}.issubset(operations["floating"]))
        self.assertTrue({"div", "mod"}.issubset(operations["signed_ops"]))
        self.assertTrue({"shl", "shr", "and"}.issubset(operations["shared"]))
        self.assertFalse({"mul", "div", "mod"}.intersection(operations["shared"]))
        result = tool("vm", "--entry=shared", "--arg=8", "--arg=9", "-", input=native)
        self.assertEqual(json.loads(result)["result"], 74)
        checked = optimized("vm")
        for name in ("check", "equal"):
            error = tool("vm", "--json", "--entry=" + name, "--arg=0", "-", input=checked, ok=False)
            self.assertEqual(json.loads(error)["code"], "E.vm.ub.division")

    def test_observable_checkpoint(self):
        source = """#include <utility>
extern "C" int putchar(int);
int main() {
    putchar('x');
    std::observable_checkpoint();
    __builtin_unreachable();
}
"""
        raw = tool("fe", "--target=vm", "-std=c++26", "-", input=source)
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=raw)
            functions = {f["name"]: f["code"] for f in json.loads(ir)["functions"]}
            main = functions["main"]
            calls = [inst["symbol"] for inst in main if inst["op"] == "call"]
            self.assertEqual(calls[0], "putchar")
            self.assertIn("observable_checkpoint", calls[1])
            self.assertEqual(main[-1]["op"], "trap")
            fences = [i for i in functions[calls[1]] if i["op"] == "atomic_fence"]
            self.assertEqual([i.get("imm") for i in fences], [1])

    def test_launder_ir(self):
        source = """#include <new>
union U { int a; int b; float f; };
int main() {
    U u{40};
    int a[2][2]{{1,2},{3,4}};
    return *std::launder(&u.b) + a[0][1];
}
"""
        raw = tool("fe", "--target=vm", "-", input=source)
        original = json.loads(raw)
        field = original["unions"][0]["fields"][0]
        self.assertIn(field["type"], {t["type"] for t in original["occupants"]})
        self.assertIn("__cf_launder$", raw)
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=raw)
            self.assertEqual(json.loads(ir)["occupants"], original["occupants"])
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
        native = tool("fe", "--target=x86_64-linux", "-", input=source)
        self.assertNotIn("__cf_launder$", native)
        self.assertNotIn("occupants", json.loads(native))
        for change in ("absent", "empty", "duplicate", "stride", "automatic", "bounds"):
            bad = copy.deepcopy(original)
            if change == "absent":
                del bad["occupants"]
            elif change == "empty":
                bad["occupants"][0]["at_start"] = []
            elif change == "duplicate":
                bad["occupants"].append(bad["occupants"][0])
            elif change == "stride":
                bad["unions"][0]["fields"][0]["element_type"] = field["type"]
            elif change == "automatic":
                allocation = next(x for f in bad["functions"] for x in f["code"]
                                  if x["op"] == "alloc" and x.get("symbol"))
                allocation["symbol"] = "616273656e74"
            else:
                bound = next(x for f in bad["functions"] for x in f["code"] if x["op"] == "bounds")
                bound["extra"] = 2
            error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.verify")
        # Older images omitted both the table and the references to it.
        del original["occupants"]
        for function in original["functions"]:
            for inst in function["code"]:
                if inst["op"] == "alloc":
                    inst.pop("symbol", None)
        for member in original["unions"][0]["fields"]:
            del member["type"]
        self.assertTrue(json.loads(tool("opt", "--verify", "-", input=json.dumps(original)))["valid"])

    def test_storage_provider_ir(self):
        source = """void* operator new(decltype(sizeof(0)), void* p) noexcept { return p; }
struct Item { int n; };
struct Store { int id; alignas(Item) unsigned char data[8]; };
int main() {
    Store s{1};
    const Item *old = new (s.data + 4) const Item{0};
    new (s.data + 4) const Item{41};
    return s.id + __builtin_launder(old)->n;
}
"""

        def store(ir):
            return next(t for t in ir["occupants"] if bytes.fromhex(t["type"]) == b"Store")

        raw = tool("fe", "--target=vm", "-", input=source)
        original = json.loads(raw)
        layout = store(original)
        self.assertEqual(layout["size"], 12)
        self.assertEqual([(f["offset"], f["size"], f["stride"], f["storage"])
                          for f in layout["members"]], [(0, 4, 4, False), (4, 8, 1, True)])
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=raw)
            self.assertEqual(store(json.loads(ir)), layout)
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
        bad = source.replace("__builtin_launder(old)", "old")
        bad_ir = tool("fe", "--target=vm", "-", input=bad)
        failed = tool("vm", "--json", "-", input=bad_ir, ok=False)
        self.assertEqual(json.loads(failed)["code"], "E.vm.ub.lifetime")
        for change in ("outside", "stride", "overlap", "unknown", "empty", "cycle", "provider"):
            bad = copy.deepcopy(original)
            layout = store(bad)
            first, second = layout["members"]
            if change == "outside":
                second["offset"] = 2147483647
            elif change == "stride":
                second.update(storage=False, stride=3)
            elif change == "overlap":
                second["offset"] = 2
            elif change == "unknown":
                first["type"] = "absent"
            elif change == "empty":
                layout["members"] = []
            elif change == "cycle":
                first["type"] = layout["type"]
            elif change == "provider":
                first["storage"] = True
            err = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(err)["code"], "E.ir.verify", change)
        for description in original["occupants"]:
            description.pop("members", None)
            description.pop("size", None)
        verified = tool("opt", "--verify", "-", input=json.dumps(original))
        self.assertTrue(json.loads(verified)["valid"])

    def test_byte_transfer_ir(self):
        source = """struct C { unsigned char bits:3; int n; };
extern "C" int pick(C x [[indeterminate]], int index, C y [[indeterminate]]) {
    unsigned char byte = index ? x.bits : y.bits;
    byte = 42;
    return byte;
}
int main() { auto p = pick; C x, y; return p(x, 1, y); }"""
        for target in ("vm", "x86_64-linux"):
            raw = tool("fe", "-std=c++26", "--target=" + target, "-", input=source)
            original = json.loads(raw)
            for level in ("-O0", "-O1", "-O2"):
                ir = tool("opt", level, "-", input=raw)
                pick = next(f for f in json.loads(ir)["functions"] if f["name"] == "pick")
                ops = {x["op"] for x in pick["code"] if x.get("byte_transfer")}
                if target == "vm":
                    self.assertEqual(pick["indeterminate_params"], [0, 2])
                    self.assertEqual(ops, {"load", "load_bits"})
                    self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
                else:
                    self.assertNotIn("indeterminate_params", pick)
                    self.assertFalse(ops)

            def reject(*, indices=None, op=None, kind=None, standard="c++26"):
                bad = copy.deepcopy(original)
                bad["standard"] = standard
                fn = next(f for f in bad["functions"] if f["name"] == "pick")
                if indices is not None:
                    fn["indeterminate_params"] = indices
                if op:
                    node = next(x for x in fn["code"] if x["op"] == op
                                and (kind is None or x.get("type") == kind))
                    node["byte_transfer"] = True
                error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                self.assertEqual(json.loads(error)["code"], "E.ir.verify")

            if target == "vm":
                for indices in ([-1], [1], [3], [0, 0], [2, 0]):
                    reject(indices=indices)
                reject(standard="c++23")
                for op in ("arg", "store"):
                    reject(op=op)
                reject(op="load", kind="i32")
            else:
                reject(indices=[0])
                reject(op="load", kind="u8")

    def test_bit_count_library_paths(self):
        source = """#include <bit>
static_assert(std::countl_zero(0u) == 32 && std::countr_zero(0ull) == 64);
static_assert(std::popcount(255u) == 8 && std::popcount(0u) == 0);
int counts(unsigned n) {
  return std::popcount(n) + std::countl_zero(n) + std::countr_zero(n);
}
int main() { return counts(42u); }"""
        ops = {"clz", "ctz", "popcount"}
        for flags in ((), ("-D__CFCPP_PORTABLE_BIT_COUNTS=1",)):
            with self.subTest(flags=flags):
                raw = tool("fe", "--target=vm", *flags, "-", input=source)
                emitted = {i["op"] for f in json.loads(raw)["functions"] for i in f["code"]}
                self.assertEqual(emitted & ops, set() if flags else ops)
                for level in ("-O0", "-O2"):
                    ir = tool("opt", level, "-", input=raw)
                    self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 30)

    def test_bit_count_ir(self):
        for op, x in (("clz", 1 << 21), ("ctz", 1 << 42), ("popcount", (1 << 42) - 1)):
            with self.subTest(op=op):
                source = f"int main() {{ return int(__builtin_cfcpp_{op}({x}ull)); }}"
                original = json.loads(tool("fe", "--target=x86_64-linux", "-", input=source))
                code = original["functions"][0]["code"]
                node = next(i for i in code if i["op"] == op)
                self.assertEqual(node["type"], "u64")
                for level in ("-O0", "-O1", "-O2"):
                    ir = tool("opt", level, "-", input=json.dumps(original))
                    self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
                    if level != "-O0":
                        self.assertFalse(any(i["op"] == op for i in
                                             json.loads(ir)["functions"][0]["code"]))
                for patch in ({"args": []}, {"type": "u8"}, {"type": "i64"}):
                    bad = copy.deepcopy(original)
                    bad["functions"][0]["code"][code.index(node)].update(patch)
                    error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")
                for bad_value in ("3", "false", "3.0", "nullptr"):
                    error = tool("check", "--json", "-", ok=False,
                                 input=f"int f() {{ return __builtin_cfcpp_{op}({bad_value}); }}")
                    self.assertIn("E.bit.count", error)

    def test_sqrt_ir(self):
        for ty, value in (("f32", "1764.f"), ("f64", "1764.")):
            source = f"int main() {{ return int(__builtin_cfcpp_sqrt({value})); }}"
            original = json.loads(tool("fe", "--target=x86_64-linux", "-", input=source))
            code = original["functions"][0]["code"]
            root = next(i for i in code if i["op"] == "sqrt")
            self.assertEqual(root["type"], ty)
            for level in ("-O0", "-O1", "-O2"):
                ir = tool("opt", level, "-", input=json.dumps(original))
                self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
                if level != "-O0":
                    self.assertNotIn("sqrt", [i["op"] for i in
                                              json.loads(ir)["functions"][0]["code"]])
            for patch in ({"args": []}, {"type": "i32"},
                          {"type": "f32" if ty == "f64" else "f64"}):
                bad = copy.deepcopy(original)
                bad["functions"][0]["code"][code.index(root)].update(patch)
                err = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                self.assertEqual(json.loads(err)["code"], "E.ir.verify")
        error = tool("check", "--json", "-", ok=False,
                     input="int f() { return __builtin_cfcpp_sqrt(9); }")
        self.assertIn("E.sqrt.type", error)

    def test_declared_alignment(self):
        # Inspect the actual requests. A coincidentally aligned stack
        # address can hide a dropped alignment on an automatic variable.
        source = """
template<class T> struct Shape { static constexpr int value = 8; };
alignas(Shape<int>::value * 2) char global[3];
int main(){
    alignas(16) char a[3];
    alignas(Shape<char>::value) char b;
    alignas(0) int plain;
    return sizeof(a) + sizeof(b) + sizeof(plain) + sizeof(global);
}"""
        for target in ("vm", "x86_64-linux", "aarch64-linux", "riscv64-linux", "wasm64"):
            with self.subTest(target=target):
                raw = tool("fe", "--target=" + target, "-", input=source)
                module = json.loads(raw)
                global_ = next(x for x in module["data"] if x["name"] == "global")
                self.assertEqual(global_["align"], 16)
                code = next(f["code"] for f in module["functions"] if f["name"] == "main")
                slots = [(x["imm"], x["extra"]) for x in code if x["op"] == "alloc"]
                self.assertIn((3, 16), slots)
                self.assertIn((1, 8), slots)
                self.assertIn((4, 4), slots)
                if target == "vm":
                    self.assertEqual(json.loads(tool("vm", "-", input=raw))["result"], 11)

    def test_gnu_packed_records(self):
        source = """
#include <cstddef>

struct __attribute__((packed)) Head { char c; int x; };
struct Tail {
  char c;
  int x;
  constexpr int sum() const { return c + x; }
} __attribute__((__packed__));
struct [[gnu::packed]] Cxx { char c; int x; };
struct One { char c; int x __attribute__((packed)); short y; };
struct Array { char c; int x[2] __attribute__((packed)); };
struct __attribute__((packed)) Explicit { char c; alignas(4) int x; };
union __attribute__((packed)) Choice { char c; int x; };
struct Outer {
  char prefix;
  struct Inner { char c; int x; } inner;
} __attribute__((packed));
template<class T> struct __attribute__((__packed__)) Item { char c; T x; };
template<class T> struct Item<T *> { char c; int x; };
template<class T> struct Entry { char c; T x; } __attribute__((packed));
template<class T> struct Container {
  struct Inside { char c; T x; } __attribute__((packed));
};
struct Base { int n; };
struct __attribute__((packed)) Derived : Base { char tag; int value; };
#pragma pack(push, 2)
struct __attribute__((packed)) P { char c; int x; };
struct Q { char c; int x; };
#pragma pack(pop)

static_assert(sizeof(Head) == 5 && alignof(Head) == 1 && offsetof(Head, x) == 1);
static_assert(sizeof(Tail) == sizeof(Head) && alignof(Tail) == 1);
static_assert(sizeof(Cxx) == 5 && sizeof(One) == 8 && offsetof(One, x) == 1);
static_assert(offsetof(One, y) == 6 && sizeof(Array) == 9);
static_assert(sizeof(Explicit) == 8 && offsetof(Explicit, x) == 4);
static_assert(sizeof(Choice) == 4 && alignof(Choice) == 1);
static_assert(sizeof(Outer::Inner) == 8 && sizeof(Outer) == 9);
static_assert(offsetof(Outer, inner) == 1 && offsetof(Outer::Inner, x) == 4);
static_assert(sizeof(Item<int>) == 5 && sizeof(Item<int *>) == 8);
static_assert(sizeof(Entry<long long>) == 9 && sizeof(Container<int>::Inside) == 5);
static_assert(sizeof(Derived) == 12 && alignof(Derived) == 4);
static_assert(sizeof(P) == 5 && sizeof(Q) == 6);
constexpr Tail sample{2, 40};
static_assert(sample.sum() == 42);
int main() {
  Head h[3]{};
  h[1].x = 10;
  h[2].x = 20;
  Outer o{};
  o.inner.x = h[2].x;
  Item<int> t{1, h[1].x};
  Entry<long long> e{2, 12};
  return o.inner.x + t.x + int(e.x);
}
"""
        for target in ("vm", "x86_64-linux", "aarch64-darwin",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                ir = tool("fe", "--target=" + target, "-", input=source)
                for level in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", level, input=ir))["result"], 42)
        for bad in (
            "struct __attribute__((packed(2))) Bad { int x; };",
            "struct Bad { int x; } __attribute__((packed(2)));",
            "struct Bad { int x __attribute__((packed(2))); };",
            "struct [[gnu::packed(1)]] Bad { int x; };",
            "__attribute__((packed)) int global;",
        ):
            with self.subTest(bad=bad):
                error = tool("", "-fsyntax-only", "-", input=bad, ok=False)
                self.assertIn("E.attribute.packed", error)

    def test_packed_ir(self):
        source = """
#pragma pack(push, 1)
struct S { char tag; int n; };
#pragma pack(pop)
int main() { S s{2, 40}; return s.tag + s.n; }
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            native = json.loads(tool("fe", "--target=" + target, "-", input=source))
            self.assertFalse(any(x["op"] == "packed" for f in native["functions"]
                                 for x in f["code"]))
        ir = json.loads(tool("fe", "--target=vm", "-", input=source))
        self.assertEqual(json.loads(tool("vm", "-", input=json.dumps(ir)))["result"], 42)
        for patch in ({"imm": 0}, {"imm": 3}, {"imm": -1}, {"imm": 32},
                      {"extra": 1}, {"type": "i64"}, {"args": []}):
            with self.subTest(patch=patch):
                bad = copy.deepcopy(ir)
                inst = next(x for f in bad["functions"] for x in f["code"]
                            if x["op"] == "packed")
                self.assertEqual(inst["imm"], 1)
                inst.update(patch)
                error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                self.assertEqual(json.loads(error)["code"], "E.ir.verify")

        source = """
#pragma pack(push, 1)
struct S { char tag; int n; };
#pragma pack(pop)
S object{1, 42};
int *address = &object.n;
int main() { return *address; }
"""
        for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc"):
            ir = json.loads(tool("fe", "--target=" + target, "-", input=source))
            fix = next(r for d in ir["data"] for r in d.get("fixups", []))
            if target == "vm":
                self.assertEqual(fix["packing"], 1)
                loaded = json.loads(tool("vm", "-", input=json.dumps(ir)))
                self.assertEqual(loaded["result"], 42)
                fix["packing"] = 3
            else:
                self.assertNotIn("packing", fix)
                fix["packing"] = 1
            error = tool("opt", "--verify", "--json", "-", input=json.dumps(ir), ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.verify")

    def test_atomic_snapshot(self):
        source = """
struct Item {
    int n;
    constexpr Item(int v) : n(v) {}
    Item(const Item &) = delete;
    Item &operator=(const Item &) = default;
};
constexpr Item x(42);
static_assert(__builtin_cfcpp_atomic(snapshot, x).n == 42);
"""
        tool("", "-std=c++26", "-fsyntax-only", "-", input=source)
        for decl in ("int v", "volatile Item v{1}",
                     "struct X { ~X() {} } v", "struct X { int a; X(const X &) {} }; extern X v"):
            with self.subTest(decl=decl):
                bad = source + decl + "; auto bad = __builtin_cfcpp_atomic(snapshot, v);"
                error = tool("", "-std=c++26", "-fsyntax-only", "-", input=bad, ok=False)
                self.assertIn("E.atomic", error)

    def test_atomic_orders(self):
        source = """
int main() {
    int x = 0, expected = 0;
    __builtin_cfcpp_atomic(store, &x, 40, 3);
    __builtin_cfcpp_atomic(fence, 4);
    if (__builtin_cfcpp_atomic(compare, &x, &expected, 91, 4, 2)) return 1;
    if (expected != 40) return 2;
    if (!__builtin_cfcpp_atomic(compare, &x, &expected, 42, 4, 2)) return 3;
    __builtin_cfcpp_atomic(signal_fence, 5);
    int old = __builtin_cfcpp_atomic(exchange, &x, 99, 0);
    return __builtin_cfcpp_atomic(load, &x, 2) == 99 ? old : 4;
}"""
        ir = json.loads(tool("fe", "--target=vm", "-", input=source))
        code = ir["functions"][0]["code"]
        widths = {"atomic_store": 2, "atomic_load": 1, "atomic_exchange": 2,
                  "atomic_compare": 3, "atomic_fence": 0}
        self.assertEqual({node["op"] for node in code if node["op"].startswith("atomic_")},
                         set(widths))
        fences = [node for node in code if node["op"] == "atomic_fence"]
        self.assertEqual([node.get("imm", 0) for node in fences], [0, 1])
        legacy = copy.deepcopy(ir)
        address = next(node for node in code if node["op"] == "atomic_store")["args"][0]
        for index, node in enumerate(code):
            op = node["op"]
            if op not in widths:
                continue
            args = node.get("args", [])
            width = widths[op]
            self.assertEqual(len(args), width + (2 if op == "atomic_compare" else 1))
            old = legacy["functions"][0]["code"][index]
            old["args"] = args[:width]
            old.pop("imm", None)
            patches = [{"imm": 2}, {"extra": 1}, {"args": [*args, address]}]
            for pos in range(width, len(args)):
                patches.append({"args": args[:pos] + [address] + args[pos+1:]})
            if op == "atomic_compare":
                patches.append({"args": args[:-1]})
            for patch in patches:
                with self.subTest(op=op, patch=patch):
                    bad = copy.deepcopy(ir)
                    bad["functions"][0]["code"][index].update(patch)
                    error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")
        for module in (ir, legacy):
            for level in ("-O0", "-O2"):
                optimized = tool("opt", level, "-", input=json.dumps(module))
                self.assertEqual(json.loads(tool("vm", "-", input=optimized))["result"], 42)

    def test_cfenv_global_names(self):
        source = """#include <cfenv>
int check() {
  ::fenv_t saved;
  ::fexcept_t current;
  if (::feholdexcept(&saved) || ::feclearexcept(FE_ALL_EXCEPT) ||
      ::feraiseexcept(FE_INVALID) || ::fegetexceptflag(&current, FE_INVALID))
    return 1;
  bool raised = std::fetestexcept(FE_INVALID) && ::fetestexcept(FE_INVALID);
  return !::fesetenv(&saved) && raised ? 42 : 2;
}
extern "C" {
#include <fenv.h>
}
int main() { return check(); }"""
        for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc",
                       "x86_64-linux", "aarch64-darwin"):
            with self.subTest(target=target):
                ir = tool("fe", "--target=" + target, "-", input=source)
                if target == "vm":
                    self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)

    def test_fenv_ir(self):
        source = """int main() {
  auto saved = __builtin_cfcpp_fenv_get();
  __builtin_cfcpp_fenv_set(saved);
  return __builtin_cfcpp_fenv_get() == saved ? 42 : 0;
}"""
        original = json.loads(tool("fe", "--target=x86_64-linux", "-", input=source))
        code = original["functions"][0]["code"]
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=json.dumps(original))
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
            ops = [i["op"] for i in json.loads(ir)["functions"][0]["code"]]
            self.assertEqual(ops.count("fenv_get"), 2)
            self.assertEqual(ops.count("fenv_set"), 1)
        for op, patch in (("fenv_get", {"type": "f64"}), ("fenv_set", {"args": []})):
            bad = copy.deepcopy(original)
            pos = next(i for i, node in enumerate(code) if node["op"] == op)
            bad["functions"][0]["code"][pos].update(patch)
            error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.verify")

    def test_jump_ir(self):
        source = ROOT / "tests/conformance/cases/library/setjmp-repeat.cpp"
        original = json.loads(tool("fe", "--target=vm", source))
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=json.dumps(original))
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
            ops = [i["op"] for f in json.loads(ir)["functions"] for i in f["code"]]
            self.assertEqual(ops.count("save_context"), 1)
            self.assertEqual(ops.count("restore_context"), 1)
        for op, change in (("save_context", "type"), ("save_context", "arity"),
                           ("restore_context", "order"), ("restore_context", "arity")):
            bad = copy.deepcopy(original)
            jump = next(i for f in bad["functions"] for i in f["code"] if i["op"] == op)
            if change == "type":
                jump["type"] = "u32"
            elif change == "arity":
                jump["args"].pop()
            else:
                jump["args"].reverse()
            error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.verify")

    def test_breakpoint_ir(self):
        source = """#include <debugging>
int main() {
  std::breakpoint();
  return 42;
}"""
        original = tool("fe", "-std=c++26", "--target=vm", "-", input=source)
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=original)
            err = json.loads(tool("vm", "--json", "-", input=ir, ok=False))
            self.assertEqual(err["code"], "E.vm.breakpoint")
            self.assertEqual(err["location"]["line"], 3)
            functions = json.loads(ir)["functions"]
            body = next(f["code"] for f in functions
                        if any(i["op"] == "breakpoint" for i in f["code"]))
            self.assertEqual(body[-1]["op"], "ret")
        bad = json.loads(original)
        inst = next(i for f in bad["functions"] for i in f["code"]
                    if i["op"] == "breakpoint")
        inst.update(type="i32", dst=1)
        error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
        self.assertEqual(json.loads(error)["code"], "E.ir.verify")
        for arch, opcode in (("x86_64", "0xcc"),
                             ("aarch64", "0x00, 0x00, 0x20, 0xd4"),
                             ("riscv64", "0x73, 0x00, 0x10, 0x00")):
            asm = tool("", "-std=c++26", "-O2", "-S", f"--target={arch}-linux",
                       "-o", "-", "-", input=source)
            self.assertIn(".byte " + opcode, asm)

    def test_stacktrace_ir(self):
        source = ROOT / "tests/conformance/cases/library/stacktrace-current.cpp"
        original = tool("fe", "--target=vm", "-std=c++23", source)
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=original)
            self.assertTrue(json.loads(tool("opt", "--verify", "-", input=ir))["valid"])
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
        with tempfile.TemporaryDirectory() as tmp:
            bridge = Path(tmp) / "bridge.cpp"
            bridge.write_text("int capture(); int bridge() { return capture(); }")
            caller = Path(tmp) / "caller.cpp"
            caller.write_text("""#include <stacktrace>
int bridge();
int capture() { return std::stacktrace::current().size(); }
int main() { return bridge(); }
""")
            for flags, count in (([], 2), (["-fstacktrace"], 3)):
                result = tool("", "--json", "--run", "-std=c++23", *flags, bridge, caller)
                self.assertEqual(json.loads(result)["result"], count)

    def test_variadic_ir(self):
        source = ROOT / "tests/conformance/cases/library/varargs-mixed.cpp"
        original = json.loads(tool("fe", "--target=vm", source))
        caller = next(f for f in original["functions"] if f["name"] == "main")
        call = next(i for i in caller["code"] if "variadic_types" in i)
        self.assertEqual(call["variadic_types"], ["int", "double", "long long", "int*"])
        self.assertEqual(call["extra"], 2)
        for level in ("-O0", "-O1", "-O2"):
            ir = tool("opt", level, "-", input=json.dumps(original))
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
        for change in ({"extra": 0}, {"variadic_types": ["int"]},
                       {"extra": 1, "variadic_types": ["int"] + call["variadic_types"]}):
            bad = copy.deepcopy(original)
            function = next(f for f in bad["functions"] if f["name"] == "main")
            next(i for i in function["code"] if "variadic_types" in i).update(change)
            err = tool("opt", "--json", "--verify", "-", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(err)["code"], "E.ir.verify")
        callee = next(f for f in original["functions"] if f.get("variadic"))
        callee["variadic"] = False
        err = tool("opt", "--json", "-", input=json.dumps(original), ok=False)
        self.assertEqual(json.loads(err)["code"], "E.ir.verify")

    def test_variadic_string_inputs(self):
        source = """
#include <cstdarg>
int first(int n, ...) {
    std::va_list args;
    va_start(args, n);
    auto text = __builtin_cfcpp_varargs(__string, args, const wchar_t*);
    auto suffix = __builtin_cfcpp_varargs(__string, args, const char*);
    va_end(args);
    return text[0] + suffix[0];
}
int main() {
    wchar_t text[]{20, 0};
    char suffix[]{22, 0};
    return first(2, text, suffix);
}
"""
        module = json.loads(tool("fe", "--target=vm", "-", input=source))
        function = next(f for f in module["functions"] if f.get("variadic"))
        read = next(i for i in function["code"] if i["op"] == "va_arg")
        self.assertEqual((read["imm"], read["symbol"]), (1, "wchar_t const*"))
        for level in ("-O0", "-O2"):
            ir = tool("opt", level, "-", input=json.dumps(module))
            self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
        saved = read.copy()
        for change in ({"imm": 2}, {"symbol": "int const*"}, {"symbol": "wchar_t*"}):
            read.update(change)
            err = tool("opt", "--json", "--verify", "-", input=json.dumps(module), ok=False)
            self.assertEqual(json.loads(err)["code"], "E.ir.verify")
            read.update(saved)
        for change in ({"imm": 0}, {"symbol": "char const*"}):
            read.update(change)
            err = tool("vm", "--json", "-", input=json.dumps(module), ok=False)
            self.assertEqual(json.loads(err)["code"], "E.vm.ub.va-type")
            read.update(saved)

    def test_variadic_diagnostics(self):
        for source, code in [
            ("int f(int n){std::va_list a;va_start(a,n);return n;}", "E.va.context"),
            ("int main(){int a;va_end(a);}", "E.va.list"),
            ("int main(){std::va_list a;va_arg(a,int&);}", "E.va.type"),
            ("int main(){std::va_list a;__builtin_cfcpp_varargs(__string,a,int*);}", "E.va.type"),
            ("struct S;int main(){std::va_list a;va_arg(a,S);}", "E.va.type"),
            ("struct S{~S(){}};int f(...);int main(){return f(S{});}", "E.unsupported.va.class"),
        ]:
            with self.subTest(source=source):
                err = tool("check", "-std=c++23", "--json", "-", ok=False,
                           input="#include <cstdarg>\n" + source)
                self.assertEqual(json.loads(err)["code"], code)

    def test_graph(self):
        summary = json.loads(tool("opt", "--analyze", LOOP))["functions"]
        self.assertEqual(summary[0]["blocks"][2]["back_edges"], [1])
        self.assertEqual(summary[1]["calls"], ["sum"])

    def test_bad_input(self):
        original = json.loads(LOOP.read_text())
        for index, change in [(9, {"args": [8, 4]}), (11, {"imm": 42}),
                              (11, {"imm": 1}), (0, {"id": -2}), (20, {"args": [2]}),
                              (3, {"id": 999999999}), (13, {"args": [9, 6]})]:
            bad = copy.deepcopy(original)
            bad["functions"][0]["code"][index].update(change)
            err = tool("opt", "--json", input=json.dumps(bad), ok=False)
            self.assertEqual(json.loads(err)["code"], "E.ir.verify")
        for bad in ('{"a":1,"a":2}', '[] trailing', '"\\ud800"', '[' * 10000):
            self.assertIn("JSON", tool("opt", input=bad, ok=False))

    def test_vm_traps(self):
        module = json.loads(LOOP.read_text())
        code = module['functions'][0]['code']
        code[5] = {"op": "nop"}
        self.assertIn("uninitialized", tool("vm", input=json.dumps(module), ok=False))
        code[5] = {"op": "store", "args": [2, 1]}
        code[13] = {"op": "div", "id": 9, "type": "i32", "args": [8, 4]}
        self.assertIn("division by zero", tool("vm", input=json.dumps(module), ok=False))

    def test_external_constant_definitions(self):
        # Keep each TU independent. Only the namespace-scope non-volatile
        # const and the anonymous-namespace member have internal linkage.
        common = """
struct Format { int bits; };
struct Numbers {
    static const Format value;
    static const int widths[2];
};
constexpr int local = 1;
namespace {
struct Private { static const int id; };
constexpr int Private::id = 2;
}
"""
        left = common + """
constexpr Format Numbers::value{32};
constexpr int Numbers::widths[2] = {2, 3};
const volatile int shared = 4;
int object = 1;
constexpr int &binding = object;
const int *local_address() { return &local; }
const int *private_address() { return &Private::id; }
"""
        right = common + """
extern const volatile int shared;
extern int object;
extern int &binding;
const int *local_address();
const int *private_address();
int main() {
    if (local_address() == &local || private_address() == &Private::id ||
        &binding != &object) return 0;
    return Numbers::value.bits + Numbers::widths[1] + shared + binding + Private::id;
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            for target in ("vm", "x86_64-linux", "aarch64-darwin", "x86_64-windows-gnu",
                           "x86_64-windows-msvc"):
                flags = ("--target=" + target, "--emit-ir")
                files = [Path(tmp) / name for name in ("left.cfir", "right.cfir")]
                for src, path in zip((left, right), files):
                    tool("", *flags, "-", "-o", path, input=src)
                with self.subTest(target=target):
                    module = json.loads(files[0].read_text())
                    external = [d for d in module["data"] if not d.get("local")]
                    self.assertEqual(len(external), 5)
                    self.assertFalse(any(d.get("weak") for d in external))
                    for level in ("-O0", "-O2"):
                        linked = tool("", *flags, level, *files)
                        if target == "vm":
                            result = json.loads(tool("vm", "--json", "-", input=linked))
                            self.assertEqual(result["result"], 42)

    def test_language_linkage(self):
        source = """
namespace api {
extern "C" int input, output;
extern "C" const int level = 2;
extern "C" int get();
}
int api::get() { return api::input * api::level; }
extern "C" {
int output;
struct A { static int input; };
int A::input = 5;
}
"""
        for target in ("vm", "x86_64-linux", "x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                module = json.loads(tool("fe", "--target=" + target, "-", input=source))
                data = {d["name"]: d for d in module["data"]}
                self.assertNotIn("input", data)
                self.assertIn("output", data)
                self.assertFalse(data["level"].get("local", False))
                self.assertIn("get", {f["name"] for f in module["functions"]})
                if target.endswith("msvc"):
                    self.assertIn("?input@A@@2HA", data)

    def test_target_formats(self):
        source = """
#if __FLT_RADIX__ != 2 || __FLT_MANT_DIG__ != 24 || __DBL_MANT_DIG__ != 53 || __LDBL_MANT_DIG__ != 53
#error wrong floating point format
#endif
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__ || __ORDER_LITTLE_ENDIAN__ == __ORDER_BIG_ENDIAN__
#error wrong byte order
#endif
#include <bit>
#include <cfloat>
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(float) == __SIZEOF_FLOAT__ && sizeof(double) == __SIZEOF_DOUBLE__);
static_assert(sizeof(long double) == __SIZEOF_LONG_DOUBLE__);
static_assert(FLT_MIN_EXP == __FLT_MIN_EXP__ && FLT_MAX_EXP == __FLT_MAX_EXP__);
static_assert(DBL_MIN_EXP == __DBL_MIN_EXP__ && DBL_MAX_EXP == __DBL_MAX_EXP__);
static_assert(LDBL_MIN_EXP == __LDBL_MIN_EXP__ && LDBL_MAX_EXP == __LDBL_MAX_EXP__);
"""
        for item in json.loads(tool("", "--list-targets", "--json")):
            target = item["target"]
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    tool("", "--target=" + target, f"-std=c++{year}", "-fsyntax-only", "-", input=source)

    def test_windows_types(self):
        source = """
#include <sys/types.h>
#include <type_traits>
#include <sys/types.h>
static_assert(std::is_same_v<_off_t, long> && sizeof(_off_t) == 4);
static_assert(std::is_same_v<_ino_t, unsigned short>);
static_assert(std::is_same_v<_dev_t, unsigned int>);
#if !defined(_CRT_DECLARE_NONSTDC_NAMES) || _CRT_DECLARE_NONSTDC_NAMES
static_assert(std::is_same_v<ino_t, _ino_t> && std::is_same_v<dev_t, _dev_t>);
static_assert(std::is_same_v<off_t, _off_t> && std::is_same_v<ssize_t, ptrdiff_t>);
static_assert(sizeof(ssize_t) == sizeof(void*) && ssize_t(-1) < 0);
#else
using ino_t = void;
using dev_t = void;
using off_t = void;
using ssize_t = void;
#endif
"""
        hidden = """
#if __has_include(<sys/types.h>)
#error unexpected Windows extension
#endif
"""
        with tempfile.TemporaryDirectory() as tmp:
            sdk = Path(tmp) / "include/sys/types.h"
            sdk.parent.mkdir(parents=True)
            sdk.write_text("using sdk_type = int;\n")
            for item in json.loads(tool("", "--list-targets", "--json")):
                target = item["target"]
                args = ("--target=" + target, "-fsyntax-only")
                with self.subTest(target=target):
                    if "windows" not in target:
                        tool("", *args, "-", input=hidden)
                        continue
                    tool("", *args, "-nostdinc", "-", input=hidden)
                    tool("", *args, "--sysroot=" + tmp, "-",
                         input="#include <sys/types.h>\nsdk_type selected;\n")
                    for year in (20, 23, 26):
                        for flags in ([], ["-D_CRT_DECLARE_NONSTDC_NAMES=0"], ["-D_CRT_DECLARE_NONSTDC_NAMES=1"]):
                            tool("", *args, f"-std=c++{year}", *flags, "-", input=source)

    def test_c_header_linkage(self):
        # Some SDK headers include the C interfaces inside a C linkage block.
        # Each wrapper has to protect the C++ implementation on its first use.
        headers = ("complex ctype errno fenv float intrin inttypes limits locale math "
                   "setjmp signal stdarg stdatomic stdbit stdckdint stddef stdint "
                   "stdio stdlib string tgmath time uchar wchar wctype").split()
        for header in headers:
            with self.subTest(header=header):
                source = ('extern "C" {\n#include <' + header + '.h>\nint probe(void);\n}\n'
                          '#include <' + header + '.h>\nextern "C" int probe(void){return 42;}\n')
                tool("", "--target=x86_64-windows-msvc", "-std=c++26",
                     "-fsyntax-only", "-", input=source)
        # Nested linkage declarations must restore the outer linkage.
        bad = 'extern "C" {\n#include <string.h>\ntemplate<class T> int bad(T);\n}'
        for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc"):
            error = tool("", "--target=" + target, "-fsyntax-only", "-", input=bad, ok=False)
            self.assertIn("E.linkage.template", error)
            self.assertIn("-:3:", error)
        source = """
extern "C" {
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
int probe(const char *);
}
#include <cstring>
#include <type_traits>
extern "C" int probe(const char *s) { return int(strlen(s)); }
int value(int n) { return n; }
int value(const char *s) { return probe(s); }
int main() {
  char buf[12]{};
  const char *p = buf;
  static_assert(std::is_same_v<decltype(memchr(buf, '2', 2)), void *>);
  static_assert(std::is_same_v<decltype(std::memchr(p, '2', 2)), const void *>);
  if (snprintf(buf, sizeof buf, "%d", value(42)) != 2) return 1;
  if (value(p) != 2 || memchr(p, '2', 2) != p + 1) return 2;
  return atoi(buf);
}
"""
        for year in (20, 23, 26):
            result = tool("", "--run", "--json", f"-std=c++{year}", "-", input=source)
            self.assertEqual(json.loads(result)["result"], 42)


    def test_c_header_bindings(self):
        source = """
#include <cstdio>
#include <cctype>
#include <string>
int digit(int c) { return ::isdigit(c) && std::isdigit(c); }
int print(char *p) { return ::snprintf(p, 4, "%d", std::max(41, 42)); }
#include <stdio.h>
#include <ctype.h>
#include <algorithm>
int main() {
  char buf[4];
  std::string s(32, 'x');
  s.append(80, 'y');
  if (s.size() != 112 || s[32] != 'y' || print(buf) != 2 || !digit(buf[0])) return 1;
  if (digit('a') || std::snprintf(buf, 4, "%d", std::min(43, 42)) != 2) return 2;
  return buf[0] == '4' && buf[1] == '2' && !buf[2] ? 0 : 3;
}
"""
        for year in (20, 23, 26):
            for prefix in ("", "#include <algorithm>\n#include <stdio.h>\n#include <ctype.h>\n"):
                with self.subTest(year=year, prefix=prefix):
                    tool("", "--run", f"-std=c++{year}", "-", input=prefix + source)

    def test_c_library_names(self):
        source = """
#include <cmath>
#include <ctime>
#include <string>
#include <cstdlib>

int compare(const void *p, const void *q) {
  return *static_cast<const int *>(p) - *static_cast<const int *>(q);
}
namespace user {
int check() {
  struct tm t = {};
  ::timespec ts = {};
  ::time_t zero = 0;
  double x = ::round(1.5) + rint(2.25);
  if (x != 4 || ::sqrt(16.0) != std::sqrt(16.0)) return 1;
  if (::tolower('A') != 'a' || ::toupper('a') != 'A') return 2;
  if (sizeof(t) != sizeof(std::tm) || ::difftime(zero, ts.tv_sec)) return 3;
  int a[] = {3, 1, 2};
  ::qsort(a, 3, sizeof(int), compare);
  return a[0] == 1 && a[1] == 2 && a[2] == 3 ? 0 : 4;
}
}
#include <math.h>
#include <time.h>
#include <ctype.h>
#include <stdlib.h>
int main() { return user::check(); }
"""
        c_headers = "#include <time.h>\n#include <math.h>\n#include <stdlib.h>\n#include <ctype.h>\n"
        for year in (20, 23, 26):
            for prefix in ("", c_headers):
                with self.subTest(year=year, prefix=prefix):
                    tool("", "--run", f"-std=c++{year}", "-", input=prefix + source)

    def test_windows_abis(self):
        for triple, canonical in (("x86_64-windows-gnu", "x86_64-windows-gnu"),
                                  ("x86_64-w64-mingw32", "x86_64-windows-gnu"),
                                  ("x86_64-w64-windows-gnu", "x86_64-windows-gnu"),
                                  ("x86_64-pc-windows-gnu", "x86_64-windows-gnu"),
                                  ("x86_64-pc-windows-msvc", "x86_64-windows-msvc")):
            for year in (20, 23, 26):
                with self.subTest(triple=triple, year=year):
                    source = """
#if !defined(_WIN32) || !defined(_WIN64) || defined(__LP64__)
#error wrong platform
#endif
static_assert(sizeof(long) == 4 && sizeof(void*) == 8 && sizeof(wchar_t) == 2);
static_assert(sizeof(long double) == __SIZEOF_LONG_DOUBLE__);
"""
                    if canonical.endswith("msvc"):
                        source += """
#if !defined(__CFCPP_MSVC_ABI__) || defined(__MINGW32__) || defined(__MINGW64__) || defined(_MSC_VER)
#error wrong ABI
#endif
static_assert(_M_X64 == 100 && _M_AMD64 == 100 && _MSVC_LANG == __cplusplus);
static_assert(sizeof(long double) == 8 && alignof(long double) == 8);
"""
                    else:
                        source += """
#if defined(__CFCPP_MSVC_ABI__) || !defined(__MINGW32__) || !defined(__MINGW64__) || defined(_M_X64)
#error wrong ABI
#endif
static_assert(sizeof(long double) == 16);
"""
                    module = json.loads(tool("fe", "--target=" + triple, f"-std=c++{year}", "-",
                                             input=source + "int f(int x){return x;}"))
                    self.assertEqual(module["target"], canonical)
                    self.assertEqual(module["functions"][0]["name"],
                                     "?f@@YAHH@Z" if canonical.endswith("msvc") else "_Z1fi")

    def test_microsoft_rtti_replay(self):
        # Force native SDK lowering even on non-Windows test hosts.
        # Replay must resolve the CRT descriptors inside the guest image.
        source = """
#include <typeinfo>
struct V { virtual int val() { return 20; } };
struct X : virtual V { int n = 22; };
struct L : X {};
struct R : X {};
struct D : L, R {};
struct A { virtual ~A() {} };
struct B : A {};
struct P : B {};
struct Q : B {};
struct Side { virtual ~Side() {} };
struct Both : P, Q, private Side {};
int main() {
  auto &info = typeid(int);
  if (typeid(info) != typeid(std::type_info)) return 1;
  D d;
  V *v = &d;
  L *l = &d;
  R *r = &d;
  if (dynamic_cast<X *>(v) || dynamic_cast<L *>(v) != l ||
      dynamic_cast<R *>(l) != r || dynamic_cast<D *>(v) != &d) return 2;
  if (typeid(*r) != typeid(D) || dynamic_cast<void *>(v) != &d) return 3;
  Both obj;
  P *p = &obj;
  Q *q = &obj;
  A *a = p;
  A *b = q;
  if (dynamic_cast<B *>(a) != p || dynamic_cast<B *>(b) != q ||
      dynamic_cast<Q *>(a) != q || dynamic_cast<P *>(b) != p) return 4;
  if (dynamic_cast<Side *>(a)) return 5;
  try { (void)dynamic_cast<Side &>(*a); }
  catch (const std::bad_cast &) { return v->val() + dynamic_cast<R *>(v)->n; }
  return 6;
}
"""
        with tempfile.TemporaryDirectory() as sdk:
            flags = ("--target=x86_64-windows-msvc", "--sysroot=" + sdk, "-")
            module = tool("fe", *flags, input=source)
            self.assertIn("??_7type_info@@6B@", module)
            self.assertIn("__RTDynamicCast", module)
            for level in ("-O0", "-O2"):
                self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
            missing = tool("fe", *flags, input='extern "C" int other(); int main(){return other();}')
            self.assertIn("E.vm.unresolved", tool("vm", "-", input=missing, ok=False))

    def test_microsoft_records(self):
        source = """
struct Word { float n; };
struct Wide { int x, y, z; };
struct Base { virtual Word get(Word) const = 0; };
struct Item : Base { Word get(Word w) const override { return w; } };
Word flip(Word value) { return value; }
Wide pass(Wide value) { return value; }
struct Box { int n; Box(int); }; Box::Box(int k) : n(k) {}
Box box(Box value) { return value; }
int main() { Item obj; return int(obj.get({42.0f}).n); }
"""
        module = json.loads(tool("fe", "--target=x86_64-windows-msvc", "-", input=source))
        signatures = {f["name"]: (f["return"], f["params"]) for f in module["functions"]
                      if f["name"].startswith("?")}
        self.assertEqual(signatures, {
            "?get@Item@@UEBA?AUWord@@U2@@Z": ("ptr", ["ptr", "ptr", "u32"]),
            "?flip@@YA?AUWord@@U1@@Z": ("u32", ["u32"]),
            "?pass@@YA?AUWide@@U1@@Z": ("ptr", ["ptr", "ptr"]),
            "??0Box@@QEAA@H@Z": ("ptr", ["ptr", "i32"]),
            "?box@@YA?AUBox@@U1@@Z": ("ptr", ["ptr", "u32"]),
        })
        for level in ("-O0", "-O2"):
            result = tool("vm", level, input=json.dumps(module))
            self.assertEqual(json.loads(result)["result"], 42)

    def test_microsoft_explicit_object(self):
        # An explicit object is the first ordinary parameter for lowering.
        # The decorated type has its own _V slot in the back-reference table.
        src = ROOT / "tests/abi/msvc_explicit.cpp"
        target = "--target=x86_64-windows-msvc"
        for year in (23, 26):
            with self.subTest(year=year):
                flags = (target, f"-std=c++{year}")
                m = json.loads(tool("fe", *flags, "-DPROVIDER", src))
                signatures = {f["name"]: (f["return"], f["params"]) for f in m["functions"]
                              if f["name"].startswith("?")}
                self.assertEqual(signatures, {
                    "?read@Counter@objects@@SAH_VAEBU12@H@Z": ("i32", ["ptr", "i32"]),
                    "?edit@Counter@objects@@SAH_VAEAU12@H@Z": ("i32", ["ptr", "i32"]),
                    "?take@Counter@objects@@SAH_V$$QEAU12@@Z": ("i32", ["ptr"]),
                    "?copy@Counter@objects@@SAH_VU12@U12@1@Z": ("i32", ["u32"] * 3),
                    "?refs@Counter@objects@@SAH_VAEBU12@AEBU12@1@Z": ("i32", ["ptr"] * 3),
                    "??RCounter@objects@@SAH_VU01@H@Z": ("i32", ["u32", "i32"]),
                    "??ACounter@objects@@SAH_VAEBU01@H@Z": ("i32", ["ptr", "i32"]),
                    "??BCounter@objects@@SAH_VU01@@Z": ("i32", ["u32"]),
                    "?small@Counter@objects@@SA?AUPair@2@_VU12@U32@@Z": ("u64", ["u32", "u64"]),
                    "?large@Counter@objects@@SA?AUWide@2@_VAEBU12@U32@@Z": ("ptr", ["ptr"] * 3),
                    "??$total@UCounter@objects@@@Counter@objects@@SAH_VAEAU01@AEAU01@1@Z":
                        ("i32", ["ptr"] * 3),
                })
                data = {d["name"] for d in m["data"] if d["name"].startswith("?")}
                self.assertEqual(data, {"?reader@objects@@3P6AHAEBUCounter@1@H@ZEA",
                                        "?mover@objects@@3P6AH$$QEAUCounter@1@@_EEA"})
                client = json.loads(tool("fe", *flags, src))
                self.assertTrue(data | signatures.keys() <= {i.get("symbol") for f in client["functions"]
                                                             for i in f["code"]})

    def test_microsoft_method_pointers(self):
        # A single-inheritance member function pointer fits in a register.
        # Multiple inheritance adds an adjustment and a hidden result.
        src = ROOT / "tests/abi/msvc_methods.cpp"
        target = "--target=x86_64-windows-msvc"
        for year in (20, 23, 26):
            with self.subTest(year=year):
                flags = (target, f"-std=c++{year}")
                m = json.loads(tool("fe", *flags, "-DPROVIDER", src))
                signatures = {f["name"]: (f["return"], f["params"]) for f in m["functions"]}
                self.assertEqual(signatures["?choose@methods@@YAP8Left@1@EBAHH@ZP821@EBAHH@Z0@Z"],
                                 ("u64", ["u64", "u64"]))
                self.assertEqual(signatures["?extend@methods@@YAP8Both@1@EBAHH@ZP8Right@1@EBAHH@_E@Z"],
                                 ("ptr", ["ptr", "u64"]))
                self.assertEqual(signatures["?select@Picker@methods@@QEBAP8Both@2@EBAHH@ZP832@EBAHH@Z0@Z"],
                                 ("ptr", ["ptr"] * 4))
                self.assertEqual(signatures["?edit@methods@@YAHAEAULeft@1@P821@EGAAHH@ZH@Z"],
                                 ("i32", ["ptr", "u64", "i32"]))
                data = {d["name"] for d in m["data"]}
                self.assertIn("?global@methods@@3P8Left@1@EBAHH@ZEQ21@", data)
                self.assertIn("?adjusted@methods@@3P8Both@1@EBAHH@ZEQ21@", data)
                client = json.loads(tool("fe", *flags, src))
                self.assertTrue(data.issubset({i.get("symbol") for f in client["functions"]
                                              for i in f["code"] if i["op"] == "addr"}))

        head = """
struct A { int x; };
struct B { int y; };
struct C : A, B {};
using P = void (A::*)();
using Q = void (C::*)();
"""
        for src, dst in (("P", "Q"), ("Q", "P")):
            source = head + f"{dst} f({src} p) {{ return reinterpret_cast<{dst}>(p); }}"
            error = tool("fe", target, "-", input=source, ok=False)
            self.assertIn("E.cast.reinterpret", error)
            tool("fe", "--target=x86_64-windows-gnu", "-", input=source)

    def test_microsoft_data_member_pointers(self):
        src = ROOT / "tests/abi/msvc_fields.cpp"
        target = "--target=x86_64-windows-msvc"
        for year in (20, 23, 26):
            with self.subTest(year=year):
                flags = (target, f"-std=c++{year}")
                m = json.loads(tool("fe", *flags, "-DPROVIDER", src))
                signatures = {f["name"]: (f["return"], f["params"]) for f in m["functions"]}
                self.assertEqual(signatures["?adjust@fields@@YAPEQBoth@1@HPEQRight@1@H@Z"],
                                 ("i32", ["i32"]))
                self.assertEqual(signatures["?select@fields@@YAPEQBoth@1@HPEQ21@H0@Z"],
                                 ("i32", ["i32", "i32"]))
                self.assertEqual(signatures["?equal@fields@@YA_NAEBQEQBoth@1@H0@Z"],
                                 ("bool", ["ptr", "ptr"]))
                self.assertEqual(signatures["?wrap@fields@@YA?AUWrapper@1@PEQBoth@1@H@Z"],
                                 ("u32", ["i32"]))
                data = {d["name"]: d["bytes"] for d in m["data"]}
                self.assertEqual(data["?first@fields@@3PEQLeft@1@HEQ21@"], "00000000")
                self.assertEqual(data["?second@fields@@3PEQBoth@1@HEQ21@"], "08000000")
                self.assertEqual(data["?empty@fields@@3PEQBoth@1@HEQ21@"], "ffffffff")
                self.assertEqual(data["?view@fields@@3PERLeft@1@HER21@"], "04000000")
                self.assertEqual(data["?table@fields@@3UTable@1@A"],
                                 "01000000000000000c00000008000000ffffffff02000000")
                client = json.loads(tool("fe", *flags, src))
                self.assertTrue(data.keys() <= {i.get("symbol") for f in client["functions"]
                                                for i in f["code"] if i["op"] == "addr"})

    def test_microsoft_zero_member_pointers(self):
        source = """
struct Item { int value; };
struct Slot { int count; int Item::*p; };
struct Table { Slot entries[8193]; Table() = default; };
int main() {
  Table t{};
  if (t.entries[0].p || t.entries[8192].p || t.entries[4096].count)
    return 1;
  return 42;
}
"""
        module = tool("fe", "--target=x86_64-windows-msvc", "-", input=source)
        main = next(f for f in json.loads(module)["functions"] if f["name"] == "main")
        # The IR must not contain an unrolled store for each element.
        self.assertLess(len(main["code"]), 300)
        for level in ("-O0", "-O2"):
            result = tool("vm", level, input=module)
            self.assertEqual(json.loads(result)["result"], 42)

    def test_microsoft_templates(self):
        # These are the 22 functions in the x64 cl /DPROVIDER object.
        # Check both directions even on hosts without the SDK linker.
        source = ROOT / "tests/abi/msvc_templates.cpp"
        names = {
            "?adjust@?$Box@H$01@family@@QEBAHH@Z",
            "?shift@?$Box@H$01@family@@SAHH@Z",
            "??$echo@H@family@@YAHH@Z",
            "??$echo@UPair@family@@@family@@YA?AUPair@0@U10@@Z",
            "??$echo@U?$Box@H$01@family@@@family@@YA?AU?$Box@H$01@0@U10@@Z",
            "??$pick@H@family@@YAHH@Z",
            "??$pick@H@family@@YAHPEAH@Z",
            "??$combine@UPair@family@@U12@@family@@YAHAEBUPair@0@0@Z",
            "??$add@$0A@@family@@YAHH@Z",
            "??$add@$0?CK@@family@@YAHH@Z",
            "??$add@$0CK@@family@@YAHH@Z",
            "??$number@$MH0CK@@family@@YAHXZ",
            "??$number@$MI0CK@@family@@YAHXZ",
            "??$bias@$0CK@@family@@YAHXZ",
            "??$arity@$$V@family@@YAHXZ",
            "??$arity@HUPair@family@@U?$Box@H$01@2@@family@@YAHXZ",
            "??$count@$S@family@@YAHXZ",
            "??$count@$00$01@family@@YAHXZ",
            "??$bytes@$$CBH@family@@YAHXZ",
            "??$bytes@$$BY02H@family@@YAHXZ",
            "?wrap@family@@YA?AU?$Box@U?$Box@H$01@family@@$0BA@@1@U?$Box@H$01@1@@Z",
            "?twice@family@@YAHU?$Box@H$01@1@0@Z",
        }
        for year in (20, 23, 26):
            with self.subTest(year=year):
                flags = ("--target=x86_64-windows-msvc", f"-std=c++{year}")
                definitions = json.loads(tool("fe", *flags, "-DPROVIDER", source))
                exports = {f["name"] for f in definitions["functions"]
                           if f["name"].startswith(("?", "_Z"))}
                self.assertEqual(exports, names)
                counter = "?calls@?$Box@H$01@family@@2HA"
                self.assertIn(counter, {d["name"] for d in definitions["data"]})
                client = json.loads(tool("fe", *flags, source))
                self.assertNotIn(counter, {d["name"] for d in client["data"]})
                self.assertIn(counter, {i.get("symbol") for f in client["functions"]
                                        for i in f["code"] if i["op"] == "addr"})
                calls = {i["symbol"] for f in client["functions"] if f["name"] == "main"
                         for i in f["code"] if i["op"] == "call"
                         and i.get("symbol", "").startswith(("?", "_Z"))}
                self.assertEqual(calls, names)

    def test_microsoft_deduced_results(self):
        source = """
int n;
auto inc(int x) { return x + 1; }
const auto &ref() { return n; }
auto typed(int x) -> int { return x; }
template<class T> auto by(T value) { return value; }
template<class T> decltype(auto) id(T &value) { return value; }
template<class T> struct Holder {
  T x;
  auto get() const { return x; }
  template<class U> auto call(U n) const { return n + x; }
};
int main() {
  Holder<int> h{10};
  return inc(h.get()) + by(10) + id(n) + h.call(11);
}
"""
        module = tool("fe", "--target=x86_64-windows-msvc", "-", input=source)
        names = {f["name"] for f in json.loads(module)["functions"]
                 if f["name"].startswith(("?", "_Z"))}
        self.assertEqual(names, {
            "?inc@@YA@H@Z", "?ref@@YA@XZ", "?typed@@YAHH@Z",
            "?get@?$Holder@H@@QEBA@XZ", "??$by@H@@YA?A_PH@Z",
            "??$id@H@@YA?A_TAEAH@Z", "??$call@H@?$Holder@H@@QEBA?A_PH@Z",
        })
        for level in ("-O0", "-O2"):
            self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)

    def test_microsoft_parameter_cleanup(self):
        source = """template<class T> struct Token {
  ~Token() { static_assert(sizeof(T) == 0); }
};
"""
        for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target, "-std=c++20", "-fsyntax-only", "-")
            with self.subTest(target=target):
                # Taking a reference, declaring the function and defining
                # an unused overload do not need a callee-owned object.
                tool("", *flags, input=source + """
void accept(Token<int>);
void ref(Token<int>&) {}
void ptr(Token<int>*) {}
template<class T> void unused(Token<T>) {}
""")
                definition = source + "void accept(Token<int>) {}"
                if target == "x86_64-windows-msvc":
                    error = tool("", *flags, input=definition, ok=False)
                    self.assertIn("E.static_assert", error)
                    self.assertIn("~Token", error)
                    deleted = "struct Data { ~Data() = delete; }; void take(Data) {}"
                    self.assertIn("E.dtor.deleted", tool("", *flags, input=deleted, ok=False))
                else:
                    tool("", *flags, input=definition)

        # [expr.call] The caller determines access even though the
        # Microsoft x64 callee is responsible for emitting the cleanup.
        private = """template<class T> struct Lock {
  friend void pass();
private:
  ~Lock() {}
};
void take(Lock<int>) {}
void pass() { take(Lock<int>{}); }
"""
        flags = ("--target=x86_64-windows-msvc", "-fsyntax-only", "-")
        tool("", *flags, input=private)
        error = tool("", *flags, input=private + "void bad() { take(Lock<int>{}); }", ok=False)
        self.assertIn("E.member.access", error)

    def test_windows_ucrt_string_duplication(self):
        headers = "#include <cstring>\n#include <cwchar>\n"
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for year in (20, 23, 26):
                flags = (f"--target={target}", f"-std=c++{year}", "-fsyntax-only", "-")
                with self.subTest(target=target, year=year):
                    names = 'void f(){ _strdup(""); _wcsdup(L""); }'
                    aliases = 'void g(){ strdup(""); wcsdup(L""); }'
                    tool("", *flags, input=headers + names + aliases)
                    strict = "#define _CRT_DECLARE_NONSTDC_NAMES 0\n" + headers
                    tool("", *flags, input=strict + names)
                    for expr in ('wcsdup(L"")', 'strdup("")', 'std::strdup("")'):
                        text = strict + "void f(){ " + expr + "; }"
                        if year == 26 and not expr.startswith("wcsdup"):
                            tool("", *flags, input=text)
                        else:
                            self.assertIn("E.lookup", tool("", *flags, input=text, ok=False))
        for target in ("vm", "x86_64-linux", "aarch64-darwin",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            extra = ("-ffreestanding",) if "windows" in target else ()
            for expr in ('_strdup("")', '_wcsdup(L"")'):
                flags = (f"--target={target}", "-std=c++20", *extra, "-fsyntax-only", "-")
                error = tool("", *flags, input=headers + "void f(){ " + expr + "; }", ok=False)
                self.assertIn("E.lookup.name", error)

    def test_windows_ucrt_environment(self):
        narrow = 'int f(){return _putenv_s("VAR", "x");}'
        wide = 'int g(){return _wputenv_s(L"VAR", L"y");}'
        tables = "char ***a() {return &_environ;} wchar_t ***b() {return &_wenviron;}"
        arguments = ("int *n(){return &__argc;} char ***v(){return &__argv;}"
                     "wchar_t ***w(){return &__wargv;}")
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = (f"--target={target}", "-fsyntax-only", "-")
            for header in ("cstdlib", "stdlib.h", "cwchar", "wchar.h"):
                text = f"#include <{header}>\n" + wide
                if header in ("cstdlib", "stdlib.h"):
                    text += narrow + tables
                with self.subTest(target=target, header=header):
                    tool("", *flags, input=text)
                    wrong = 'extern "C" long _wputenv_s(const wchar_t *, const wchar_t *);'
                    self.assertIn("E.sema", tool("", *flags, input=text + wrong, ok=False))
            for header in ("cstdlib", "stdlib.h"):
                text = f"#include <{header}>\n"
                access = "char ***a(){return __p__environ();} wchar_t ***b(){return __p__wenviron();}"
                best = "-D_CRT_BEST_PRACTICES_USAGE"
                tool("", *flags, best, input=text + access + arguments)
                direct = "#ifdef __argv\n#error unexpected macro\n#endif\n"
                tool("", *flags, "-D_CRT_DECLARE_GLOBAL_VARIABLES_DIRECTLY",
                     input=text + direct + arguments)
                wrong = 'extern "C" long *__p___argc();'
                self.assertIn("E.sema", tool("", *flags, input=text + wrong, ok=False))
                self.assertIn("E.lookup.name", tool("", *flags, best, input=text + tables, ok=False))
                tool("", *flags, best, "-D_CRT_V12_LEGACY_FUNCTIONALITY", input=text + tables)
                legacy = text + "char ***p(){return &environ;}"
                for year in (20, 23, 26):
                    opts = (*flags, f"-std=c++{year}")
                    tool("", *opts, input=legacy)
                    tool("", *opts, "-D_CRT_DECLARE_NONSTDC_NAMES=1", input=legacy)
                    strict = tool("", *opts, "-D_CRT_DECLARE_NONSTDC_NAMES=0", input=legacy, ok=False)
                    self.assertIn("E.lookup.name", strict)
        headers = "#include <cstdlib>\n#include <cstring>\n#include <cwchar>\n"
        for target in ("vm", "x86_64-linux", "aarch64-darwin",
                       "x86_64-windows-gnu", "x86_64-windows-msvc"):
            extra = ("-ffreestanding",) if "windows" in target else ()
            flags = (f"--target={target}", "-std=c++20", *extra, "-fsyntax-only", "-")
            for source in (narrow, wide, tables, 'int h(){return _wgetenv(L"a") != nullptr;}'):
                self.assertIn("E.lookup.name", tool("", *flags, input=headers + source, ok=False))

    def test_windows_ucrt_string_compare(self):
        narrow = "int f(){return _stricmp(\"a\", \"A\") + _strnicmp(\"ab\", \"AC\", 1);}"
        wide = "int g(){return _wcsicmp(L\"a\", L\"A\") + _wcsnicmp(L\"ab\", L\"AC\", 1);}"
        for header in ("cstring", "string.h", "cwchar", "wchar.h"):
            text = f"#include <{header}>\n" + wide
            if header in ("cstring", "string.h"):
                text += narrow
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                with self.subTest(header=header, target=target):
                    flags = ("--target=" + target, "-fsyntax-only")
                    tool("", *flags, "-", input=text)
                    bad = 'extern "C" long _wcsicmp(const wchar_t *, const wchar_t *);'
                    error = tool("", *flags, "-", input=text + "\n" + bad, ok=False)
                    self.assertIn("E.sema", error)
                    self.assertIn("conflicting declaration of '_wcsicmp'", error)
                    other = text + "\nnamespace other { " + bad + " }"
                    error = tool("", *flags, "-", input=other, ok=False)
                    self.assertIn("E.linkage.conflict", error)
            for target in ("vm", "x86_64-linux", "aarch64-darwin"):
                with self.subTest(header=header, target=target):
                    error = tool("", "--target=" + target, "-fsyntax-only", "-",
                                 input=text, ok=False)
                    self.assertIn("E.lookup.name", error)

    def test_windows_service_headers(self):
        source = ROOT / "tests/abi/windows_services.cpp"
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target, "-fsyntax-only")
            for order in ((), ("-DLIBRARY_FIRST",)):
                with self.subTest(target=target, order=order):
                    tool("", *flags, *order, source)
            for header, conflict in (
                ("chrono", "int QueryPerformanceFrequency(long long *);"),
                ("chrono", "void GetSystemTimePreciseAsFileTime(void *);"),
                ("chrono", "unsigned long GetDynamicTimeZoneInformation(void *);"),
                ("atomic", "int WaitOnAddress(void *, void *, decltype(sizeof(0)), unsigned long);"),
                ("filesystem", "unsigned GetFullPathNameW(const wchar_t *, unsigned, wchar_t *, wchar_t **);"),
            ):
                with self.subTest(target=target, conflict=conflict):
                    text = f'#include <{header}>\nextern "C" {conflict}'
                    error = tool("", *flags, "-", input=text, ok=False)
                    self.assertIn("E.linkage.conflict", error)

    def test_windows_deprecated(self):
        sources = ("""
#define OLD __declspec(deprecated("old " "declaration"))
__declspec(deprecated) int adjust(int);
int adjust(int x) { return x + 1; }
OLD typedef int value_type;
OLD value_type base = 36;
__declspec(deprecated(L"text")) int extra = 1;
enum __declspec(deprecated) Flag { off, on };
struct OLD Reader {
  OLD int n;
  OLD Reader(int v) : n(v) {}
  OLD int get() const { return n; }
};
template<class T> struct OLD Box {
  OLD typedef T Type;
  Type value;
};
template<class T> __declspec(deprecated(u8"old")) T read(Box<T> b) {
  return b.value;
}
__declspec(noinline deprecated) int plus(int i) { return i + on; }
int main() {
  Reader r(base + extra);
  Box<int> b{r.get() + 3};
  return plus(adjust(read(b)));
}
""", """
struct Reader {
  __declspec(deprecated) Reader();
  __declspec(deprecated) ~Reader();
  __declspec(deprecated) operator int() const;
};
__declspec(deprecated) Reader::Reader() {}
__declspec(deprecated) Reader::~Reader() {}
__declspec(deprecated) Reader::operator int() const { return 42; }
int main() { return Reader{}; }
""", """
template<int N> struct __declspec(align(N) deprecated) Block {
  int n;
};
static_assert(alignof(Block<32>) == 32);
template<typename T> struct __declspec(deprecated("item")) Item;
template<typename T> struct Item { T data; };
template<typename T> struct __declspec(deprecated("pointers")) Item<T *> { T *data; };
int main() {
  Block<16> b{42};
  Item<int *> i{&b.n};
  return *i.data;
}
""")
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            arg = "--target=" + target
            for year in (20, 23, 26):
                for index, source in enumerate(sources):
                    with self.subTest(target=target, year=year, index=index):
                        module = tool("fe", arg, f"-std=c++{year}", "-", input=source)
                        for level in ("-O0", "-O2"):
                            result = json.loads(tool("vm", level, input=module))
                            self.assertEqual(result["result"], 42)
            for source in (
                '__declspec(deprecated()) int n;',
                '__declspec(deprecated(3)) int n;',
                '__declspec(deprecated("a","b")) int n;',
                '__declspec(deprecated("bad"_t)) int n;',
                'template<class T> struct __declspec(deprecated()) X {};',
                'template<class T> __declspec(deprecated(4)) T call(T i){return i;}',
                '__declspec(deprecated("old" "x"_t)) int i;',
                '__declspec(deprecated(L"wide" u8"narrow")) int k;',
                'enum __declspec(unknown) X {a};',
            ):
                with self.subTest(target=target, source=source):
                    error = tool("", arg, "-fsyntax-only", "-", input=source, ok=False)
                    self.assertIn("E.windows.declspec", error)
        for target in ("vm", "x86_64-linux", "aarch64-windows"):
            tool("", "--target=" + target, "-fsyntax-only", "-",
                 input="__declspec(deprecated) int f();", ok=False)

    def test_windows_uuid(self):
        guid = "76543210-ba98-fedc-1234-56789abcdef0"
        declarations = """
struct _GUID {
  unsigned long Data1;
  unsigned short Data2, Data3;
  unsigned char Data4[8];
};
struct __declspec(uuid("76543210-ba98-fedc-1234-56789abcdef0")) I;
struct __declspec(uuid("{76543210-BA98-FEDC-1234-56789ABCDEF0}")) I { int n; };
struct __declspec(uuid("01234567-0123-4567-89ab-cdef01234567")) J {};
typedef __declspec(uuid("01234567-0123-4567-89ab-cdef01234567")) int Number;
typedef struct __declspec(uuid("76543210-ba98-fedc-1234-56789abcdef0")) {} Anon;
enum class __declspec(uuid("31415926-0123-4567-89ab-cdef01234567")) E : unsigned;
enum class E : unsigned { x };
struct Other {};
struct Derived : I {};
template<class...> struct Box {};
"""
        program = declarations + """
template<class T> const _GUID *query(T **p) { return &__uuidof(**p); }
static_assert(__uuidof(Box<J, J>).Data1 == 0x01234567);
static_assert(__uuidof(Box<Box<I>, Other>).Data2 == 0xba98);
static_assert(__uuidof(Anon).Data1 == 0x76543210);
static_assert(__uuidof(E::x).Data1 == 0x31415926);
static_assert(__uuidof(Box<E, int>).Data1 == 0x31415926);
static_assert(__uuidof(1 - 1).Data4[3] == 0);
int main() {
  I *p = nullptr;
  if (query(&p) != &_uuidof(const I*) || __uuidof(I&).Data4[4] != 0x9a) return 1;
  return __uuidof(I[4]).Data3 == 0xfedc ? 42 : 2;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target, "-fms-extensions")
            for year in (20, 23, 26):
                ir = json.loads(tool("fe", *flags, f"-std=c++{year}", "-", input=program))
                symbols = [d["name"] for d in ir["data"]]
                self.assertEqual(symbols.count("_GUID_" + guid.replace("-", "_")), 1)
                for opt in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", opt, input=json.dumps(ir)))["result"], 42)
            bad = ("__uuidof(int)", "__uuidof(1)", "__uuidof(Other)", "__uuidof(Derived)",
                   "__uuidof(I **)", "__uuidof(Box<I, J>)", "__uuidof(Number)", "__uuidof(Box<E, I>)")
            for expr in bad:
                msg = tool("", *flags, "-fsyntax-only", "-",
                           input=declarations + "auto &v = " + expr + ";", ok=False)
                self.assertIn("E.windows.uuid", msg, expr)
            for value in ("", guid[:-1], guid.replace("-", ""), guid + "0",
                          guid.replace("b", "x"), "{" + guid, "0" + guid[1:]):
                msg = tool("", *flags, "-fsyntax-only", "-", ok=False,
                           input=declarations + f'struct __declspec(uuid("{value}")) I;')
                self.assertIn("E.windows.uuid", msg, value)
            for decl in ('typedef __declspec(uuid("bad")) int A;',
                         f'enum class __declspec(uuid("{guid}")) E : unsigned;'):
                msg = tool("", *flags, "-fsyntax-only", "-", ok=False, input=declarations + decl)
                self.assertIn("E.windows.uuid", msg, decl)
            msg = tool("", flags[0], "-fsyntax-only", "-", input=declarations, ok=False)
            self.assertIn("E.windows.declspec", msg)

    def test_windows_uuid_module(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            interface = root / "I.cppm"
            interface.write_text('export module I;\n'
                                 'export struct __declspec(uuid("12345678-1111-2222-3333-444455556666")) S {};\n'
                                 'export enum class __declspec(uuid("98765432-1111-2222-3333-444455556666")) E { x };\n')
            flags = ("--target=x86_64-windows-msvc", "-fms-extensions")
            tool("", *flags, "--precompile", "--module-semantic-only", "I.cppm",
                 "-o", "I.cfmi", cwd=root)
            interface.unlink()
            src = ("import I;\nstruct _GUID { unsigned long x[4]; };\n"
                   "static_assert(__uuidof(S).x[0] == 0x12345678);\n"
                   "static_assert(__uuidof(E).x[0] == 0x98765432);\n")
            tool("", *flags, "--module-path=.", "-fsyntax-only", "-", input=src, cwd=root)
            data = (root / "I.cfmi").read_text()
            for prefix in ("12345678", "98765432"):
                self.assertIn(prefix + "-1111-2222-3333-444455556666", data)
                (root / "I.cfmi").write_text(data.replace(prefix + "-1111", "not-a-uuid"))
                msg = tool("", *flags, "--module-path=.", "-fsyntax-only", "-",
                           input=src, cwd=root, ok=False)
                self.assertIn("E.module.", msg)

    def test_windows_extensions(self):
        source = """
#include <type_traits>
#define CONV(name) __##name
#define SPELL(x) #x
static_assert(SPELL(__stdcall)[2] == 's');
static_assert(std::is_same_v<__int8, char>);
static_assert(std::is_same_v<signed __int8, signed char>);
static_assert(std::is_same_v<unsigned __int8, unsigned char>);
static_assert(std::is_same_v<_int16, short>);
static_assert(std::is_same_v<unsigned __int16, unsigned short>);
static_assert(std::is_same_v<signed __int32, int>);
static_assert(std::is_same_v<unsigned _int32, unsigned int>);
static_assert(std::is_same_v<__int64, long long>);
static_assert(std::is_same_v<unsigned __int64, unsigned long long>);
using Callback = int (CONV(stdcall) *)(__int32);
typedef int (__fastcall *Other)(int);
static_assert(std::is_same_v<Callback, Other>);
struct __declspec(align(32)) Block { __int64 value; };
static_assert(alignof(Block) == 32 && sizeof(Block) == 32);
__declspec(thread) unsigned __int64 base = 0x100000000ULL;
__declspec(noreturn noinline) void stop();
__inline int __cdecl add(int n) { return n + 2; }
template<class T> __forceinline T invoke(T (__stdcall *fn)(T), T x) {
  return fn(x);
}
int main() {
  _declspec(align(32)) Block b{40};
  const Block * __restrict p = &b;
  Callback fn = add;
  return invoke(fn, int(base - _int64(0x100000000LL) + p->value));
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    flags = ("--target=" + target, f"-std=c++{year}")
                    module = tool("fe", *flags, "-", input=source)
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
            text = tool("", "--target=" + target, "-E", "-", input="int __stdcall f(int);")
            self.assertIn("__stdcall", text)
            for bad, code in (
                ("int __vectorcall f(int, ...);", "E.windows.vectorcall"),
                ("__declspec(align(0)) int n;", "E.windows.declspec"),
                ("__declspec(thread) void f();", "E.decl.thread"),
                ("__declspec(noinline) int n;", "E.windows.declspec"),
                ("__declspec(noreturn) int n;", "E.attribute.noreturn"),
                ("__declspec(unknown) int n;", "E.windows.declspec"),
            ):
                error = tool("", "--target=" + target, "-fsyntax-only", "-", input=bad, ok=False)
                self.assertIn(code, error)
        for target in ("vm", "x86_64-linux", "aarch64-windows"):
            for code in ("__int64 x;", "int __stdcall f(int);", "__declspec(thread) int n;"):
                tool("", "--target=" + target, "-fsyntax-only", "-", input=code, ok=False)

    def test_windows_vectorcall(self):
        source = """
#include <type_traits>
#define CALL(name) __##name
using Callback = int (CALL(vectorcall) *)(int);
using Ordinary = int (*)(int);
typedef int _vectorcall Function(int);
int __vectorcall f(int);
int __vectorcall f(int x) { return x + 1; }
int __vectorcall exact(int x) noexcept { return x + 2; }
static_assert(std::is_same_v<Function*, Callback>);
static_assert(std::is_same_v<decltype(&f), Callback>);
static_assert(!std::is_same_v<Ordinary, Callback>);
static_assert(!std::is_convertible_v<decltype(&exact), Ordinary>);
static_assert(std::is_convertible_v<decltype(&exact), Callback>);
template<class> struct Kind { static constexpr int n = 0; };
template<class R, class... Args> struct Kind<R (__vectorcall *)(Args...)> {
  static constexpr int n = 1;
};
static_assert(Kind<Callback>::n == 1 && Kind<Ordinary>::n == 0);
template<class T> int invoke(T (__vectorcall *fn)(T), T x) { return fn(x); }
struct Box {
  int n;
  int __vectorcall add(int, int, double, float, float, int) const;
};
int Box::add(int a, int b, double c, float d, float e, int f) const {
  return n+a+b+int(c+d+e)+f;
}
using Member = int (__vectorcall Box::*)(int, int, double, float, float, int) const;
static_assert(std::is_same_v<Member, decltype(&Box::add)>);
extern "C" double __vectorcall mixed(int a, int b, int c, double d,
                                    float e, double f, int g) {
  return a+b+c+d+e+f+g;
}
struct Large { int fields[8]; };
extern "C" int __vectorcall read(const Large& obj) { return obj.fields[0]; }
struct Map { template<class T> int __vectorcall apply(T); };
template<class U> int Map::apply(U x) { return x; }
struct First { virtual int key() { return 1; } int n = 2; };
struct Base {
  virtual Base * __vectorcall update(int,float,int,float,float,int) { return this; }
  int count = 0;
};
struct Derived : First, Base {
  Derived * __vectorcall update(int a,float b,int c,float d,float e,int f) override {
    count = n+a+int(b)+c+int(d+e)+f;
    return this;
  }
};
int call(Base& b) { return b.update(1,2,3,4,5,25)->count; }
int main() {
  Derived obj;
  Large data{{42}};
  if (call(obj) != 42 || Map{}.apply(read(data)) != 42)
    return 2;
  Member p = &Box::add;
  Box b{10};
  Callback fn = &exact;
  if (mixed(1, 2, 3, 4, 5, 6, 7) != 28 || (b.*p)(1,2,3,4,5,6) != 31)
    return 1;
  return invoke(&f, fn(39));
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    flags = ("--target=" + target, f"-std=c++{year}")
                    ir = tool("fe", *flags, "-", input=source)
                    functions = json.loads(ir)["functions"]
                    names = {f["name"] for f in functions if f.get("vectorcall")}
                    self.assertIn("mixed@@56", names)
                    self.assertIn("read@@8", names)
                    self.assertIn("?f@@YQHH@Z" if target.endswith("msvc") else "_Z1fi@@8", names)
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=ir))["result"], 42)
            if target.endswith("msvc"):
                overloaded = """
int use(int (__vectorcall *fn)(int)) { return fn(39); }
int use(int (*fn)(int)) { return fn(1); }
int __vectorcall f(int n) { return n+1; }
int g(int n) { return n+1; }
int main() { return use(f)+use(g); }
"""
                ir = tool("fe", "--target=" + target, "-", input=overloaded)
                self.assertEqual(json.loads(tool("vm", input=ir))["result"], 42)
            for bad in (
                "int f(int); int __vectorcall f(int);",
                "int __vectorcall f(int); int f(int);",
                "using P = int (__vectorcall *)(int, ...);",
                "int __vectorcall x;",
                "template<class T> int f(T); template<class T> int __vectorcall f(T);",
                "int f(int); int (__vectorcall *p)(int) = &f;",
                "int __vectorcall f(int) noexcept; int (*p)(int) = &f;",
                "struct B {virtual int __vectorcall f(int);}; struct D : B {int f(int) override;};",
                "struct A {int __vectorcall f(int);}; int (A::*p)(int) = &A::f;",
                "int __vectorcall main(){return 0;}",
                "template<class R> void f(R (__vectorcall *)(int)); int g(int); void h(){f(g);}",
            ):
                with self.subTest(target=target, bad=bad):
                    tool("", "--target=" + target, "-fsyntax-only", "-", input=bad, ok=False)
            sample = """
struct P { float x, y; };
struct Q { P pair; float third; };
float __vectorcall f(P p) { return p.x; }
Q __vectorcall combine(P p, float x, Q q) {
  return {{f(p) + q.pair.y, p.y + x}, q.third};
}
using Callback = Q (__vectorcall *)(P, float, Q);
Q invoke(Callback fn) { return fn({10, 2}, 3, {{11, 20}, 7}); }
int main() {
  Q q = invoke(combine);
  return int(q.pair.x + q.pair.y + q.third);
}
"""
            ir = tool("fe", "--target=" + target, "-", input=sample)
            functions = json.loads(ir)["functions"]
            aggregates = [f["hvas"] for f in functions if f.get("hvas")]
            self.assertIn([dict(param=0, count=2, element="f32")], aggregates)
            self.assertIn([dict(param=0, count=3, element="f32", result=True),
                           dict(param=1, count=2, element="f32"),
                           dict(param=3, count=3, element="f32")], aggregates)
            for level in ("-O0", "-O2"):
                self.assertEqual(json.loads(tool("vm", level, input=ir))["result"], 42)
            error = tool("fe", "--target=" + target, "-",
                         input="struct P{float x,y;};float __vectorcall f(P p,...);", ok=False)
            self.assertIn("E.windows.vectorcall", error)
        for target in ("vm", "x86_64-linux", "aarch64-windows"):
            tool("", "--target=" + target, "-fsyntax-only", "-",
                 input="int __vectorcall f(int);", ok=False)

    def test_windows_selectany(self):
        header = """
#if defined(_MSC_VER) || !defined(DECLSPEC_SELECTANY)
#error SDK selectany must work independently of the compiler version
#endif
struct Tag { unsigned a; unsigned b; };
extern "C" const Tag DECLSPEC_SELECTANY id = {17, 25};
__declspec(selectany) int counter;
extern __declspec(selectany) int state;
int state = 1;
int plain = 2;
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                flags = ("--target=" + target, "-fms-extensions")
                ir = json.loads(tool("", *flags, "--emit-ir", "-", input=header))
                weak = {d["name"] for d in ir["data"] if d.get("weak")}
                self.assertIn("id", weak)
                self.assertEqual(len(weak), 3)
                self.assertEqual(len(ir["data"]), 4)
                for code in ("__declspec(selectany) static int x = 1;",
                             "__declspec(selectany) const int x = 1;",
                             "__declspec(selectany) int f();",
                             "typedef __declspec(selectany) int T;",
                             "struct X { __declspec(selectany) int x; };",
                             "void f() { __declspec(selectany) static int x = 1; }",
                             "void f() { __declspec(selectany) int x = 1; }"):
                    err = tool("", *flags, "--json", "-fsyntax-only", "-",
                               input=code, ok=False)
                    self.assertEqual(json.loads(err)["code"], "E.windows.declspec", code)

    def test_windows_pointer_truncation(self):
        source = """
template<class To> To convert(void *p) { return To(p); }
int main() {
    int value = 0;
    void *p = &value;
    auto bits = reinterpret_cast<unsigned long long>(p);
    return (unsigned long)p == (unsigned long)bits &&
           convert<unsigned short>(p) == (unsigned short)bits &&
           reinterpret_cast<unsigned char>(p) == (unsigned char)bits &&
           (unsigned)nullptr == 0 ? 42 : 0;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                abi = "--target=" + target
                module = tool("fe", abi, "-fms-extensions", "-", input=source)
                for level in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
                for flags in ([], ["-fms-extensions", "-fno-ms-extensions"]):
                    for expr in ("(long)p", "int(p)", "reinterpret_cast<short>(p)",
                                 "(unsigned)nullptr"):
                        err = tool("", abi, *flags, "-fsyntax-only", "-", ok=False,
                                   input=f"int f(void *p) {{ return {expr}; }}")
                        self.assertIn("E.cast.reinterpret", err)
                for expr in ("p", "static_cast<int>(p)", "(float)p"):
                    tool("", abi, "-fms-extensions", "-fsyntax-only", "-", ok=False,
                         input=f"int f(void *p) {{ return {expr}; }}")

    def test_windows_assume(self):
        source = """
constexpr int test(int n) {
  __assume(++n > 0);
  return n;
}
static_assert(test(41) == 42);
constexpr int check(int n) {
  __assume(n == 42);
  return n;
}
static_assert(check(0) == 0);
struct X {
  int *count;
  explicit operator bool() { ++*count; return true; }
};
int main() {
  int calls = 0;
  __assume(X{&calls});
  if (calls)
    return 1;
  if (test(42) != 42)
    __assume(0);
  return check(test(42));
}
"""
        for profile in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + profile, "-std=c++20", "-fms-extensions")
            ir = tool("fe", *flags, "-", input=source)
            for level in ("-O0", "-O2"):
                self.assertEqual(json.loads(tool("vm", level, input=ir))["result"], 42)
            for operand in ("undeclared", "", "void()", "X{}"):
                invalid = "struct X {}; int main(){ __assume(" + operand + "); }"
                tool("", *flags, "-fsyntax-only", "-", input=invalid, ok=False)

    def test_windows_vendor_queries(self):
        source = """
#if !__has_builtin(__builtin_bit_cast) || !__has_builtin(__is_corresponding_member)
#error missing compiler type operations
#endif
struct A { int a, b; };
struct B { int n; float f; };
static_assert(__builtin_bit_cast(unsigned, 2.0f) == 0x40000000u);
static_assert(__is_pointer_interconvertible_with_class(A, &A::a));
static_assert(!__is_pointer_interconvertible_with_class(A, &A::b));
static_assert(__is_corresponding_member(A, B, &A::a, &B::n));
static_assert(!__is_corresponding_member(A, B, &A::b, &B::f));
static_assert(!__is_pointer_interconvertible_with_class(A, static_cast<int A::*>(nullptr)));
__declspec(restrict noalias) int *allocate();
__declspec(restrict) auto other() -> int *;
struct Hash { static int operator()(int x) { return x+2; } };
struct Table { static int operator[](int x) { return x*2; } };
int left_calls, right_calls;
int A::*left(bool valid) { ++left_calls; return valid ? &A::a : nullptr; }
int B::*right() { ++right_calls; return &B::n; }
int main() {
  int A::*p = &A::a;
  if (!__is_pointer_interconvertible_with_class(A, p) ||
      !__is_corresponding_member(A, B, p, &B::n))
    return 1;
  if (!__is_corresponding_member(A, B, left(true), right()) ||
      left_calls != 1 || right_calls != 1)
    return 2;
  if (__is_corresponding_member(A, B, left(false), right()) ||
      left_calls != 2 || right_calls != 2)
    return 3;
  if (__is_corresponding_member(A, B, left(true), &B::f) || left_calls != 3)
    return 4;
  return Hash{}(Table{}[20]);
}
"""
        for profile in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            abi = "--target=" + profile
            flags = (abi, "-std=c++20", "-fms-extensions")
            ir = tool("fe", *flags, "-", input=source)
            for level in ("-O0", "-O2"):
                self.assertEqual(json.loads(tool("vm", level, input=ir))["result"], 42)
            for invalid in ("__declspec(restrict) int n;", "__declspec(restrict) int *p;",
                            "__declspec(restrict) int f();", "__declspec(restrict) int &f();",
                            "__declspec(restrict) auto f() -> int;"):
                err = tool("", *flags, "-fsyntax-only", "-", input=invalid, ok=False)
                self.assertIn("E.windows.declspec", err)
            for invalid in ("__is_pointer_interconvertible_with_class(B, &A::a)",
                            "__is_corresponding_member(B, A, &A::a, &B::n)",
                            "__is_corresponding_member(A, A, &A::a, &B::n)"):
                err = tool("", *flags, "-fsyntax-only", "-", ok=False,
                           input="struct A{int a;}; struct B{int n;}; bool v=" + invalid + ";")
                self.assertIn("E.member.trait", err)
            for op in ("()", "[]"):
                code = "struct F { static int operator" + op + "(int); };"
                err = tool("", abi, "-std=c++20", "-fsyntax-only", "-", input=code, ok=False)
                self.assertIn("E.version", err)
                tool("", abi, "-std=c++23", "-fsyntax-only", "-", input=code)
            tool("", abi, "-std=c++20", "-fsyntax-only", "-",
                 input="__declspec(restrict) int *f();", ok=False)
        err = tool("", "--target=vm", "-std=c++20", "-fsyntax-only", "-",
                   input="auto x = __builtin_bit_cast(int, 'a');", ok=False)
        self.assertIn("E.bit_cast", err)

    def test_windows_noalias(self):
        source = """
template<class T> __declspec(noalias) T *identity(T *value) { return value; }
using Fn = int *(int *);
__declspec(noalias noinline) int *write(int *p) { *p = 42; return p; }
int *write(int *);
struct View {
  __declspec(noalias) int *read(int *p) const { return p; }
};
int main() {
  int n = 0;
  Fn *f = write;
  auto p = View{}.read(identity(&n));
  return f(p) == &n ? n : 1;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            abi = "--target=" + target
            with self.subTest(target=target):
                module = tool("fe", abi, "-fms-extensions", "-", input=source)
                for level in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
                for flags in ([], ["-fms-extensions", "-fno-ms-extensions"]):
                    error = tool("", abi, *flags, "-fsyntax-only", "-",
                                 input="__declspec(noalias) int f(int *);", ok=False)
                    self.assertIn("E.windows.declspec", error)
                for bad in ("__declspec(noalias) int x;",
                            "struct A { __declspec(noalias) int x; };",
                            "struct __declspec(noalias) A {};",
                            "void f() { __declspec(noalias) int n; }"):
                    error = tool("", abi, "-fms-extensions", "-fsyntax-only", "-",
                                 input=bad, ok=False)
                    self.assertIn("E.windows.declspec", error)

    def test_windows_sal_container_headers(self):
        # Windows SAL can be active before the first standard header.
        source = """
#define __range(low, high) ((low) + (high))
#include <vector>
#include <unordered_map>
#include <unordered_set>
static_assert(__range(1, 2) == 3);
int main() {
  int values[] = {4, 2};
  std::vector<int> v(values, values + 2);
  std::unordered_multiset<int> s(v.begin(), v.end());
  std::unordered_map<int, int> m;
  m[4] = 2;
  const auto &ref = m;
  auto a = s.equal_range(4);
  auto b = ref.equal_range(4);
  return a.first != a.second && b.first != b.second ? 10 * *a.first + b.first->second : 0;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            with self.subTest(target=target):
                module = tool("fe", "--target=" + target, "-fms-extensions", "-", input=source)
                for level in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)

    def test_windows_sdk_member_extensions(self):
        source = """
#include <cstddef>
#if !defined(_MSC_EXTENSIONS) || _MSC_EXTENSIONS != 1 || defined(_MSC_VER)
#error expected the extension switch without a different compiler identity
#endif
typedef __declspec(dllimport) int __stdcall Binary(int, int);
__declspec(dllexport) typedef int Number;
int add(Number a, int b) { return a + b; }
#include <vcruntime_new.h>
#include <new>
__declspec(allocator) void *reserve_bytes(size_t);
using Reserve = void *(size_t);
static_assert(sizeof(std::align_val_t) == sizeof(size_t));
static_assert(sizeof(static_cast<Reserve *>(&reserve_bytes)) == sizeof(void *));
struct Payload { int size; double data[]; };
struct Bytes { int size; unsigned char data[0]; };
struct Response { int level; union { int narrow[]; long long wide[]; }; };
struct Only { int values[]; };
template<class T, int N> struct Tail { char type; T items[N]; };
template<class T> struct Packet { short id; T items[]; };
using Empty = Tail<double, 0>;
static_assert(__alignof(Payload) == 8 && sizeof(Payload) == 8);
static_assert(offsetof(Payload, data) == 8 && _alignof(Payload) == 8);
static_assert(sizeof(Bytes) == 4 && offsetof(Bytes, data) == 4);
static_assert(sizeof(Only) == 4 && sizeof(Response) == 16);
static_assert(offsetof(Response, narrow) == 8 && offsetof(Response, wide) == 8);
static_assert(sizeof(Empty) == 8 && offsetof(Empty, items) == 8);
static_assert(sizeof(Tail<int, 2>) == 12 && sizeof(Packet<int>) == 4);
int main() { Binary *f = add; return f(40, 2); }
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target, "-fms-extensions")
            with self.subTest(target=target):
                module = tool("fe", *flags, "-", input=source)
                for level in ("-O0", "-O2"):
                    self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
                for options in [[], ["-fms-extensions", "-fno-ms-extensions"]]:
                    for text in ("struct T { int x; char data[]; };",
                                 "struct T { int x; char data[0]; };",
                                 "typedef __declspec(dllimport) int Fn();"):
                        tool("", flags[0], *options, "-fsyntax-only", "-", input=text, ok=False)
                    tool("", flags[0], *options, "-fsyntax-only", "-",
                         input="#ifdef _MSC_EXTENSIONS\n#error not requested\n#endif\n")
                for suffix in ("[]", "[0]"):
                    bad = "struct T { int x; int data" + suffix + "; int after; };"
                    error = tool("", *flags, "-fsyntax-only", "-", input=bad, ok=False)
                    self.assertIn("E.windows.flexible", error)
                for bad in (
                    "int data[0];",
                    "struct T { int x; int data[2][0]; };",
                    "struct T { int x; int data[] = {1,2}; };",
                    "struct T { int x; int data[]; }; auto n = sizeof(T::data);",
                    "struct T { int x; int data[-1]; };",
                    "template<int N> struct T { int x; char tail[N]; int z; }; T<0> t;",
                    "template<int N> struct T { int x; char tail[N]; }; T<-1> t;",
                    "struct A; struct T { int x; A data[]; };",
                    "__declspec(allocator) int not_a_function;",
                ):
                    tool("", *flags, "-fsyntax-only", "-", input=bad, ok=False)
        error = tool("", "--target=vm", "-fms-extensions", "-fsyntax-only", "-",
                     input="int x;", ok=False)
        self.assertIn("E.driver.windows", error)

    def test_windows_anonymous_union_records(self):
        source = """
#include <cstddef>
struct Topology {
  unsigned long long mask;
  int relation;
  union {
    struct { unsigned char flags; } core;
    struct { unsigned long node; } numa;
    unsigned long long reserved[2];
  };
};
static_assert(sizeof(Topology) == 32);
static_assert(alignof(Topology) == 8);
static_assert(offsetof(Topology, core) == 16 && offsetof(Topology, numa) == 16);
struct Outer {
  int value;
  union {
    union { int value; } slot;
    long tag;
  };
};
#pragma pack(push, 1)
struct Packed {
  int tag;
  union {
    struct { char c; int i; } detail;
    char buffer[5];
  };
};
#pragma pack(pop)
static_assert(sizeof(Packed) == 9);
static_assert(offsetof(Packed, detail) == 4);
int main() {
  Outer outer{};
  outer.value = 31;
  outer.slot.value = 11;
  if (outer.value + outer.slot.value != 42) return 1;
  Topology init{.mask = 3, .relation = 5, .numa = {42}};
  if (init.numa.node != 42) return 2;
  Topology a{};
  a.mask = 1;
  a.core.flags = 40;
  auto field = &Topology::core;
  Topology b = a;
  b.numa.node = 2;
  return (a.*field).flags + b.numa.node;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target,)
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    module = tool("fe", *flags, f"-std=c++{year}", "-", input=source)
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
            for bad, code in (
                ("union { struct { int n; } data; }; }; int f(A a) {return a.n;}", "E.lookup.member"),
                ("union { struct Named {int n;} data; }; };", "E.union.anonymous"),
                ("union { union {int n;}; }; };", "E.union.anonymous"),
            ):
                error = tool("", *flags, "-fsyntax-only", "-", input="struct A { " + bad, ok=False)
                self.assertIn(code, error)
        for target in ("vm", "x86_64-linux", "aarch64-windows"):
            error = tool("", "--target=" + target, "-fsyntax-only", "-", ok=False,
                         input="struct A { union { struct { int n; } data; int x; }; };")
            self.assertIn("E.union.anonymous", error)

    def test_windows_anonymous_structs(self):
        source = """
#include <cstddef>
struct Pair {
  char a;
  struct { short x; int y; };
  char b;
};
struct Outer {
  unsigned char tag;
  union {
    unsigned raw;
    struct {
      short left;
      short right;
    };
  };
  unsigned char tail;
};
struct Deep {
  struct { int a; struct { int x; int y; }; };
  constexpr Deep() : y(22), x(20), a(1) {}
};
struct Both {
  union {
    int unused;
    struct { int x; int y; };
  };
  constexpr Both() : y(22), x(20) {}
};
struct Bits {
  unsigned size;
  union {
    unsigned flags;
    struct { unsigned first:1; unsigned reserved:31; };
  };
};
static_assert(sizeof(Outer)==12 && offsetof(Outer,right)==6);
static_assert(sizeof(Pair)==16 && offsetof(Pair,y)==8);
static_assert(sizeof(Deep)==12 && offsetof(Deep,y)==8);
template<class T> struct Table {
  union { int word; struct { T a; T b; }; };
};
using Row = Table<short>;
static_assert(offsetof(Row,b) == 2);
constexpr int combine(Row v) { return v.a+v.b; }
struct One { int a; };
int combine(One);
static_assert(combine({.a=40,.b=2}) == 42);
union WithCtor {
  int raw;
  struct { int x; int y; };
  constexpr WithCtor() : y(22), x(20) {}
#ifdef EXPLICIT_DTOR
  constexpr ~WithCtor() {}
#endif
};
static_assert(WithCtor{}.x+WithCtor{}.y==42);
struct Initialized {
  struct { int x=20; int y=1; };
  constexpr Initialized() : y(22) {}
};
static_assert(Initialized{}.x+Initialized{}.y==42);
constexpr Pair flat{1,20,22,3};
constexpr Pair nested{1,{19,23},4};
constexpr Pair named{.a=1,.x=18,.y=24,.b=3};
constexpr Outer parts{.tag=1,.left=20,.right=22,.tail=7};
static_assert(flat.x + flat.y == 42 && nested.x + nested.y == 42);
static_assert(named.x + named.y == 42 && named.b == 3);
static_assert(parts.left+parts.right==42 && parts.tail==7);
static_assert(Deep{}.x+Deep{}.y==42 && Both{}.x+Both{}.y==42);
constexpr int Pair::*member = &Pair::y;
constexpr short Outer::*half = &Outer::right;
static_assert(flat.*member == 22 && parts.*half == 22);
int fetch(Outer &x, short Outer::*p) { return x.*p; }
int main() {
  Outer x{.tag=7, .left=19, .right=23, .tail=9};
  Bits bits{};
  bits.first=1;
  bits.reserved=41;
  if (bits.first+bits.reserved!=42 || sizeof(Bits)!=8) return 1;
  if (fetch(x, &Outer::right) != 23 || x.tag!=7 || x.tail!=9) return 2;
  x.*half=22;
  return x.right + Deep{}.x;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    flags = ("--target=" + target, f"-std=c++{year}")
                    if year == 26:
                        # N5050 [class.dtor]/7.2.1 deletes the defaulted
                        # destructor of this union. Test the revised wording
                        # separately from the explicit-destructor case.
                        error = tool("", *flags, "-fsyntax-only", "-", input=source, ok=False)
                        self.assertIn("E.dtor.deleted", error)
                        self.assertIn("WithCtor", error)
                        tool("", "--target=" + target, "-std=future", "--resolution=CWG3189-20260519",
                             "-fsyntax-only", "-", input=source)
                        flags += ("-DEXPLICIT_DTOR",)
                    module = tool("fe", *flags, "-", input=source)
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
            for bad in (
                "struct C{ struct {int x;}; int x; };",
                "struct C{ int x; struct {int x;}; };",
                "struct C{ struct {struct{int x;};}; union{int x;float f;}; };",
                "struct C { struct { void run() {} }; };",
                "struct C { struct { private: int x; }; };",
                "class C { struct { int x; }; }; int f(C c) {return c.x;}",
                "struct C { struct { int x; int y; }; }; auto [a,b] = C{};",
                "struct C { struct { int x:7; }; }; auto member = &C::x;",
                "struct C{struct { int x; int y; };}; C c{.y=2,.x=1};",
                "struct C{union{int i; struct{ int x; int y; };};}; C c{.x=1,.i=2};",
                "struct C{union{int i; struct{ int x; int y; };};}; C c{.i=2,.y=1};",
                "struct C{union{int i; struct{ int x; int y; };};C(): i(2), x(3) {}};",
                "struct C{struct{int x;int y;};C():x(1),x(2){}};",
                "struct C{struct {int x;} slot;}; int f(C c){return c.x;}",
                "struct C{union{int i; struct{ int x; int y; };};}; constexpr C c{.i=4}; static_assert(c.*(&C::x)==4);",
            ):
                with self.subTest(target=target, invalid=bad):
                    tool("", "--target=" + target, "-fsyntax-only", "-", input=bad, ok=False)
        for target in ("vm", "x86_64-linux", "aarch64-darwin", "aarch64-windows"):
            tool("", "--target=" + target, "-fsyntax-only", "-",
                 input="struct S { struct {int x; int y;}; }; int f(S s){return s.x;}", ok=False)

    def test_windows_unaligned(self):
        source = """
#include <type_traits>
#define QUALIFY(x) __##x
using U = int __unaligned;
using P = _unaligned int *;
static_assert(!std::is_same_v<P, int *>);
static_assert(std::is_same_v<P, U *>);
static_assert(std::is_same_v<P, QUALIFY(unaligned) int *>);
static_assert(std::is_same_v<const U, const __unaligned int>);
static_assert(!std::is_same_v<int * __unaligned *, P *>);
static_assert(alignof(U) == alignof(int) && sizeof(U) == sizeof(int));
template<class T> struct Kind { static constexpr int n=0; };
template<class T> struct Kind<__unaligned T *> { static constexpr int n=1; };
static_assert(Kind<P>::n==1 && Kind<int *>::n==0);
template<class T> using Alias = __unaligned T *;
template<class T> struct Slot {
  int select(Alias<T>);
  int select(T *);
};
template<class U> int Slot<U>::select(U __unaligned *) { return 40; }
template<class U> int Slot<U>::select(U *) { return 2; }
template<__unaligned int *p> struct Key {
  static_assert(std::is_same_v<decltype(p), P>);
};
__unaligned int global;
Key<&global> key;
template<class T, decltype(sizeof(0)) N>
char (*measure(__unaligned T (&a)[N]))[N];
int array[5];
static_assert(sizeof(*measure(array)) == 5);
template<class T> constexpr bool probe(T *) { return false; }
template<class T> constexpr bool probe(__unaligned T *) { return true; }
static_assert(probe((P)nullptr) && !probe((int *)nullptr));
struct Box { int value; };
static_assert(std::is_same_v<decltype(&((__unaligned Box *)nullptr)->value), P>);
int choose(P) {return 40;}
int choose(int *) {return 2;}
int pass_void(void *p) { return p ? 1 : 0; }
const volatile void *erase_cv(const volatile U *p) { return p; }
template<class T> T *pass(T *p) {return p;}
int main() {
  int n=0;
  __unaligned int *p=&n;
  *p=42;
  auto *q=pass(p);
  static_assert(std::is_same_v<decltype(q), P>);
  if (pass_void(q) != 1 || erase_cv(q) != &n) return 4;
  __unaligned void *v = p;
  if (pass_void(v) != 1) return 5;
  Slot<int> slot;
  if (slot.select(q) != 40 || slot.select(&n) != 2) return 3;
  static_assert(std::is_same_v<decltype(true ? &n : p), P>);
  return n == 42 ? choose(q)+choose(&n) : 1;
}
"""
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for year in (20, 23, 26):
                with self.subTest(target=target, year=year):
                    flags = ("--target=" + target, f"-std=c++{year}")
                    module = tool("fe", *flags, "-", input=source)
                    for level in ("-O0", "-O2"):
                        self.assertEqual(json.loads(tool("vm", level, input=module))["result"], 42)
            flags = ("--target=" + target, "-fsyntax-only")
            for bad in (
                "void f(__unaligned const int *p) { *p=42; }",
                "void *f(__unaligned const int *p) { return p; }",
                "const void *f(__unaligned volatile int *p) { return p; }",
                "void *f(int (*p)()) { return p; }",
                "void f(int **p) { __unaligned int **q=p; }",
                "template<class T> int same(T,T); "
                "int f(__unaligned int *p, int *q) { return same(p,q); }",
                "int f(int *); int f(__unaligned int *); int g(){ return f(nullptr); }",
            ):
                tool("", *flags, "-", input=bad, ok=False)
            text = tool("", "--target=" + target, "-E", "-", input="_unaligned int *p;")
            self.assertIn("_unaligned", text)
        for target in ("vm", "x86_64-linux", "aarch64-windows"):
            tool("", "--target=" + target, "-fsyntax-only", "-", input="__unaligned int *p;", ok=False)

    def test_native_wchar_macros(self):
        source = """
#if defined(__CFCPP_MSVC_ABI__)
#if _NATIVE_WCHAR_T_DEFINED != 1 || _WCHAR_T_DEFINED != 1
#error missing wchar_t guards
#endif
#ifndef _WCHAR_T_DEFINED
typedef unsigned short wchar_t;
#endif
static_assert(sizeof(wchar_t)==2);
#else
#if defined(_NATIVE_WCHAR_T_DEFINED) || defined(_WCHAR_T_DEFINED)
#error unexpected wchar_t guard
#endif
#endif
"""
        for target in ("x86_64-windows-msvc", "x86_64-windows-gnu", "x86_64-linux", "vm"):
            for year in (20, 23, 26):
                tool("", "--target=" + target, f"-std=c++{year}", "-nostdinc",
                     "-fsyntax-only", "-", input=source)

    def test_windows_dll(self):
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for bad in (
                "__declspec(dllimport) int x = 0;",
                "__declspec(dllimport) int f() { return 7; }",
                "__declspec(dllimport) int x; int x;",
                "__declspec(dllimport) int f(); int f() { return 7; }",
                "int x; __declspec(dllimport) int x;",
                "__declspec(dllimport) __declspec(dllexport) int f();",
                "__declspec(dllexport) int f(); __declspec(dllimport) int f();",
                "static __declspec(dllexport) int f();",
                "__declspec(dllexport) static int x;",
                "__declspec(dllexport) thread_local int x;",
                "void f() { __declspec(dllimport) int i; }",
                "struct S { __declspec(dllexport) int i; };",
            ):
                with self.subTest(target=target, source=bad):
                    error = tool("", "--target=" + target, "-fsyntax-only", "-", input=bad, ok=False)
                    self.assertIn("E.windows.dll", error)
        for args in (("-shared", "-c"), ("--implib=x.lib",), ("-shared", "--implib="),
                     ("-shared", "--target=vm"), ("-shared", "--target=x86_64-linux"),
                     ("-shared", "--target=x86_64-windows-gnu", "-o", "x.dll", "--implib=./x.dll"),
                     ("-shared", "--target=x86_64-windows-msvc", "-nostdlib")):
            with self.subTest(args=args), tempfile.TemporaryDirectory() as tmp:
                error = tool("", *args, "-", input="int f(); int x = f();", ok=False, cwd=tmp)
                self.assertIn("E.driver.shared", error)
                self.assertFalse(list(Path(tmp).iterdir()))

    def test_windows_dll_outputs(self):
        source = 'extern "C" __declspec(dllexport) int answer() { return 42; }'
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "a.cpp").write_text(source)
            outputs = [("-o", "./a.cpp"), ("--implib=./a.cpp",),
                       ("-o", "a.exp"), ("--implib=other.exp",),
                       ("-o", "a.lib"), ("--implib=-",)]
            if os.name == "nt":
                outputs.append(("-o", "a.DLL", "--implib=a.dll"))
            for args in outputs:
                with self.subTest(args=args):
                    error = tool("", "--target=x86_64-windows-msvc", "-shared",
                                 "-nostdlib", "a.cpp", *args, cwd=tmp, ok=False)
                    self.assertIn("E.driver.shared", error)
                    self.assertEqual((root / "a.cpp").read_text(), source)
                    self.assertEqual(list(root.iterdir()), [root / "a.cpp"])

    def test_windows_dll_classes(self):
        target = "--target=x86_64-windows-msvc"
        code = """
struct API S;
struct S {
  static constexpr int a = 6;
  static constexpr auto b = 7;
  static inline auto x = 1;
  constexpr int product() const { return a * b; }
  int load() const { return x; }
};
API inline int plus(int n) { return n + 1; }
static_assert(S{}.product() == 42);
int read() { return plus(S{}.load()); }
"""
        expected = {"?a@S@@2HB", "?b@S@@2HB", "?x@S@@2HA",
                    "?product@S@@QEBAHXZ", "?load@S@@QEBAHXZ", "?plus@@YAHH@Z"}
        for year in (20, 23, 26):
            for storage, key in (("dllexport", "dll_exports"), ("dllimport", "dll_imports")):
                with self.subTest(year=year, storage=storage):
                    source = code.replace("API", "__declspec(" + storage + ")")
                    m = json.loads(tool("fe", target, f"-std=c++{year}", "-", input=source))
                    self.assertTrue(expected <= set(m[key]), m[key])
                    defs = {item["name"] for key in ("functions", "data") for item in m.get(key, [])}
                    self.assertEqual(expected & defs, expected if storage == "dllexport" else set())
                    if storage == "dllexport":
                        self.assertIn("??4S@@QEAAAEAU0@AEBU0@@Z", m[key])
                        self.assertIn("??4S@@QEAAAEAU0@$$QEAU0@@Z", m[key])
        for bad in (
            "struct __declspec(dllexport) S { __declspec(dllexport) int f(); };",
            "struct __declspec(dllimport) S { static __declspec(dllimport) int x; };",
            "struct __declspec(dllimport) S; struct __declspec(dllexport) S {};",
            "struct __declspec(dllimport) S { static int x; }; int S::x;",
            "struct __declspec(dllimport) S { static const int x = 1; }; const int S::x;",
            "struct __declspec(dllimport) S { int f(); }; int S::f() { return 42; }",
            "struct __declspec(dllexport) S { static thread_local int x; };",
            "void f() { struct __declspec(dllexport) S {}; }",
            "namespace { struct __declspec(dllimport) S {}; }",
            "struct __declspec(dllexport) { int x; } s;",
            '__declspec(dllimport) inline int x = 42;',
            'extern "C" { int x; } namespace N { extern "C" __declspec(dllimport) int x; }',
            'extern "C" int f() {return 0;} namespace N { extern "C" __declspec(dllimport) int f(); }',
        ):
            with self.subTest(source=bad):
                error = tool("", target, "-fsyntax-only", "-", input=bad, ok=False)
                self.assertIn("E.windows.dll", error)

    def test_microsoft_destructor(self):
        source = ROOT / "tests/abi/msvc_destruct.cpp"
        for level in ("-O0", "-O2"):
            m = json.loads(tool("", "--emit-ir", "--target=x86_64-windows-msvc",
                                level, "-DPROVIDER", "-DSHARED", source))
            exports = set(m["dll_exports"])
            functions = {f["name"]: f for f in m["functions"]}
            for name in ("Wrap", "Defaulted"):
                self.assertIn(f"??0{name}@@QEAA@XZ", exports)
                self.assertIn(f"??1{name}@@QEAA@XZ", exports)
            self.assertIn("??0Wrap@@QEAA@AEBU0@@Z", exports)
            self.assertIn("??0Wrap@@QEAA@$$QEAU0@@Z", exports)
            for name, children in (("Branch", ("Leaf", "Leaf")),
                                   ("Tree", ("Leaf", "Branch")),
                                   ("Wrap", ("Tracker",)), ("Defaulted", ("Tracker",))):
                symbol = f"??1{name}@@QEAA@XZ"
                self.assertIn(symbol, exports)
                # Branch can return early. Check the cleanup sequence
                # at each exit instead of adding up mutually exclusive calls.
                expected = [f"??1{child}@@QEAA@XZ" for child in children]
                exits, calls = 0, []
                for op in functions[symbol]["code"]:
                    if op["op"] == "call" and op["symbol"] in exports:
                        calls.append(op["symbol"])
                    if op["op"] == "ret":
                        self.assertEqual(calls, expected)
                        calls.clear()
                        exits += 1
                self.assertGreater(exits, 0)
                self.assertFalse(calls)
            self.assertFalse(any(functions[s].get("local") for s in exports if s in functions))

    def test_microsoft_template_order(self):
        # Both patterns substitute to int *(int *) with T = int *. They
        # have one decorated name but remain distinct overload candidates.
        root = ROOT / "tests/conformance/cases"
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            flags = ("--target=" + target, "-fsyntax-only")
            tool("", *flags, root / "templates/address-function-split.cpp")
            error = tool("", *flags, root / "diagnostics/address-function-split.cpp", ok=False)
            self.assertIn("E.overload.address", error)
            for name in ("order-empty", "partial-context-explicit", "partial-context-symmetry"):
                with self.subTest(target=target, name=name):
                    module = tool("fe", flags[0], root / "templates" / (name + ".cpp"))
                    self.assertEqual(json.loads(tool("vm", input=module))["result"], 42)

    def test_microsoft_empty_result(self):
        source = ROOT / "tests/conformance/cases/language/no-unique-result.cpp"
        module = tool("fe", "--target=x86_64-windows-msvc", source)
        for level in ("-O0", "-O2"):
            # A native run can happen to get the right byte from AL. The
            # VM also checks that no empty object representation is read.
            result = tool("vm", level, input=module)
            self.assertEqual(json.loads(result)["result"], 42)

    def test_target_list(self):
        listing = json.loads(tool("", "--list-targets", "--json"))
        self.assertEqual(len(listing), 9)
        abi = {item["target"]: item["abi"] for item in listing}
        self.assertEqual(abi["x86_64-windows-gnu"], "mingw-ucrt")
        self.assertEqual(abi["x86_64-windows-msvc"], "msvc-ucrt")
        self.assertEqual({x["format"] for x in listing}, {"elf", "coff", "mach-o", "wasm", "cfcpp.vm/1"})


from backend import make_suite
from checked import make_checked
from preprocessing import make_pp
from future import make_future
from frontend import suite
from modules import module_suite
Modules = module_suite(tool)
from incremental import incremental_suite
Incremental = incremental_suite(BIN, TOOL_TIMEOUT)
Future = make_future(tool)
Source = suite(tool)
Translation = make_pp(tool)
Checked = make_checked(tool)
Backend = make_suite(tool, LOOP)

if __name__ == "__main__":
    unittest.main(verbosity=2)
