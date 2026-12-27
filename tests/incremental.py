"""Check incremental module builds using real object files and interfaces."""
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[1] / "scripts/build_modules.py"


def incremental_suite(binary, timeout):
    class Incremental(unittest.TestCase):
        def setUp(self):
            temp = tempfile.TemporaryDirectory(prefix="cfcpp-incremental-")
            self.addCleanup(temp.cleanup)
            self.root = Path(temp.name)

        def write(self, name, text):
            path = self.root / name
            path.parent.mkdir(exist_ok=True, parents=True)
            path.write_text(text + "\n")
            return path

        def build(self, *args, failure=None, result=None):
            command = [sys.executable, SCRIPT, "--bin", binary, "--json",
                       "--build-dir", "cache", *args]
            if result is not None:
                command.extend(["-o", "app"])
            run = subprocess.run(command, cwd=self.root, text=True, capture_output=True, timeout=timeout)
            if failure is not None:
                self.assertNotEqual(run.returncode, 0)
                self.assertIn(failure, run.stderr)
                return
            self.assertEqual(run.returncode, 0, run.stderr)
            data = json.loads(run.stdout)
            self.assertEqual(data["format"], "cfcpp.module-build/1")
            self.assertEqual(data["built"] + data["reused"], len(data["units"]))
            if result is not None:
                self.assertEqual(subprocess.run([self.root / "app"], timeout=timeout).returncode, result)
            return {unit["source"]: unit for unit in data["units"]}

        def compiled(self, report):
            return {k for k, v in report.items() if v["action"] == "built"}

        def test_partition(self):
            self.write("a/mod.cppm", "export module calc;\nexport import :part;")
            self.write("b/mod.cppm", 'module;\n#include "delta.h"\nexport module calc:part;\n'
                       'export constexpr int value() { return DELTA; }')
            header = self.write("b/delta.h", "#define DELTA 40")
            self.write("main.cpp", "import calc;\nint extra();\nint main(){return value()+extra();}")
            self.write("extra.cpp", "int extra(){return 2;}")
            sources = ["main.cpp", "a/mod.cppm", "b/mod.cppm", "extra.cpp"]
            initial = self.build(*sources, result=42)
            self.assertEqual(self.compiled(initial), set(sources))
            self.assertEqual(len({u["object"] for u in initial.values()}), 4)
            stat = header.stat()
            header.touch()
            self.assertEqual(self.compiled(self.build(*sources, result=42)), set())
            header.write_text("#define DELTA 41\n")
            os.utime(header, ns=(stat.st_atime_ns, stat.st_mtime_ns))
            changed = self.build(*sources, result=43)
            self.assertEqual(self.compiled(changed), set(sources) - {"extra.cpp"})
            self.assertIn("files", changed["b/mod.cppm"]["reasons"])
            self.assertIn("imports", changed["main.cpp"]["reasons"])
            # Damage an interface, leaving its inputs and the manifest unchanged.
            provider = Path(changed["a/mod.cppm"]["interface"])
            provider.write_text("{}")
            repaired = self.build(*sources, result=43)
            self.assertEqual(self.compiled(repaired), {"a/mod.cppm"})
            self.assertEqual(repaired["a/mod.cppm"]["reasons"], ["interface"])
            self.assertEqual(self.compiled(self.build("-O2", *sources, result=43)), set(sources))

        def test_semantic_module(self):
            code = "export module api;\nexport int value(){return 40;}"
            self.write("api.cppm", code)
            self.write("bridge.cppm", "export module bridge;\nexport import api;")
            self.write("main.cpp", "import bridge;\nint main(){return value()+2;}")
            self.write("other.cpp", "int unrelated(){return 1;}")
            sources = ("main.cpp", "other.cpp", "bridge.cppm", "api.cppm")
            flags = ("--semantic-module=api", *sources)
            self.build("--semantic-module=typo", *sources, failure="no source provider")
            first = self.build(*flags, result=42)
            api = Path(first["api.cppm"]["interface"])
            saved = api.read_bytes()
            self.assertEqual(json.loads(saved)["format"], "cfcpp.semantic/1")
            self.write("api.cppm", code.replace("40", "41"))
            rebuilt = self.build(*flags, result=43)
            self.assertEqual(self.compiled(rebuilt), {"api.cppm"})
            self.assertEqual(api.read_bytes(), saved)
            self.write("api.cppm", code.replace("int", "long"))
            chain = set(sources) - {"other.cpp"}
            self.assertEqual(self.compiled(self.build(*flags, result=42)), chain)
            self.write("api.cppm", code.replace("int value(){return 40;}",
                                                "inline int value(){int x=40; while(x>40) --x; return x;}"))
            self.build(*flags, failure="semantic-only")
            self.write("api.cppm", code.replace("int", "long"))
            self.assertEqual(self.compiled(self.build(*flags, result=42)), set())
            for args in (sources, flags):
                switched = self.build(*args, result=42)
                self.assertEqual(self.compiled(switched), chain)
                self.assertEqual(switched["api.cppm"]["reasons"], ["image"])

        def test_semantic_objects(self):
            source = """export module config;
export constinit int state = 40;
export constexpr int amount = 2;
"""
            self.write("config.cppm", source)
            self.write("bridge.cppm", "export module bridge;\nexport import config;")
            self.write("main.cpp", "import bridge;\nconstexpr int n=amount; int main(){return state+n;}")
            self.write("other.cpp", "int unrelated(){return 1;}")
            sources = ("main.cpp", "other.cpp", "bridge.cppm", "config.cppm")
            flags = ("--semantic-module=config", "--semantic-module=bridge", *sources)
            first = self.build(*flags, result=42)
            api = Path(first["config.cppm"]["interface"])
            saved = api.read_bytes()
            source = source.replace("40", "41")
            self.write("config.cppm", source)
            self.assertEqual(self.compiled(self.build(*flags, result=43)), {"config.cppm"})
            self.assertEqual(api.read_bytes(), saved)
            self.write("config.cppm", source.replace("= 2", "= 3"))
            changed = self.build(*flags, result=44)
            self.assertEqual(self.compiled(changed), set(sources) - {"other.cpp"})
            self.assertNotEqual(api.read_bytes(), saved)
            self.assertEqual(self.compiled(self.build(*flags, result=44)), set())

        def test_semantic_aggregate_constant(self):
            code = """export module table;
export struct Cell { int count; bool valid; };
export constexpr Cell rows[] = {{2, true}, {40, false}};
"""
            self.write("table.cppm", code)
            self.write("main.cpp", """import table;
constexpr int size = rows[0].count + rows[1].count;
int main(){return size;}""")
            self.write("other.cpp", "int unrelated(){return 1;}")
            flags = ("--semantic-module=table", "table.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("table.cppm", code.replace("{40,", "{39,"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"table.cppm", "main.cpp"})
            self.assertIn("imports", report["main.cpp"]["reasons"])

        def test_semantic_address(self):
            code = """export module storage;
export int left = 20;
export int right = 20;
export constexpr int *selected = &left;
"""
            self.write("storage.cppm", code)
            self.write("main.cpp", """import storage;
constexpr int extra = selected == &left ? 22 : 21;
int main(){return *selected + extra;}""")
            self.write("other.cpp", "int unrelated(){return 1;}")
            flags = ("--semantic-module=storage", "storage.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("storage.cppm", code.replace("&left", "&right"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"storage.cppm", "main.cpp"})
            self.assertEqual(self.compiled(self.build(*flags, result=41)), set())

        def test_semantic_class_template(self):
            code = """export module boxes;
export template<class T, int N> struct Box { T cells[N + 1]; };
"""
            self.write("boxes.cppm", code)
            self.write("main.cpp", "import boxes;\nint main(){return sizeof(Box<char, 41>);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=boxes", "boxes.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("boxes.cppm", code.replace("N + 1", "N + 2"))
            report = self.build(*flags, result=43)
            self.assertEqual(self.compiled(report), {"boxes.cppm", "main.cpp"})

        def test_semantic_integral_template(self):
            code = """export module flags;
export template<class T, unsigned N, bool Extra = (N > 2u)>
struct Bucket { T cells[N + Extra]; };
"""
            self.write("flags.cppm", code)
            self.write("main.cpp", "import flags;\nint main(){return sizeof(Bucket<char, 41u>);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=flags", "flags.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("flags.cppm", code.replace("N > 2u", "N > 50u"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"flags.cppm", "main.cpp"})

        def test_semantic_concrete_specialization(self):
            code = """export module pair_api;
export template<class T, int N = 2> struct Pair { T items[N]; };
export int sum(const Pair<int, 2> &p) { return p.items[0] + p.items[1]; }
"""
            self.write("pair_api.cppm", code)
            self.write("main.cpp", "import pair_api;\nint main(){return sum({{20, 22}});}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=pair_api", "pair_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("pair_api.cppm", code.replace("p.items[0] + p.items[1]", "p.items[0] + p.items[1] + 1"))
            report = self.build(*flags, result=43)
            self.assertEqual(self.compiled(report), {"pair_api.cppm"})

        def test_semantic_nonconst_member_init(self):
            code = """export module nc_api;
export int base_v = 40;
export int step() { return 2; }
export struct Cfg { int total = base_v + step(); };
"""
            self.write("nc_api.cppm", code)
            self.write("main.cpp", "import nc_api;\nint main(){Cfg c{}; return c.total;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=nc_api", "nc_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("nc_api.cppm", code.replace("return 2;", "return 1;"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"nc_api.cppm"})
            self.write("nc_api.cppm",
                       code.replace("return 2;", "return 1;").replace(
                           "base_v + step();", "base_v + step() + 1;"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report), {"nc_api.cppm", "main.cpp"})

        def test_semantic_nonconst_aggregate_init(self):
            code = """export module nca_api;
export int g = 10;
export int bump(int v) { return v + g; }
export struct Pair { int a; int b; };
export struct Agg { int x = 12; int arr[2] = {x, bump(x)}; Pair p = {g, arr[0]}; };
"""
            code = code.replace("arr[0]", "x")
            self.write("nca_api.cppm", code)
            self.write(
                "main.cpp",
                "import nca_api;\nint main(){Agg a{}; return a.arr[1] + a.p.a - 2;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=nca_api", "nca_api.cppm", "main.cpp",
                     "other.cpp")
            self.build(*flags, result=30)
            self.write("nca_api.cppm", code.replace("v + g", "v + g + 12"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report), {"nca_api.cppm"})
            self.write(
                "nca_api.cppm",
                code.replace("v + g", "v + g + 12").replace(
                    "{x, bump(x)}", "{x + 1, bump(x)}"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report), {"nca_api.cppm", "main.cpp"})

        def test_semantic_fn_types(self):
            code = """export module sfn_api;
export using Op = int(int);
int step(int x) { return x + 2; }
export int apply(Op *f, int x) { return f ? f(x) : step(x); }
"""
            self.write("sfn_api.cppm", code)
            self.write("main.cpp",
                       "import sfn_api;\nint main(){return apply(nullptr, 40);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=sfn_api", "sfn_api.cppm", "main.cpp",
                     "other.cpp")
            self.build(*flags, result=42)
            self.write("sfn_api.cppm", code.replace("x + 2", "x + 1"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"sfn_api.cppm"})

        def test_semantic_using(self):
            code = """export module suse_api;
namespace detail {
export int base = 2;
export int add(int x) { return x + base; }
}
namespace api {
export using detail::add;
}
"""
            self.write("suse_api.cppm", code)
            self.write("main.cpp",
                       "import suse_api;\nint main(){return api::add(40);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=suse_api", "suse_api.cppm", "main.cpp",
                     "other.cpp")
            self.build(*flags, result=42)
            self.write("suse_api.cppm", code.replace("x + base", "x + base - 1"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"suse_api.cppm"})

        def test_semantic_template_aggregate_init(self):
            code = """export module tai_api;
export int offset = 10;
export int shift(int x) { return x + offset; }
export template <int N = 6> struct Box {
  int lead = N;
  int vals[2] = {lead, shift(N)};
};
"""
            self.write("tai_api.cppm", code)
            self.write("main.cpp",
                       "import tai_api;\nint main(){Box<> b{};return b.vals[0]+b.vals[1]+20;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=tai_api", "tai_api.cppm", "main.cpp",
                     "other.cpp")
            self.build(*flags, result=42)
            self.write("tai_api.cppm",
                       code.replace("x + offset", "x + offset - 1"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"tai_api.cppm"})
            self.write("tai_api.cppm",
                       code.replace("x + offset", "x + offset - 1").replace(
                           "{lead, shift(N)}", "{lead + 1, shift(N)}"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report),
                             {"tai_api.cppm", "main.cpp"})

        def test_semantic_default_args(self):
            code = """export module defargs_api;
export int g = 10;
export int step() { return 2; }
export int sum(int a, int b = 30, int c = step()) { return a + b + c; }
"""
            self.write("defargs_api.cppm", code)
            self.write("main.cpp",
                       "import defargs_api;\nint main(){return sum(10);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=defargs_api", "defargs_api.cppm",
                     "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("defargs_api.cppm", code.replace("return 2;", "return 1;"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"defargs_api.cppm"})
            self.write("defargs_api.cppm",
                       code.replace("return 2;", "return 1;").replace(
                           "b = 30", "b = 31"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report),
                             {"defargs_api.cppm", "main.cpp"})

        def test_semantic_namespaces(self):
            code = """export module sns_api;
export namespace api {
inline namespace v2 {
int compute(int x) { return x + 22; }
}
}
export namespace current = api::v2;
"""
            self.write("sns_api.cppm", code)
            self.write("main.cpp",
                       "import sns_api;\nint main(){return current::compute(20);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=sns_api", "sns_api.cppm", "main.cpp",
                     "other.cpp")
            self.build(*flags, result=42)
            self.write("sns_api.cppm", code.replace("x + 22", "x + 21"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"sns_api.cppm"})

        def test_semantic_structural_nonagg(self):
            code = """export module snonagg_api;
export struct Empty {};
export struct Base { int bx; constexpr Base(int x) : bx(x) {} };
export struct Val : Empty, Base {
  int y;
  constexpr Val(int x, int y) : Base(x), y(y) {}
  int total() const;
};
int Val::total() const { return bx + y; }
export template<Val V> struct Tag { int extra = 2; };
export using Tag40 = Tag<Val{18, 22}>;
"""
            self.write("snonagg_api.cppm", code)
            self.write(
                "main.cpp",
                "import snonagg_api;\nint main(){Val v{18, 22}; Tag40 t{}; return v.total() + t.extra;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=snonagg_api", "snonagg_api.cppm",
                     "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("snonagg_api.cppm",
                       code.replace("bx + y", "bx + y - 1"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"snonagg_api.cppm"})
            self.write(
                "snonagg_api.cppm",
                code.replace("bx + y", "bx + y - 1").replace(
                    "extra = 2", "extra = 3"))
            report = self.build(*flags, result=42)
            self.assertEqual(self.compiled(report),
                             {"snonagg_api.cppm", "main.cpp"})

        def test_semantic_structural_union_templates(self):
            code = """export module stu_api;
export union Val { int i; double d; };
export template<Val V> struct Tag { int b = 2; };
export using T = Tag<Val{.i = 40}>;
"""
            self.write("stu_api.cppm", code)
            self.write("main.cpp", "import stu_api;\nint main(){T t{}; return 40 + t.b;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=stu_api", "stu_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("stu_api.cppm", code.replace("int b = 2;", "int b = 1;"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"stu_api.cppm", "main.cpp"})

        def test_semantic_structural_templates(self):
            code = """export module st_api;
export struct Pt { int x; int y; };
export template<Pt P> struct Box { int d = 2; };
export using B = Box<Pt{20, 22}>;
"""
            self.write("st_api.cppm", code)
            self.write("main.cpp", "import st_api;\nint main(){B b{}; return 40 + b.d;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=st_api", "st_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("st_api.cppm", code.replace("int d = 2;", "int d = 1;"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"st_api.cppm", "main.cpp"})

        def test_semantic_ptr_ref_templates(self):
            code = """export module pr_api;
export int base_val = 40;
export template<const int *P = nullptr> struct PTag { int d = 2; };
export template<int &R> struct RTag { int e = 2; };
export using BP = PTag<&base_val>;
export using BR = RTag<base_val>;
"""
            self.write("pr_api.cppm", code)
            self.write("main.cpp", "import pr_api;\nint main(){BP p{}; BR r{}; return base_val + p.d + r.e - 2;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=pr_api", "pr_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("pr_api.cppm", code.replace("int d = 2;", "int d = 1;"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"pr_api.cppm", "main.cpp"})

        def test_semantic_self_defaults(self):
            code = """export module self_api;
export struct Seq { int a = 10; int b = a + 32; };
export template<int N = 10> struct TSeq { int x = N; int y = this->x + 32; };
"""
            self.write("self_api.cppm", code)
            self.write("main.cpp", "import self_api;\nint main(){Seq s{}; TSeq<> t{}; return s.b == t.y ? s.b : 1;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=self_api", "self_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("self_api.cppm", code.replace("a + 32", "a + 31").replace("this->x + 32", "this->x + 31"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"self_api.cppm", "main.cpp"})

        def test_semantic_nonintegral_template(self):
            code = """export module ni_api;
export enum class Level : int { Low = 10, High = 30 };
export template<double X = 1.5, Level L = Level::High> struct Item { double v = X; Level l = L; };
"""
            self.write("ni_api.cppm", code)
            self.write("main.cpp", "import ni_api;\nint main(){Item<> x{}; return static_cast<int>(x.v * 8.0) + static_cast<int>(x.l);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=ni_api", "ni_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("ni_api.cppm", code.replace("High = 30", "High = 29"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"ni_api.cppm", "main.cpp"})

        def test_semantic_enums(self):
            code = """export module enum_api;
export enum class Color : unsigned char { Red = 1, Blue = 41 };
export int get(Color c){return static_cast<int>(c);}
"""
            self.write("enum_api.cppm", code)
            self.write("main.cpp", "import enum_api;\nint main(){return get(Color::Red) + get(Color::Blue);}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=enum_api", "enum_api.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("enum_api.cppm", code.replace("Blue = 41", "Blue = 40"))
            report = self.build(*flags, result=41)
            self.assertEqual(self.compiled(report), {"enum_api.cppm", "main.cpp"})

        def test_semantic_member_defaults(self):
            code = """export module cfg_defaults;
export struct Settings { int value = 42; };
export template<class T, int N = 40> struct Item { T x{}; int count = N + 2; };
"""
            self.write("cfg_defaults.cppm", code)
            self.write("main.cpp", "import cfg_defaults;\nint main(){Settings s{}; Item<int> it{}; return s.value == it.count ? s.value : 1;}")
            self.write("other.cpp", "int unused(){return 0;}")
            flags = ("--semantic-module=cfg_defaults", "cfg_defaults.cppm", "main.cpp", "other.cpp")
            self.build(*flags, result=42)
            self.write("cfg_defaults.cppm", code.replace("N + 2", "N + 3"))
            report = self.build(*flags, result=1)
            self.assertEqual(self.compiled(report), {"cfg_defaults.cppm", "main.cpp"})

        def test_semantic_layout(self):
            code = """export module schema;
export struct Row { int key; int value; };
export int get(const Row &r){return r.value;}"""
            self.write("schema.cppm", code)
            self.write("box.cppm", "export module box;\nexport import schema;\n"
                       "export struct Box { Row r; };")
            self.write("main.cpp", "import box;\nint main(){Box b{{2,26}}; "
                       "return get(b.r)+sizeof(Box);}")
            self.write("other.cpp", "void unrelated(){}")
            sources = ("schema.cppm", "box.cppm", "main.cpp", "other.cpp")
            flags = ("--semantic-module=schema", "--semantic-module=box", *sources)
            self.assertEqual(self.compiled(self.build(*flags, result=34)), set(sources))
            self.write("schema.cppm", code.replace("r.value", "r.value + 1"))
            self.assertEqual(self.compiled(self.build(*flags, result=35)), {"schema.cppm"})
            self.write("schema.cppm", code.replace("int key", "long long key"))
            self.assertEqual(self.compiled(self.build(*flags, result=42)),
                             set(sources) - {"other.cpp"})
            self.assertEqual(self.compiled(self.build(*flags, result=42)), set())

        def test_semantic_template_defaults(self):
            source = """export module schema;
template<class T, class U = int> using Select = U;
export template<class T> using Item = Select<T>;
export int offset(){return 34;}"""
            self.write("schema.cppm", source)
            self.write("box.cppm", "export module box;\nexport import schema;\n"
                       "export template<class T> using Field = Item<T>;")
            self.write("main.cpp", "import box;\nint main(){return offset()+sizeof(Field<void>);}")
            self.write("other.cpp", "void unrelated(){}")
            sources = ("schema.cppm", "box.cppm", "main.cpp", "other.cpp")
            flags = ("--semantic-module=schema", "--semantic-module=box", *sources)
            first = self.build(*flags, result=38)
            schema = Path(first["schema.cppm"]["interface"])
            before = json.loads(schema.read_text())
            self.write("schema.cppm", source.replace("34", "35"))
            self.assertEqual(self.compiled(self.build(*flags, result=39)), {"schema.cppm"})
            # A hidden default participates even if no public name changed.
            self.write("schema.cppm", source.replace("U = int", "U = double"))
            self.assertEqual(self.compiled(self.build(*flags, result=42)),
                             set(sources) - {"other.cpp"})
            after = json.loads(schema.read_text())
            self.assertEqual(before["exports"], after["exports"])
            self.assertNotEqual(before["units"], after["units"])
            self.assertEqual(self.compiled(self.build(*flags, result=42)), set())

        def test_semantic_array_bound(self):
            source = """export module grid;
template<class T, int N, int M = N + 1> using Buffer = T[M];
export template<int N> using Batch = Buffer<char, N>;"""
            self.write("grid.cppm", source)
            self.write("layout.cppm", "export module layout;\nexport import grid;\n"
                       "export template<int N = 20> using View = Batch<N * 2>;")
            self.write("main.cpp", "import layout;\nint main(){return sizeof(View<>);}")
            self.write("other.cpp", "void unrelated(){}")
            sources = ("grid.cppm", "layout.cppm", "main.cpp", "other.cpp")
            flags = ("--semantic-module=grid", "--semantic-module=layout", *sources)
            first = self.build(*flags, result=41)
            grid = Path(first["grid.cppm"]["interface"])
            before = json.loads(grid.read_text())
            self.write("grid.cppm", source.replace("N + 1", "N + 2"))
            self.assertEqual(self.compiled(self.build(*flags, result=42)),
                             set(sources) - {"other.cpp"})
            after = json.loads(grid.read_text())
            self.assertEqual(before["exports"], after["exports"])
            self.assertNotEqual(before["units"], after["units"])
            self.assertEqual(self.compiled(self.build(*flags, result=42)), set())

        def test_definition_indexes(self):
            header = "template<class T = int> struct Inner;\n" \
                     "template<class U = Inner<>> struct Box;\n" \
                     "inline int read(){return sizeof(Box<>*) ? 21 : 0;}\n"
            self.write("main.cpp", header + "int other(); int main(){return read()+other();}")
            other = header + "int other(){return read();}"
            source = self.write("other.cpp", other)
            sources = ["main.cpp", "other.cpp"]
            first = self.build(*sources, result=42)
            self.assertEqual(self.compiled(first), set(sources))
            paths = [self.root / "cache/units.json", self.root / "app"]
            for unit in first.values():
                paths.extend([Path(unit["definitions"]), Path(unit["object"])])
            saved = [p.read_bytes() for p in paths]
            self.assertFalse(self.compiled(self.build(*sources)))
            source.write_text(other.replace("T = int", "T = signed int") + "\n")
            # Both a compile-only build and a requested link must compare
            # against the unchanged unit and leave the last good set intact.
            for result in (None, 42):
                self.build(*sources, result=result, failure="E.odr.ifndr.default")
                self.assertEqual([p.read_bytes() for p in paths], saved)
            source.write_text(other + "\n")
            self.assertFalse(self.compiled(self.build(*sources, result=42)))
            summary = Path(first["other.cpp"]["definitions"])
            summary.write_text("{}")
            repaired = self.build(*sources, result=42)
            self.assertEqual(self.compiled(repaired), {"other.cpp"})
            self.assertEqual(repaired["other.cpp"]["reasons"], ["definitions"])
            self.assertEqual(summary.read_bytes(), saved[paths.index(summary)])

        def test_definitions_across_implementation_units(self):
            self.write("lib.cppm", "export module lib; export inline int value(){return 21;}")
            self.write("one.cpp", "module lib; inline int duplicate(){return value();}")
            self.write("two.cpp", "module lib; inline int duplicate(){return value();}")
            self.build("lib.cppm", "one.cpp")
            self.build("lib.cppm", "one.cpp", "two.cpp", failure="E.odr.ifndr.module")
            self.assertFalse(self.compiled(self.build("lib.cppm", "one.cpp")))

        def test_module_tree(self):
            # Four edges from a leaf to the root. A private definition
            # changes the linked program without changing any importer.
            for i in range(1, 31):
                left, right = 2 * i, 2 * i + 1
                imports, expr = "", "1"
                if i < 16:
                    imports = f"import tree.n{left};\nimport tree.n{right};\n"
                    expr = f"value{left}()+value{right}()"
                self.write(f"{i}.cppm", f"export module tree.n{i};\n{imports}"
                           f"export int value{i}(){{return {expr};}}")
            provider = self.write("31.cppm", "export module tree.n31;\nexport int value31();\n"
                                  "module :private;\nint value31(){return 1;}")
            self.write("main.cpp", "import tree.n1;\nint main(){return value1()+26;}")
            sources = ["main.cpp", *(f"{i}.cppm" for i in range(1, 32))]
            first = self.build(*sources, result=42)
            self.assertEqual(self.compiled(first), set(sources))
            self.assertFalse(self.compiled(self.build(*sources, result=42)))
            image = Path(first["31.cppm"]["interface"])
            saved = image.read_bytes()
            self.assertEqual(json.loads(saved)["format"], "cfcpp.import/1")
            provider.write_text(provider.read_text().replace("return 1;", "return 2;"))
            self.assertEqual(self.compiled(self.build(*sources, result=43)), {"31.cppm"})
            self.assertEqual(image.read_bytes(), saved)
            self.write("30.cppm", "export module tree.n30;\nexport int value30(){return 2;}")
            changed = self.build(*sources, result=44)
            self.assertEqual(self.compiled(changed),
                             {"main.cpp", "1.cppm", "3.cppm", "7.cppm", "15.cppm", "30.cppm"})

        def test_conditional_and_header_inputs(self):
            self.write("main.cpp", 'import "outer.hpp";\nint main(){ return number(); }')
            self.write("outer.hpp", 'import "inner.hpp";\ninline int number(){ return answer(); }')
            self.write("inner.hpp", '#include "value.h"\n#if __has_include("extra.h")\n'
                       'inline int answer(){ return N + 1; }\n#else\n'
                       'inline int answer(){ return N; }\n#endif')
            self.write("value.h", "#define N 40")
            self.build("main.cpp", result=40)
            self.assertFalse(self.compiled(self.build("main.cpp", result=40)))
            self.write("value.h", "#define N 41")
            self.assertEqual(self.compiled(self.build("main.cpp", result=41)), {"main.cpp"})
            self.write("extra.h", "")
            change = self.build("main.cpp", result=42)
            self.assertIn("scan", change["main.cpp"]["reasons"])
            self.assertFalse(self.compiled(self.build("main.cpp", result=42)))

        def test_external_provider(self):
            self.write("main.cpp", 'import "header.hpp";\nint main(){return value();}')
            self.write("header.hpp", 'import lib;\ninline int value(){return answer(2);}')
            self.write("extra.cpp", "int independent(){return 0;}")
            def provide(n):
                self.write("lib.cppm", "export module lib;\n"
                           f"export template<class T> T answer(T x){{return x + {n};}}")
                subprocess.run([Path(binary) / "cfcpp", "-std=c++23", "--module-output", "lib.cfmi",
                                "-c", "lib.cppm", "-o", "lib.o"], cwd=self.root, check=True, timeout=timeout)

            args = ["--module-file", "lib=lib.cfmi", "extra.cpp", "main.cpp"]
            provide(40)
            self.build(*args, result=42)
            self.assertFalse(self.compiled(self.build(*args, result=42)))
            provide(41)
            report = self.build(*args, result=43)
            self.assertEqual(self.compiled(report), {"main.cpp"})
            self.assertEqual(report["main.cpp"]["reasons"], ["imports"])
            self.build(*args, "lib.cppm", failure="duplicate provider")

        def test_builtin_inputs(self):
            self.write("main.cpp", "int n(); int main(){return n()+__TIME__[7]-'0';}")
            self.write("n.cpp", "int n(){return BASE;}")
            args = ["-DBASE=40", "main.cpp", "n.cpp"]
            with patch.dict(os.environ, SOURCE_DATE_EPOCH="2"):
                self.build(*args, result=42)
                self.assertFalse(self.compiled(self.build(*args, result=42)))
            with patch.dict(os.environ, SOURCE_DATE_EPOCH="3"):
                report = self.build(*args, result=43)
                self.assertEqual(self.compiled(report), {"main.cpp"})
                self.assertEqual(report["main.cpp"]["reasons"], ["scan"])
                changed = self.build(*args, "-UBASE", "-DBASE=39", result=42)
                self.assertEqual(self.compiled(changed), {"main.cpp", "n.cpp"})
                self.assertIn("options", changed["n.cpp"]["reasons"])

        def test_resource_query(self):
            self.write("main.cpp", '#if __has_embed("data") == __STDC_EMBED_EMPTY__\n'
                       'int main(){return 0;}\n#elif __has_embed("data")\n'
                       'int main(){return 1;}\n#else\nint main(){return 2;}\n#endif')
            args = ["-std=c++26", "main.cpp"]
            self.build(*args, result=2)
            data = self.root / "data"
            data.touch()
            empty = self.build(*args, result=0)
            self.assertIn("scan", empty["main.cpp"]["reasons"])
            data.write_bytes(b"x")
            full = self.build(*args, result=1)
            self.assertIn("scan", full["main.cpp"]["reasons"])
            # No #embed reads the bytes. A different nonempty resource
            # satisfies exactly the same queries and can reuse the object.
            data.write_bytes(b"new content")
            self.assertFalse(self.compiled(self.build(*args, result=1)))

        @unittest.skipUnless(os.name == "nt", "requires Windows file sharing")
        def test_publish_open_executable(self):
            publish = runpy.run_path(str(SCRIPT))["publish"]
            old = self.write("app", "old")
            new = self.write("staged", "new")
            with old.open("r") as reader:
                def release(delay):
                    self.assertEqual(reader.read(), "old\n")
                    reader.close()

                with patch("time.sleep", side_effect=release) as wait:
                    publish(new, old)
                wait.assert_called_once()
            self.assertEqual(old.read_text(), "new\n")
            self.assertFalse(new.exists())

        def test_publish_failure(self):
            publish = runpy.run_path(str(SCRIPT))["publish"]
            for code in (5, 32, 33, 2, 112, None):
                with self.subTest(code=code):
                    error = OSError("cannot replace output")
                    if code is not None:
                        error.winerror = code
                    with patch("os.replace", side_effect=error) as replace, patch("time.sleep") as wait:
                        with self.assertRaises(OSError) as raised:
                            publish("staged", "app")
                    self.assertIs(raised.exception, error)
                    if code in (5, 32, 33):
                        self.assertGreater(wait.call_count, 0)
                        self.assertLessEqual(sum(c.args[0] for c in wait.call_args_list), 1)
                    else:
                        wait.assert_not_called()
                    self.assertEqual(replace.call_count, wait.call_count + 1)

        def test_failed_rebuild(self):
            provider = self.write("lib.cppm", "export module lib;\nexport int answer(){return 42;}")
            main = self.write("main.cpp", "import lib;\nint main(){return answer();}")
            sources = ["lib.cppm", "main.cpp"]
            first = self.build(*sources, result=42)
            paths = [self.root / "cache/units.json", self.root / "app",
                     Path(first["lib.cppm"]["interface"]), Path(first["lib.cppm"]["object"])]
            prior = [p.read_bytes() for p in paths]
            provider.write_text(provider.read_text().replace("42", "43"))
            main.write_text("import lib;\nint main(){return missing();}\n")
            self.build(*sources, result=43, failure="missing")
            self.assertEqual(prior, [p.read_bytes() for p in paths])
            main.write_text("import lib;\nint main(){return answer();}\n")
            self.build(*sources, result=43)

        def test_repair_cache(self):
            self.write("main.cpp", "int main(){return 42;}")
            first = self.build("main.cpp", result=42)["main.cpp"]
            obj = Path(first["object"])
            original = obj.read_bytes()
            obj.write_bytes(b"broken")
            self.assertEqual(self.build("main.cpp", result=42)["main.cpp"]["reasons"], ["object"])
            self.assertEqual(obj.read_bytes(), original)
            (self.root / "cache/units.json").write_text("{")
            self.assertEqual(self.build("main.cpp", result=42)["main.cpp"]["reasons"], ["new"])
            self.assertFalse(self.compiled(self.build("main.cpp", result=42)))

        def test_output_aliases(self):
            source = self.write("main.cpp", "int main(){return 42;}")
            first = self.build("main.cpp", result=42)["main.cpp"]
            for output, message in (("main.cpp", "overwrite a build input"),
                                    ("cache/units.json", "manifest"),
                                    ("cache/.lock", "overwrite the build lock"),
                                    ("cache", "expected an executable file path"),
                                    (first["object"], "overwrite another file"),
                                    (first["definitions"], "overwrite another file")):
                with self.subTest(output=output):
                    self.build("main.cpp", "-o", output, failure=message)
            self.assertEqual(source.read_text(), "int main(){return 42;}\n")
            self.assertFalse(self.compiled(self.build("main.cpp", result=42)))

        @unittest.skipUnless(os.name in ("posix", "nt"), "requires file locking")
        def test_concurrent_publishers(self):
            self.write("m.cppm", "export module m;\nexport int answer(){return 42;}")
            self.write("main.cpp", "import m;\nint main(){return answer();}")
            sources = ["main.cpp", "m.cppm"]
            with ThreadPoolExecutor(max_workers=2) as pool:
                runs = [pool.submit(self.build, *sources) for _ in range(2)]
                self.assertEqual(sorted(len(self.compiled(run.result())) for run in runs), [0, 2])
            self.assertFalse(self.compiled(self.build(*sources, result=42)))

        def test_import_graph(self):
            self.write("a.cppm", "export module a;\nimport b;")
            self.write("b.cppm", "export module b;\nimport a;")
            self.build("a.cppm", failure="without a provider")
            self.build("a.cppm", "b.cppm", failure="cyclic module imports")
            self.write("b.cppm", "export module a;")
            self.build("a.cppm", "b.cppm", failure="duplicate provider")

    return Incremental
