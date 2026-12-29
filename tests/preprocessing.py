import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch


def make_pp(tool):
    class Translation(unittest.TestCase):
        def test_macros(self):
            source = r'''
#define NAME(a,b) a##b
#define STR(x) #x
#define PLUS(...) 1 __VA_OPT__(+ __VA_ARGS__)
#define APPLY(f, x) f(x)
#define TWICE(n) ((n) + (n))
#define COUNT 9
#define X Y
#define Y X
#if defined(COUNT) && !defined(MISSING) && ((3 << 2) == 12 || 42/0)
int NAME(num,ber) = PLUS(COUNT);
#else
#error wrong branch
#endif
STR(a  "b" + c) X
APPLY(TWICE, 5)
PLUS()
'''
            lines = [x for x in tool("", "-E", "-", input=source).splitlines() if x]
            self.assertEqual(lines, ["int number = 1 + 9 ;", r'"a \"b\" + c" X',
                                     "( ( 5 ) + ( 5 ) )", "1"])

        def test_pragma_once(self):
            # The physical file, including through a macro with #line in
            # its definition, determines the identity used by pragma once.
            with tempfile.TemporaryDirectory() as d:
                f = Path(d)
                (f / "macro.hpp").write_text('#line 900 "virtual.hpp"\n'
                                             '#define ONCE _Pragma("once")\n')
                (f / "item.hpp").write_text('#line 5 "same.hpp"\nONCE\n'
                                            '#include "item.hpp"\nitem\n')
                (f / "other.hpp").write_text('#line 5 "same.hpp"\nONCE\nother\n')
                source = ('#include "macro.hpp"\n#include "item.hpp"\n'
                          '#include "other.hpp"\n#include "item.hpp"\n'
                          '#include "other.hpp"\n')
                for year in (20, 23, 26):
                    out = tool("", "-E", f"-std=c++{year}", "-", cwd=d, input=source)
                    self.assertEqual(out.split(), ["item", "other"])

        def test_pragma_macro_stack(self):
            source = r'''
#define LABEL "NAME"
#pragma push_macro(LABEL)
#undef NAME
#define NAME(x) x + 1
_Pragma("push_macro(\"NAME\")")
#undef NAME
#define NAME 16
_Pragma(R"del(pop_macro("NAME"))del") NAME(3)
_Pragma("pop_macro(\"NAME\")") NAME
#pragma pop_macro("NAME")
NAME
'''
            self.assertEqual(tool("", "-E", "-DNAME=42", "-", input=source).split(),
                             ["3", "+", "1", "42", "42"])
            # The other backslashes in a destringized operand must survive
            # until the string literal in the pragma itself is decoded.
            numeric = r'''
#define X 42
_Pragma("push_macro(\"\130\")")
#undef X
_Pragma("pop_macro(\"X\")")
X
'''
            self.assertEqual(tool("", "-E", "-", input=numeric).strip(), "42")

        def test_pragma_pack(self):
            with tempfile.TemporaryDirectory() as d:
                Path(d, "wire.hpp").write_text("#pragma pack(push, wire, 1)\n"
                                              "struct A { char c; int n; };\n")
                source = """
#include "wire.hpp"
#define OPEN _Pragma("pack(push, 2)")
OPEN struct B { char c; int n; };
#pragma pack(pop, wire)
struct C { char c; int n; };
static_assert(sizeof(A) == 5 && sizeof(B) == 6 && sizeof(C) == 8);
"""
                for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc"):
                    flag = f"--target={target}"
                    out = tool("", flag, "-E", "-", cwd=d, input=source)
                    pragmas = [s for s in out.splitlines() if s.startswith("#pragma")]
                    self.assertEqual(pragmas, ["#pragma pack(1)", "#pragma pack(2)",
                                               "#pragma pack()"])
                    tool("", flag, "-fsyntax-only", "-", input=out)
                    tokens = json.loads(tool("", flag, "--tokens", "-", cwd=d,
                                             input=source))["tokens"]
                    self.assertEqual([x.get("packing") for x in tokens
                                      if x["spelling"] == "struct"], [1, 2, None])

            # A malformed directive must not consume a saved entry.
            source = """
#pragma pack(push, first, 1)
#pragma pack(push, 2)
#pragma pack(pop, first, 3)
#pragma pack(pop, absent)
struct A { char c; int n; };
#pragma pack(pop)
struct B { char c; int n; };
#pragma pack(pop)
struct C { char c; int n; };
static_assert(sizeof(A) == 6 && sizeof(B) == 5 && sizeof(C) == 8);
"""
            tool("", "-fsyntax-only", "-", input=source)

        def test_windows_pragma(self):
            source = r'''
#define DIRECTIVE(x) __pragma(x)
#define SAVE(name) __pragma(push_macro(#name))
#define RESTORE(name) __pragma(pop_macro(#name))
#define MAX(x,y) ((x) > (y) ? (x) : (y))
SAVE(MAX)
#undef MAX
#define MAX(a,b) a
MAX(1,2)
DIRECTIVE(warning(disable: 4996))
RESTORE(MAX) MAX(3,4)
'''
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                with self.subTest(target=target):
                    flag = f"--target={target}"
                    out = tool("", flag, "-E", "-", input=source)
                    self.assertEqual(out.split(),
                                     "1 ( ( 3 ) > ( 4 ) ? ( 3 ) : ( 4 ) )".split())
                    for tokens in ('push_macro(1)', 'pop_macro("x", "y")',
                                   'push_macro("")', 'pop_macro("two names")'):
                        error = tool("", flag, "--json", "-E", "-",
                                     input=f"__pragma({tokens})", ok=False)
                        self.assertEqual(json.loads(error)["code"], "E.cpp.pragma")
            self.assertEqual(tool("", "--target=x86_64-linux", "-E", "-",
                                  input="__pragma(x)").strip(), "__pragma ( x )")

        def test_pragma_rescan(self):
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    source = r'''
#define EVAL(x) x
#define AS_OPERATOR _Pra ## gma
#define OPERAND "unknown(1, 2)"
#define WORD 42
EVAL(AS_OPERATOR)(OPERAND) WORD
_Pragma
(
"unknown"
)
after
'''
                    tokens = json.loads(tool("", "--tokens", f"-std=c++{year}", "-",
                                             input=source))["tokens"]
                    self.assertEqual([x["spelling"] for x in tokens], ["42", "after"])
                    self.assertEqual(tokens[-1]["location"]["line"], 11)
            error = tool("", "--json", "-E", "-",
                         input='#line 33 "source.cpp"\n_Pragma(42)', ok=False)
            self.assertEqual(json.loads(error)["location"],
                             {"file": "source.cpp", "line": 33, "column": 1})
            source = '#line 70 "file.cpp"\n_Pragma("unknown /*")'
            error = tool("", "--json", "-E", "-", input=source, ok=False)
            self.assertEqual(json.loads(error)["location"],
                             {"file": "file.cpp", "line": 70, "column": 1})
            source = '#define RECURSE _Pragma("push_macro(RECURSE)")\nRECURSE'
            self.assertIn("recursion limit", tool("", "-E", "-", input=source, ok=False))

        def test_locations(self):
            source = '\ufeff#line 78 "mapped.cpp"\r\nint 数\\\n字 = 0x1\'a;\nR"T(hi\\\nthere)T"'
            tokens = json.loads(tool("", "--tokens", "-", input=source))["tokens"]
            self.assertEqual(tokens[1]["spelling"], "数字")
            self.assertEqual(tokens[1]["location"], {"file": "mapped.cpp", "line": 78, "column": 5})
            self.assertEqual(tokens[3]["spelling"], "0x1'a")
            self.assertEqual(tokens[-1]["spelling"], 'R"T(hi\\\nthere)T"')

        def test_line_number_bounds(self):
            source = '#line 2147483646\n__LINE__\n__LINE__\n'
            self.assertEqual(tool("", "-E", "-", input=source).split(),
                             ["2147483646", "2147483647"])
            error = tool("", "-E", "-", input=source + "__LINE__\n", ok=False)
            self.assertIn("line number overflow", error)
            for number in (0, 2147483648):
                error = tool("", "-E", "-", input=f"#line {number}\n", ok=False)
                self.assertIn("invalid #line number", error)
            source = '#line 2147483647\n#line 1\n__LINE__\n'
            self.assertEqual(tool("", "-E", "-", input=source).strip(), "1")

        def test_version_and_embedding(self):
            with tempfile.TemporaryDirectory() as d:
                (Path(d) / "data").write_bytes(bytes([0, 33, 255]))
                source = '#if __has_embed("data") == 1\n#embed "data" prefix(7,) suffix(,9)\n#endif\n'
                self.assertEqual(tool("", "-std=c++26", "-E", "-", cwd=d, input=source).strip(),
                                 '7 , 0 , 33 , 255 , 9')
                for year, macro in [(20, 202002), (23, 202302), (26, 202603)]:
                    self.assertEqual(tool("", "-E", f"-std=c++{year}", "-", input="__cplusplus").strip(),
                                     f"{macro}L")
                self.assertIn("requires C++26", tool("", "-E", "-", input='#embed "data"', ok=False))

        def test_resource_selection(self):
            with tempfile.TemporaryDirectory() as d:
                root = Path(d)
                (root / "DATA").write_bytes(bytes([0, 255, 41]))
                (root / "other").touch()
                (root / "query").touch()
                with (root / "sparse").open("wb") as out:
                    out.write(bytes([1, 2, 3]))
                    out.truncate(64 << 20)
                (root / "test.cpp").write_text('''#define DATA other
#define EMPTY
#if __has_embed(<DATA>) == __STDC_EMBED_FOUND__
#embed <DATA>
#endif
#if __has_embed(EMPTY <DATA>) == __STDC_EMBED_EMPTY__
#embed EMPTY <DATA> if_empty(empty)
#endif
#if __has_embed("sparse" limit(2)) == __STDC_EMBED_FOUND__
#embed "sparse" limit(2)
#endif
#if __has_embed("query")
#endif
''')
                args = ("-std=c++26", "-I", d, "test.cpp")
                self.assertEqual(tool("", "-E", *args, cwd=d).splitlines(),
                                 ["0 , 255 , 41", "empty", "1 , 2"])
                rule = json.loads(tool("scan-deps", "--format=full", *args, cwd=d))["rules"][0]
                self.assertEqual(list(map(Path, rule["files"])),
                                 [Path("test.cpp"), root / "DATA", root / "other", Path("sparse")])
                self.assertEqual([e["system"] for e in rule["includes"]], [True, True, False])
                self.assertTrue(all(e["embedded"] for e in rule["includes"]))

        def test_sysroot_implementation_macros(self):
            with tempfile.TemporaryDirectory() as d:
                root = Path(d)
                include = root / "usr/include"
                include.mkdir(parents=True)
                name = "__STDC_ISO_10646__"
                header = include / "features.h"
                header.write_text(f"#define {name} 201706L\n")
                opts = ("--target=x86_64-linux", f"--sysroot={root}")
                output = tool("", *opts, "-E", "-", input=f"#include <features.h>\n{name}\n")
                self.assertEqual(output.strip(), "201706L")
                # Logical locations must not give user macros the privileges
                # of the target C implementation.
                fake = f'#line 1 "{header.as_posix()}"\n#define {name} 0\n'
                for program in (fake, "#define template(x) x\n"):
                    error = tool("", *opts, "--json", "-E", "-", input=program, ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.cpp.macro")
                header.write_text("#define template(x) x\n")
                error = tool("", *opts, "--json", "-E", "-",
                             input="#include <features.h>\n", ok=False)
                self.assertEqual(json.loads(error)["code"], "E.cpp.macro")

        def test_conditional_scan(self):
            with tempfile.TemporaryDirectory() as folder, patch.dict(os.environ, SOURCE_DATE_EPOCH="9425"):
                root = Path(folder)
                (root / "test.cpp").write_text('import "outer.hpp";\n'
                                               'auto day = __DATE__; auto hour = __TIME__;\n')
                (root / "outer.hpp").write_text('import "inner.hpp";\n')
                (root / "inner.hpp").write_text('import calc;\n#include "check.h"\n')
                (root / "check.h").write_text('#if __has_include("opt.h")\n#endif\n'
                                              '#if __has_embed("data")\n#endif\n')
                def scan(style):
                    return json.loads(tool("scan-deps", "-std=c++26", "--format=" + style,
                                           "test.cpp", cwd=root))["rules"][0]

                basic = scan("p1689")
                self.assertEqual(set(basic), {"primary-output", "requires"})
                self.assertEqual([r["logical-name"] for r in basic["requires"]], ['"outer.hpp"'])
                full = scan("full")
                self.assertEqual(full, scan("full"))
                self.assertEqual([Path(x).name for x in full["header-units"]], ["inner.hpp", "outer.hpp"])
                self.assertEqual(set(full["files"]), {"test.cpp", "outer.hpp", "inner.hpp", "check.h"})
                calc = next(r for r in full["requires"] if r["logical-name"] == "calc")
                self.assertEqual(Path(calc["via-header"]).name, "inner.hpp")
                def values(report):
                    return {q["kind"]: q["value"] for q in report["queries"]}

                self.assertEqual(values(full), {"__DATE__": "Jan  1 1970", "__TIME__": "02:37:05",
                                                "__has_include": 0, "__has_embed": 0})
                (root / "opt.h").touch()
                (root / "data").touch()
                changed = scan("full")
                self.assertEqual(values(changed)["__has_include"], 1)
                self.assertEqual(values(changed)["__has_embed"], 2)
                (root / "data").write_bytes(b"x")
                self.assertEqual(values(scan("full"))["__has_embed"], 1)
                self.assertEqual(basic, scan("p1689"))

        def test_feature_queries(self):
            source = """#if !defined(__has_feature) || !defined(__has_extension)
#error feature probes unavailable
#endif
#define F cxx_relaxed_constexpr
#define FEATURE(id) __has_feature(id)
#if !FEATURE(F) || __has_feature(F) || !__has_extension(__cxx_relaxed_constexpr__)
#error feature probe expansion
#endif
#if __has_feature(cxx_runtime_array) || __has_extension(no_such_feature)
#error unsupported feature
#endif
static_assert(__has_feature(cxx_exceptions) && __has_feature(cxx_rtti));
constexpr int compute(int n) {
  int v = 0;
  for (int i = 0; i < n; ++i) v += 2;
  return v;
}
static_assert(compute(21) == 42);
"""
            report = json.loads(tool("check", "--matrix", "-", input=source))
            self.assertEqual([m["status"] for m in report["sources"][0]["modes"]],
                             ["accepted"] * 3)
            for expr in ("__has_feature(1)", "__has_extension()", "__has_feature(a,b)"):
                error = tool("", "-E", "--json", "-", input=expr, ok=False)
                self.assertEqual(json.loads(error)["code"], "E.cpp.macro")

        def test_builtin_offsetof(self):
            source = """
#if !__has_builtin(__builtin_offsetof)
#error missing layout query
#endif
#include <cstddef>
struct Row { int item[3]; };
template<class T> struct Table { char c; T rows[2]; };
template<class T> constexpr auto offset() {
  return __builtin_offsetof(Table<T>, rows[1].item[2]);
}
static_assert(offset<Row>() == 24);
static_assert(offset<Row>() == offsetof(Table<Row>, rows[1].item[2]));
static_assert(__builtin_offsetof(Table<Row>, c) == 0);
static_assert(__builtin_offsetof(Table<Row>, rows[0].item[1]) == 8);
int main(){return int(offset<Row>())-24;}
"""
            for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc",
                           "x86_64-linux", "aarch64-darwin"):
                for year in (20, 23, 26):
                    tool("", "--target=" + target, f"-std=c++{year}",
                         "-fsyntax-only", "-", input=source)
            for bad, code in (
                ("struct C{int x:3;}; static_assert(__builtin_offsetof(C,x)==0);",
                 "E.bitfield.address"),
                ("struct C{int x[1];}; static_assert(__builtin_offsetof(C,x[1])==4);",
                 "E.offsetof.index"),
                ("struct C{int x;}; static_assert(__builtin_offsetof(C,y)==0);",
                 "E.offsetof.field"),
                ("struct C{int x;}; static_assert((long long)&(((C *)0)->x)==0);",
                 "E.constexpr"),
            ):
                failure = tool("", "-fsyntax-only", "--json", "-", input=bad, ok=False)
                self.assertEqual(json.loads(failure)["code"], code)

        def test_builtin_queries(self):
            source = """#if !defined(__has_builtin)
#error builtin probe unavailable
#endif
#define WHICH __builtin_unreachable
#define PROBE(id) __has_builtin(id)
#if !PROBE(WHICH) || __has_builtin(WHICH)
#error direct operands should be literal
#endif
#if __has_builtin(no_such_operation) || __has_builtin(__has_include)
#error unknown builtin or macro
#endif
static_assert(__has_builtin(__builtin_trap));
static_assert(__has_builtin(__builtin_addressof));
static_assert(__has_builtin(__builtin_launder));
static_assert(__has_builtin(__builtin_is_constant_evaluated));
static_assert(__builtin_is_constant_evaluated());
int read(int &v) {
  if (v == 0) __builtin_trap();
  if (v < 0) __builtin_unreachable();
  return *__builtin_launder(__builtin_addressof(v));
}
int main() {
  int n = 42;
  return read(n) - n;
}
"""
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    tool("", "--run", f"-std=c++{year}", "-", input=source)
            for arg in ("", "1", "a,b", "a + b", "(foo)"):
                error = tool("", "-E", "--json", "-", input=f"__has_builtin({arg})", ok=False)
                self.assertEqual(json.loads(error)["code"], "E.cpp.macro")

        def test_posix_header_profile(self):
            source = """#include <time.h>
#include <stdlib.h>
#include <stdio.h>
int probe(char *s) {
  timespec t;
  tm out;
  time_t zero = 0;
  FILE *f = popen("unused", "r");
  return !mkdtemp(s) + pclose(f) + clock_getres(CLOCK_MONOTONIC, &t)
       + clock_gettime(CLOCK_REALTIME, &t) + !gmtime_r(&zero, &out) + !localtime_r(&zero, &out);
}
"""
            for year in (20, 23, 26):
                tool("", "--target=x86_64-linux", f"-std=c++{year}",
                     "-D_POSIX_C_SOURCE=200809L", "-fsyntax-only", "-", input=source)
            out = tool("", "--target=x86_64-linux", "-E", "-",
                       input="#include <time.h>\nCLOCK_REALTIME\n")
            self.assertIn("CLOCK_REALTIME", out)

        def test_dependencies(self):
            with tempfile.TemporaryDirectory() as d:
                f = Path(d)
                (f / "h.hpp").write_text('#pragma once\n#include "other.hpp"\n')
                (f / "other.hpp").write_text('#define ENABLE 1\n')
                (f / "m.cppm").write_text('''module;
#include "h.hpp"
#include "h.hpp"
#if 0
#include "missing"
#endif
export module util.geometry;
#if ENABLE
export import :algebra;
#endif
import core;
import "other.hpp";
module :private;
const char* p = "import hidden;";
// import hidden;
''')
                result = json.loads(tool("scan-deps", "--format=full", "m.cppm", cwd=d))["rules"][0]
                self.assertEqual(result["files"], ["m.cppm", "h.hpp", "other.hpp"])
                self.assertEqual(result["provides"][0]["logical-name"], "util.geometry")
                self.assertEqual([x["logical-name"] for x in result["requires"]],
                                 ["util.geometry:algebra", "core", '"other.hpp"'])
                self.assertEqual(result["requires"][2]["source-path"], "other.hpp")
                self.assertEqual(len(result["includes"]), 3)
                result = json.loads(tool("scan-deps", "m.cppm", cwd=d))
                self.assertEqual(result["version"], 1)
                self.assertNotIn("files", result["rules"][0])

        def test_diagnostics(self):
            for source in ["#else", "#if 1\n", "#include <bad>", "/*", "#define F(x,x) x",
                           "#if 1 / 0\n#endif", "#define J(a,b) a ## b\nJ(1, @)"]:
                error = json.loads(tool("", "-E", "--json", "-", input=source, ok=False))
                self.assertEqual(error["severity"], "error")

    return Translation
