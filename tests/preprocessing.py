import json
from pathlib import Path
import tempfile
import unittest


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

        def test_locations(self):
            source = '\ufeff#line 78 "mapped.cpp"\r\nint 数\\\n字 = 0x1\'a;\nR"T(hi\\\nthere)T"'
            tokens = json.loads(tool("", "--tokens", "-", input=source))["tokens"]
            self.assertEqual(tokens[1]["spelling"], "数字")
            self.assertEqual(tokens[1]["location"], {"file": "mapped.cpp", "line": 78, "column": 5})
            self.assertEqual(tokens[3]["spelling"], "0x1'a")
            self.assertEqual(tokens[-1]["spelling"], 'R"T(hi\\\nthere)T"')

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
                self.assertEqual(rule["files"], ["test.cpp", str(root / "DATA"),
                                                 str(root / "other"), "sparse"])
                self.assertEqual([e["system"] for e in rule["includes"]], [True, True, False])
                self.assertTrue(all(e["embedded"] for e in rule["includes"]))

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
