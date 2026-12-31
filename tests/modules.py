"""Check module artifacts and the driver protocol separately from [module] cases."""
import copy
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest


def module_suite(tool):
    class Modules(unittest.TestCase):
        def setUp(self):
            root = tempfile.TemporaryDirectory(prefix="cfcpp-modules-")
            self.addCleanup(root.cleanup)
            self.path = Path(root.name)
            self.sources = Path(__file__).resolve().parent / "conformance/cases/modules"

        def write(self, name, text):
            (self.path / name).write_text(text + "\n")

        def fixture(self, name):
            relative = name if name.endswith(".cpp") else "units/" + name
            self.write(name, (self.sources / relative).read_text())

        def invoke(self, name, *args, **kwargs):
            return tool(name, *args, cwd=self.path, **kwargs)

        def diagnostic(self, code, *args):
            problem = json.loads(self.invoke("", "--json", *args, ok=False))
            self.assertEqual((problem["severity"], problem["code"]), ("error", code))
            return problem

        def check_result(self, *args, expected=42):
            result = json.loads(self.invoke("", "--run", "--json", *args))
            self.assertEqual((result["result"], result["stdout"], result["stderr"]),
                             (expected, "", ""))

        def test_semantic_enumerator_access(self):
            source = """export module api;
export enum class Colour { blue = 2 };
export struct Base {
protected:
  enum Value { number = 40 };
};
export struct Hidden { private: using enum Colour; };
export struct Shown { using enum Colour; };
export struct Secret { private: enum Local { code = 7 }; };
"""
            self.write("use.cpp", """import api;
struct Derived : Base {
  static int value() { return number; }
};
int main() {
  static_assert(Shown::blue == Colour::blue);
  return Derived::value() + int(Shown::blue);
}""")
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = ("--target=vm", f"-std=c++{year}")
                    self.write("api.cppm", source)
                    self.check_result(*flags, "api.cppm", "use.cpp")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "api.cppm", "-o", "api.cfmi")
                    unit = json.loads((self.path / "api.cfmi").read_text())["units"][0]
                    self.assertIn("declarations", unit)
                    self.assertNotIn("tokens", unit)
                    (self.path / "api.cppm").unlink()
                    use = (*flags, "--module-file=api.cfmi")
                    self.check_result(*use, "use.cpp")
                    for name in ("Base::number", "Secret::code", "Hidden::blue"):
                        with self.subTest(member=name):
                            self.write("bad.cpp", f"import api;\nint f(){{ return int({name}); }}")
                            self.diagnostic("E.member.access", *use, "-fsyntax-only", "bad.cpp")

        def test_semantic_assignment_using(self):
            source = """export module api;
export struct Base { int n; };
export struct Direct : Base { using Base::operator=; int extra; };
export struct Hidden : Base { private: using Base::operator=; };
export template<class T> struct View : T {
  using T::operator=;
  int extra;
};
export template<class T> struct Operators : T {
  using T::operator();
  using T::operator[];
  using T::operator+=;
};
"""
            self.write("use.cpp", """import api;
struct Counter {
  int n;
  int operator()(int x) const { return n + x; }
  int operator[](int x) const { return n - x; }
  void operator+=(int x) { n += x; }
};
int main() {
  Base src{18};
  Direct d{{0}, 2};
  View<Base> v{{0}, 3};
  Base &(Base::*op)(const Base &) = &View<Base>::operator=;
  Base &(Base::*other)(const Base &) = &Direct::operator=;
  if (op != other || &(d = src) != &d) return 1;
  (v.*op)(src);
  Operators<Counter> c{{2}};
  c += 1;
  if (c(1) != 4 || c[2] != 1) return 2;
  return d.n + d.extra + v.n + v.extra + c[2];
}""")
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = ("--target=vm", f"-std=c++{year}")
                    self.write("api.cppm", source)
                    self.check_result(*flags, "api.cppm", "use.cpp")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "api.cppm", "-o", "api.cfmi")
                    unit = json.loads((self.path / "api.cfmi").read_text())["units"][0]
                    self.assertIn("declarations", unit)
                    self.assertNotIn("tokens", unit)
                    (self.path / "api.cppm").unlink()
                    use = (*flags, "--module-file=api.cfmi")
                    self.check_result(*use, "use.cpp")
                    for statement, code in (
                            ("void f(Hidden& h, Base b){ h=b; }", "E.member.access"),
                            ("struct A{const int n;}; void f(View<A>& v,A x){v=x;}",
                             "E.overload.deleted"),
                            ("struct Missing{}; Operators<Missing> op;", "E.sema")):
                        self.write("bad.cpp", "import api;\n" + statement)
                        self.diagnostic(code, *use, "-fsyntax-only", "bad.cpp")
            # A fresh importer sees only the object and the declarations.
            targets = (("x86_64-windows-gnu", "x86_64-windows-msvc")
                       if os.name == "nt" else (None,))
            for target in targets:
                flags = ("--target=" + target,) if target else ()
                with self.subTest(target=target):
                    self.write("api.cppm", source)
                    self.invoke("", *flags, "-std=c++20", "-c", "api.cppm",
                                "--module-semantic-only", "--module-output=api.cfmi",
                                "-o", "api.o")
                    (self.path / "api.cppm").unlink()
                    self.invoke("", *flags, "-std=c++20", "-O2", "--module-file=api.cfmi",
                                "-c", "use.cpp", "-o", "use.o")
                    self.invoke("", *flags, "api.o", "use.o", "-o", "use.exe")
                    self.assertEqual(subprocess.run([self.path / "use.exe"],
                                                    timeout=15).returncode, 42)

        def test_member_instantiation_boundaries(self):
            prefix = """export module handles;
struct Key;
template<class T> struct View {
  int read() { return T{}.value; }
};
int read_key(View<Key>& view) { return view.read(); }
"""
            complete = "struct Key { int value = 42; };\n"
            client = "export int answer() { View<Key> view; return read_key(view); }\n"
            private = "module :private;\n"
            self.write("use.cpp", "import handles;\nint main(){return answer();}")
            for year in (20, 23, 26):
                flags = ("--target=vm", f"-std=c++{year}")
                with self.subTest(year=year):
                    # The final point for an interface precedes its private fragment.
                    self.write("handles.cppm", prefix + client + complete + private)
                    self.check_result(*flags, "handles.cppm", "use.cpp")
                    self.write("handles.cppm", prefix + client + private + complete)
                    error = self.diagnostic("E.sema", *flags, "--precompile", "handles.cppm")
                    self.assertEqual(error["location"],
                                     {"file": "handles.cppm", "line": 4, "column": 24})
                    self.write("handles.cppm", prefix + client)
                    self.diagnostic("E.sema", *flags, "-fsyntax-only", "handles.cppm", "use.cpp")
                    # A request originating inside the private fragment can
                    # use a class completed in the same fragment.
                    self.write("handles.cppm", "export module handles;\nexport int answer();\n" +
                               private + prefix.split("\n", 1)[1] + client.removeprefix("export ") +
                               complete)
                    self.check_result(*flags, "handles.cppm", "use.cpp")

        def test_function_instantiation_boundaries(self):
            prefix = """export module fields;
struct Key {};
template<class T> struct Traits;
template<class T> int read() { return Traits<T>::value; }
"""
            use = "int answer() { return read<Key>(); }\n"
            complete = "template<> struct Traits<Key> { static constexpr int value = 42; };\n"
            private = "module :private;\n"
            self.write("use.cpp", "import fields;\nint main(){return answer();}")
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = ("--target=vm", f"-std=c++{year}")
                    interface = prefix + "export " + use
                    self.write("fields.cppm", interface + complete + private)
                    self.check_result(*flags, "fields.cppm", "use.cpp")
                    self.write("fields.cppm", interface + private + complete)
                    error = self.diagnostic("E.lookup.name", *flags, "--precompile", "fields.cppm")
                    self.assertIn("complete class", error["message"])
                    self.assertEqual(error["location"]["line"], 4)
                    self.assertEqual(error["notes"][0]["location"]["line"], 5)
                    self.write("fields.cppm", interface)
                    error = self.diagnostic("E.lookup.name", *flags, "-fsyntax-only",
                                            "fields.cppm", "use.cpp")
                    self.assertIn("complete class", error["message"])
                    self.write("fields.cppm", prefix + "export int answer();\n" +
                               private + use + complete)
                    self.check_result(*flags, "fields.cppm", "use.cpp")

        def test_imported_function_instantiation(self):
            source = """export module fields;
export template<class T> int read(T*) { return T::value; }
"""
            consumer = """import fields;
struct Use {
  struct Key;
  inline static int value = read((Key*)0);
  struct Key { static constexpr int value = 42; };
};
int main() { return Use::value; }
"""
            self.write("use.cpp", consumer)
            self.write("bad.cpp", consumer.replace(
                "struct Key { static constexpr int value = 42; };", ""))
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    flags = ("--target=vm", f"-std=c++{year}")
                    self.write("fields.cppm", source)
                    self.check_result(*flags, "fields.cppm", "use.cpp")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "fields.cppm", "-o", "fields.cfmi")
                    (self.path / "fields.cppm").unlink()
                    imported = (*flags, "--module-file=fields.cfmi")
                    self.check_result(*imported, "use.cpp")
                    self.diagnostic("E.lookup.name", *imported, "-fsyntax-only", "bad.cpp")

        def test_gnu_packed_layout(self):
            self.write("compact.cppm", """export module compact;
export struct Header { char tag; int n; } __attribute__((packed));
export template<class T> struct __attribute__((__packed__)) Block { char tag; T n; };
export template<class T> struct Tail { char tag; T n; } __attribute__((packed));
export inline constexpr Header sample{2, 40};""")
            self.write("use.cpp", """import compact;
struct Ordinary { char tag; int n; };
static_assert(sizeof(Header) == 5 && alignof(Header) == 1);
static_assert(sizeof(Block<int>) == 5 && sizeof(Tail<long long>) == 9);
static_assert(sizeof(Ordinary) == 8 && sample.n == 40);
int main() {
  Block<int> b[2]{};
  b[1].n = sample.n;
  Tail<long long> t{1, sample.tag};
  return b[1].n + int(t.n);
}""")
            flags = ("--target=vm", "-std=c++23")
            images = [self.invoke("", *flags, "--precompile", *options, "compact.cppm")
                      for options in ((), ("--module-semantic-only",))]
            (self.path / "compact.cppm").unlink()
            for image in images:
                self.write("compact.cfmi", image)
                self.check_result(*flags, "--module-file=compact.cfmi", "use.cpp")

        def test_packed_layout(self):
            self.write("packed.cppm", """export module packed;
#pragma pack(push, 1)
export struct Record { char tag; int value; };
export struct Envelope { char tag; union { int n; long long x; }; };
#pragma pack(push, 2)
export template<class T> struct Packet { char tag; T value; };
#pragma pack(pop)
#pragma pack(pop)
export struct Word { alignas(4) int n; };
export inline constexpr Record sample{1, 42};
export inline constexpr const int *address = &sample.value;""")
            self.write("use.cpp", """import packed;
#pragma pack(push, 1)
struct Use { char tag; Word word; };
#pragma pack(pop)
static_assert(sizeof(Record) == 5 && sizeof(Envelope) == 9);
static_assert(sizeof(Packet<long long>) == 10);
static_assert(sizeof(Use) == 8);
static_assert(*address == 42);
int main() {
  Record r{2, 10};
  Packet<long long> p{3, 20};
  Envelope e{};
  e.n = 12;
  return r.value + e.n + int(p.value) == *address ? *address : 1;
}""")
            flags = ("--target=vm", "-std=c++23")
            images = []
            for option in ((), ("--module-semantic-only",)):
                images.append(json.loads(self.invoke("", *flags, "--precompile", *option,
                                                     "packed.cppm")))
            (self.path / "packed.cppm").unlink()
            for image in images:
                self.write("packed.cfmi", json.dumps(image))
                self.check_result(*flags, "--module-file=packed.cfmi", "use.cpp")

            def reject(image):
                self.write("bad.cfmi", json.dumps(image))
                self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                "--module-file=bad.cfmi", "use.cpp")

            tokens = images[0]["units"][0]["tokens"]
            next(t for t in tokens if len(t) == 7)[6] = 3
            reject(images[0])
            for case in ("record", "end", "field", "union", "template", "alignment"):
                with self.subTest(case=case):
                    bad = copy.deepcopy(images[1])
                    d = bad["units"][0]["declarations"]
                    records = {r["name"]: r for r in d["records"]}
                    record = records["Record"]
                    if case == "record":
                        record["packing"] = 32
                    elif case == "end":
                        record["end_packing"] = 9
                    elif case == "field":
                        record["fields"][1]["packing"] = 0
                    elif case == "union":
                        records["Envelope"]["fields"][1]["fields"][0]["packing"] = -1
                    elif case == "template":
                        d["templates"][0]["record"]["fields"][1]["packing"] = 6
                    else:
                        del record["fields"][1]["packing"]
                    reject(bad)

        def test_nested_member_class_specialization(self):
            self.write("nested.cppm", """export module nested;
export template <class T = int> struct Outer {
  template <class U = T> struct Inner {
    static constexpr int value = 1;
    int read() const { return value; }
  };
};
template <> template <> struct Outer<int>::Inner<long> {
  static constexpr int value = 20;
  int read() const { return value; }
};
namespace api {
export template <class T = int> struct Box {
  template <class U = T> struct Cell {
    static constexpr int value = 2;
  };
};
}""")
            self.write("use.cpp", """import nested;
template <> template <> struct Outer<>::Inner<> {
  static constexpr int value = 10;
  int read() const { return value; }
};
namespace api {
template <> template <> struct Box<long>::Cell<short> {
  static constexpr int value = 11;
};
}
template struct Outer<short>::Inner<int>;
int main() {
  Outer<int>::Inner<long> a;
  Outer<>::Inner<> b;
  Outer<short>::Inner<int> c;
  return a.read() + b.read() + c.read() + api::Box<long>::Cell<short>::value;
}""")
            self.write("bad.cpp", """import nested;
namespace other {
template <> template <> struct api::Box<int>::Cell<long> {
  static constexpr int value = 42;
};
}""")
            for std in ("-std=c++20", "-std=c++23", "-std=c++26"):
                with self.subTest(std=std):
                    flags = ("--target=vm", std)
                    image = self.invoke("", *flags, "--precompile", "nested.cppm")
                    self.write("nested.cfmi", image)
                    self.check_result(*flags, "--module-file=nested.cfmi", "use.cpp")
                    self.diagnostic("E.template.scope", *flags, "-fsyntax-only",
                                    "--module-file=nested.cfmi", "bad.cpp")

        def test_injected_definition_index(self):
            flags = ("--target=vm", "-std=c++26", "-fsyntax-only")
            code = "E.odr.ifndr.injection"
            for suffix in ("annotation", "structural", "specialization", "empty", "written",
                           "description"):
                category = "language" if suffix == "description" else "diagnostics"
                base = self.sources.parent / category
                case = "odr-injection-" + suffix
                with self.subTest(case=case):
                    self.write("a.cpp", (base / "units" / (case + ".cc")).read_text())
                    self.write("b.cpp", (base / (case + ".cpp")).read_text())
                    for unit in ("a", "b"):
                        self.invoke("", *flags, unit + ".cpp", "--odr-output", unit + ".cfodr")
                    if category == "diagnostics":
                        direct = self.diagnostic(code, *flags, "a.cpp", "b.cpp")
                        (self.path / "a.cpp").unlink()
                        self.assertEqual(direct, self.diagnostic(code, *flags, "a.cfodr", "b.cpp"))
                        (self.path / "b.cpp").unlink()
                        self.assertEqual(direct, self.diagnostic(code, *flags, "a.cfodr", "b.cfodr"))
                        self.diagnostic(code, *flags, "b.cfodr", "a.cfodr")
                        continue
                    for unit in ("a", "b"):
                        (self.path / (unit + ".cpp")).unlink()
                    self.invoke("", *flags, "a.cfodr", "b.cfodr")
                    image = json.loads((self.path / "a.cfodr").read_text())
                    entry = image["definitions"]["type:Packet"]
                    self.assertEqual(len(entry["characteristic"]), 1)
                    for invalid in ([], [""], [42], "invalid"):
                        with self.subTest(invalid=invalid):
                            entry["characteristic"] = invalid
                            self.write("bad.cfodr", json.dumps(image))
                            self.diagnostic("E.odr.image", *flags, "bad.cfodr")

        def test_injection_replay_index(self):
            flags = ("--target=vm", "-std=c++26", "-fsyntax-only")
            self.fixture("injected_slot.cppm")
            self.invoke("", *flags, "injected_slot.cppm", "--odr-output=slot.cfodr")
            self.invoke("", "--target=vm", "-std=c++26", "--precompile",
                        "injected_slot.cppm", "-o", "slot.cfmi")
            (self.path / "injected_slot.cppm").unlink()
            self.write("use.cpp", "import injected_slot;\nint main() { return read(seed) + 3; }")
            self.invoke("", *flags, "--module-file=slot.cfmi", "use.cpp", "--odr-output=use.cfodr")
            (self.path / "use.cpp").unlink()
            self.invoke("", *flags, "slot.cfodr", "use.cfodr")
            for file, count in (("slot.cfodr", 1), ("use.cfodr", 0)):
                rows = json.loads((self.path / file).read_text())["definitions"]
                self.assertEqual(sum("characteristic" in row for row in rows.values()), count)

        def test_contract_definition_index(self):
            base = self.sources.parent / "diagnostics"
            for mode in ("ignore", "enforce"):
                flags = ("--target=vm", "-std=c++26", "-fsyntax-only",
                         "-fcontracts=" + mode)
                code = "E.odr.ifndr.lookup"
                for case in ("odr-contract-binding", "odr-member-contract"):
                    with self.subTest(mode=mode, case=case):
                        self.write("a.cpp", (base / "units" / (case + ".cc")).read_text())
                        self.write("b.cpp", (base / (case + ".cpp")).read_text())
                        direct = self.diagnostic(code, *flags, "a.cpp", "b.cpp")
                        for unit in ("a", "b"):
                            self.invoke("", *flags, unit + ".cpp", "--odr-output",
                                        unit + ".cfodr")
                            (self.path / (unit + ".cpp")).unlink()
                        self.assertEqual(direct, self.diagnostic(
                            code, *flags, "a.cfodr", "b.cfodr"))

                for ns in ("a", "b"):
                    self.write(ns + ".cpp",
                               f"namespace {ns} {{ bool check(int); }} "
                               f"using {ns}::check; "
                               "template<class T> int f(T x) pre(check(x)) { return x; } "
                               f"int test_{ns}() {{ return f(42); }}")
                self.diagnostic(code, *flags, "a.cpp", "b.cpp")

                body = "inline int f(const int n) { return n + 1; }"
                self.write("a.cpp", "int f(const int a) post(r: r > a);" + body)
                self.write("b.cpp", "int f(const int b) post(s: s > b);" + body)
                self.invoke("", *flags, "a.cpp", "b.cpp")
                self.write("b.cpp", "int f(const int b) post(s: s >= b);" + body)
                self.diagnostic("E.odr.ifndr.tokens", *flags, "a.cpp", "b.cpp")

        def test_definition_index(self):
            # Compare diagnoses for one job, a cached dependency and a
            # merge which no longer has access to either C++ source.
            base = self.sources.parent / "diagnostics"
            flags = ("--target=vm", "-std=c++23", "-fsyntax-only")
            for case, rule in [
                    ("different-class", "tokens"), ("different-return", "type"),
                    ("enum-value", "value"), ("constant-value", "lookup"),
                    ("template-dependent-call", "lookup"),
                    ("default-binding", "default"), ("default-third", "default"),
                    ("template-default-dependent", "lookup"),
                    ("nested-binding", "lookup"), ("nested-chain", "default"),
                    ("nested-function", "default"), ("nested-rename", "default"),
                    ("ctor-base", "constructor"), ("copy-member", "constructor"),
                    ("move-array", "constructor"), ("assign-named", "assignment")]:
                with self.subTest(case=case):
                    code = "E.odr.ifndr." + rule
                    self.write("one.cpp", (base / "units" / f"odr-{case}.cc").read_text())
                    self.write("two.cpp", (base / f"odr-{case}.cpp").read_text())
                    direct = self.diagnostic(code, *flags, "one.cpp", "two.cpp")
                    for name in ("one", "two"):
                        self.invoke("", *flags, f"{name}.cpp", "--odr-output", f"{name}.cfodr")
                    (self.path / "one.cpp").unlink()
                    mixed = self.diagnostic(code, *flags, "one.cfodr", "two.cpp")
                    (self.path / "two.cpp").unlink()
                    cached = self.diagnostic(code, *flags, "one.cfodr", "two.cfodr")
                    self.assertEqual(direct, mixed)
                    self.assertEqual(direct, cached)

        def test_named_module_definition_index(self):
            self.write("m.cppm", "export module M; export inline int id(){return 1;}")
            self.write("a.cpp", "module M; inline int local(){return id();}")
            self.write("b.cpp", "module M; inline int local(){return id();}")
            flags = ("-std=c++23", "-c")
            self.invoke("", *flags, "m.cppm", "--module-output=m.cfmi", "--module-import-only",
                        "-o", "m.o", "--odr-output=m.cfodr")
            for name in ("a", "b"):
                self.invoke("", *flags, f"{name}.cpp", "--module-file=M=m.cfmi",
                            "-o", f"{name}.o", f"--odr-output={name}.cfodr")
            # Importing id() does not give it a new definition.
            for name in ("m.cppm", "m.cfmi", "a.cpp", "b.cpp"):
                (self.path / name).unlink()
            self.invoke("", "-std=c++23", "-fsyntax-only", "m.cfodr", "a.cfodr")
            error = self.diagnostic("E.odr.ifndr.module", "-std=c++23", "-fsyntax-only",
                                    "m.cfodr", "a.cfodr", "b.cfodr")
            self.assertIn("local", error["message"])

        def test_definition_layout(self):
            flags = ("--target=vm", "-std=c++23", "-fsyntax-only")
            for case in ("size", "align", "offset", "template"):
                with self.subTest(case=case):
                    base = self.sources.parent / "diagnostics"
                    self.write("a.cpp", (base / "units" / f"odr-layout-{case}.cc").read_text())
                    self.write("b.cpp", (base / f"odr-layout-{case}.cpp").read_text())
                    direct = self.diagnostic("E.odr.layout", *flags, "a.cpp", "b.cpp")
                    if case == "offset":
                        self.assertIn("subobject 2 at byte 2", direct["message"])
                    for name in ("a", "b"):
                        self.invoke("", *flags, name + ".cpp", "--odr-output=" + name + ".cfodr")
                    (self.path / "a.cpp").unlink()
                    mixed = self.diagnostic("E.odr.layout", *flags, "a.cfodr", "b.cpp")
                    (self.path / "b.cpp").unlink()
                    saved = self.diagnostic("E.odr.layout", *flags, "a.cfodr", "b.cfodr")
                    self.assertEqual(direct, mixed)
                    self.assertEqual(direct, saved)

            self.write("a.cpp", "struct A { char tag; int n; };")
            self.invoke("", *flags, "a.cpp", "--odr-output=a.cfodr")
            image = json.loads((self.path / "a.cfodr").read_text())
            row = image["definitions"]["type:A"]
            layout = row.pop("layout")
            self.assertEqual(layout["fields"][1][0], 4)
            self.write("old.cfodr", json.dumps(image))
            self.invoke("", *flags, "old.cfodr", "a.cfodr")
            self.write("b.cpp", "#pragma pack(1)\nstruct A { char tag; int n; };")
            self.diagnostic("E.odr.layout", *flags, "old.cfodr", "a.cfodr", "b.cpp")
            for patch in (dict(size=0), dict(alignment=3), dict(base_size=99),
                          dict(fields=[[1]]), dict(fields=[[8, 0, 0, 0]]),
                          dict(fields=[[0, 64, 1, 0]]), dict(fields=[[0, 0, 0, 3]])):
                with self.subTest(patch=patch):
                    row["layout"] = {**layout, **patch}
                    self.write("bad.cfodr", json.dumps(image))
                    self.diagnostic("E.odr.image", *flags, "bad.cfodr")

        def test_definition_vbtable(self):
            self.write("a.cpp", """struct Root { int shared; };
struct Stamp { long long value; };
struct Arm : virtual Root { int arm; };
struct Joined : virtual Stamp, Arm { int payload; };""")
            flags = ("-std=c++23", "--target=x86_64-windows-msvc", "-fsyntax-only")
            self.invoke("", *flags, "a.cpp", "--odr-output=a.cfodr")
            self.invoke("", *flags, "a.cfodr", "a.cpp")
            image = json.loads((self.path / "a.cfodr").read_text())
            row = image["definitions"]["type:Joined"]
            layout = row["layout"]
            self.assertEqual(layout["vbtable"], [2, 1])
            self.assertEqual([f[3] for f in layout["fields"][:2]], [0, 0])
            fields = copy.deepcopy(layout["fields"])
            fields[1][3] = 8
            for patch in (dict(vbtable=1), dict(vbtable=[]), dict(vbtable=[1, 1]),
                          dict(vbtable=[0, 1]), dict(vbtable=[2, 3]),
                          dict(vbtable=[2, 1, 3]), dict(fields=fields)):
                with self.subTest(patch=patch):
                    row["layout"] = {**layout, **patch}
                    self.write("bad.cfodr", json.dumps(image))
                    self.diagnostic("E.odr.image", *flags, "bad.cfodr")
            row["layout"] = {**layout, "vbtable": [1, 2]}
            image["source"] = "b.cpp"
            self.write("b.cfodr", json.dumps(image))
            self.invoke("", *flags, "b.cfodr")
            self.diagnostic("E.odr.layout", *flags, "a.cfodr", "b.cfodr")

        def test_definition_empty_virtual_base(self):
            self.write("a.cpp", """struct Tag {};
struct Empty : Tag {};
struct Arm : virtual Empty { int n; };
struct Counter { int value; };
struct Joined : virtual Empty, virtual Counter { int m; };""")
            flags = ("-std=c++26", "--target=x86_64-windows-msvc", "-fsyntax-only")
            self.invoke("", *flags, "a.cpp", "--odr-output=a.cfodr")
            self.invoke("", *flags, "a.cfodr", "a.cpp")
            image = json.loads((self.path / "a.cfodr").read_text())
            row = image["definitions"]["type:Arm"]
            layout = row["layout"]
            self.assertEqual(layout["vbtable"], [1])
            self.assertEqual(layout["fields"][0][0], layout["size"])
            joined = image["definitions"]["type:Joined"]["layout"]
            self.assertEqual(joined["vbtable"], [1, 2])
            self.assertEqual(joined["fields"][0][0], joined["fields"][1][0])
            for change in ("ordinary", "overrun", "no-table"):
                with self.subTest(change=change):
                    altered = row["layout"] = copy.deepcopy(layout)
                    if change == "no-table":
                        del altered["vbtable"]
                    elif change == "overrun":
                        altered["fields"][0][0] += 1
                    else:
                        altered["fields"][1][0] = layout["size"]
                    self.write("bad.cfodr", json.dumps(image))
                    self.diagnostic("E.odr.image", *flags, "bad.cfodr")

        def test_definition_output_aliases(self):
            self.write("a.cpp", "inline int id(){return 42;}")
            self.write("out.cfodr", "preserve")
            target = self.path / "out.cfodr"
            options = ("-c", "a.cpp", "--odr-output=out.cfodr")
            self.diagnostic("E.driver", *options, "-o", "./out.cfodr")
            self.diagnostic("E.driver", *options, "-o", "missing/file.o")
            self.assertEqual(target.read_text(), "preserve\n")
            try:
                (self.path / "alias.o").hardlink_to(target)
            except OSError:
                self.skipTest("file links unavailable")
            self.diagnostic("E.driver", *options, "-o", "alias.o")
            default = self.path / ("a.obj" if os.name == "nt" else "a.o")
            try:
                default.symlink_to(target)
            except OSError as error:
                if getattr(error, "winerror", None) != 1314:
                    raise
                default.hardlink_to(target)
            self.diagnostic("E.driver", *options)
            self.assertEqual(target.read_text(), "preserve\n")

        def test_definition_index_validation(self):
            self.write("a.cpp", """template<class T = int> struct Inner;
template<class T = Inner<>> struct Box;
inline int size() {return sizeof(Box<>*);}""")
            flags = ("-std=c++23", "--target=vm", "-fsyntax-only")
            output = self.path / "out.cfodr"
            self.invoke("", *flags, "a.cpp", "--odr-output=out.cfodr")
            saved = output.read_bytes()
            self.invoke("", *flags, "a.cpp", "--odr-output", "out.cfodr")
            self.assertEqual(output.read_bytes(), saved)
            original = json.loads(saved)
            self.assertEqual(original["format"], "cfcpp.odr/1")
            self.assertEqual(original["source"], "a.cpp")
            self.invoke("", *flags, "out.cfodr")
            self.diagnostic("E.odr.dialect", *flags, "-std=c++20", "out.cfodr")
            self.diagnostic("E.odr.dialect", *flags, "-fcontracts=ignore", "out.cfodr")
            self.diagnostic("E.odr.target", *flags, "--target=x86_64-linux", "out.cfodr")
            self.diagnostic("E.driver", *flags, "out.cfodr", "--odr-output=out.cfodr")
            self.diagnostic("E.driver", *flags, "a.cpp", "a.cpp", "--odr-output=out.cfodr")
            self.diagnostic("E.driver", *flags, "a.cpp", "-o", "out.cfodr", "--odr-output=out.cfodr")
            self.assertEqual(output.read_bytes(), saved)
            for damage in ("format", "location", "occurrence", "empty", "duplicate", "unused",
                           "position", "missing", "kind", "operation"):
                with self.subTest(damage=damage):
                    value = copy.deepcopy(original)
                    entry = next(iter(value["definitions"].values()))
                    args = entry["arguments"]
                    self.assertEqual(len(args), 2)
                    if damage == "format":
                        value["format"] = "cfcpp.odr/9"
                    elif damage == "location":
                        entry["location"]["line"] = -1
                    elif damage == "occurrence":
                        args[0]["id"] = 2**32
                    elif damage == "empty":
                        entry["sites"][0] = []
                    elif damage == "duplicate":
                        args[1]["id"] = args[0]["id"]
                    elif damage == "unused":
                        entry["sites"].clear()
                    elif damage == "position":
                        args[0]["defaults"][0]["parameter"] = -1
                    elif damage == "missing":
                        args.pop()
                    elif damage == "kind":
                        entry["uses"].append(dict(kind=50))
                    else:
                        value["selections"]["invalid"] = dict(operation=10)
                    self.write("bad.cfodr", json.dumps(value))
                    error = self.diagnostic("E.odr.image", *flags, "bad.cfodr")
                    self.assertEqual(error["location"]["file"], "bad.cfodr")

        def test_vm_replay_definitions(self):
            flags = ("--target=vm", "-std=c++23")
            self.write("counter.cppm", """export module counter;
static int count;
export struct Counter {
  int n;
  Counter(int v) : n(v + ++count) {}
  int value() const { return n; }
};
export int calls() { return count; }
""")
            self.write("bridge.cppm", """export module bridge;
export import counter;
export int sample() { return Counter(19).value(); }
""")
            self.write("use.cpp", """import bridge;
import counter;
int main() {
  int first = sample();
  Counter second(20);
  return calls() == 2 ? first + second.value() : 1;
}
""")
            self.invoke("", *flags, "--precompile", "counter.cppm", "-o", "counter.cfmi")
            self.invoke("", *flags, "--precompile", "--module-file=counter.cfmi",
                        "bridge.cppm", "-o", "bridge.cfmi")
            self.invoke("", *flags, "--emit-ir", "counter.cppm", "bridge.cppm",
                        "-o", "providers.cfir")
            for name in ("counter.cppm", "bridge.cppm", "counter.cfmi"):
                (self.path / name).unlink()
            # The two import paths must share the provider's state.
            self.check_result(*flags, "--module-file=bridge.cfmi", "use.cpp")
            # Explicit IR takes ownership of the definitions instead.
            self.check_result(*flags, "--module-file=bridge.cfmi", "use.cpp",
                              "providers.cfir")

        def test_issue_resolution(self):
            self.write("unions.cppm", """export module unions;
export union Number {
  Number(int n) : n(n) {}
  int n;
};
""")
            self.write("use.cpp", "import unions;\nint main() { Number x(42); return x.n; }")
            flags = ("-std=future", "--target=vm", "--resolution=CWG3189-20260519")
            self.invoke("", *flags, "--precompile", "unions.cppm", "-o", "unions.cfmi")
            image = json.loads((self.path / "unions.cfmi").read_text())
            self.assertEqual(image["resolutions"], ["CWG3189-20260519"])
            (self.path / "unions.cppm").unlink()
            self.check_result(*flags, "--module-file=unions.cfmi", "use.cpp")
            self.diagnostic("E.module.dialect", *flags[:2], "-fsyntax-only",
                            "--module-file=unions.cfmi", "use.cpp")

        def test_separate_compilation(self):
            for path in ("math.cppm", "math.cppu", "implementation.cpp"):
                self.fixture(path)
            file = self.path / "example.math.cfmi"
            self.invoke("", "-c", "math.cppm", "-o", "math.o", "--module-output", file)
            metadata = json.loads(file.read_text())
            self.assertEqual(metadata["format"], "cfcpp.bmi/1")
            self.assertEqual(metadata["module"], "example.math")
            exported = {entry["name"] for entry in metadata["exports"]}
            self.assertTrue({"scale", "data", "multiply", "arithmetic::plus"} <= exported)
            self.assertNotIn("factor", exported)
            self.assertEqual(metadata, json.loads(self.invoke("", "--emit-bmi", "math.cppm")))
            (self.path / "math.cppm").unlink()
            self.invoke("", "-O2", "-c", "math.cppu", "--module-path=.", "-o", "impl.o")
            self.invoke("", "-O2", "-c", "implementation.cpp", "-o", "main.o",
                        "-fmodule-file=example.math=example.math.cfmi")
            for args in (["main.o", "math.o", "impl.o"],
                         ["implementation.cpp", "math.cppu", file]):
                self.invoke("", *args, "-o", "example")
                p = subprocess.run([self.path / "example"], cwd=self.path,
                                   timeout=15, capture_output=True)
                self.assertEqual((p.returncode, p.stdout, p.stderr), (42, b"", b""))

        def test_replay_diamond_token_identity(self):
            flags = ("-std=c++23", "--target=x86_64-windows-msvc")
            self.write("field.inc", "struct RECORD { char tag; int value; };")
            self.write("base.cppm", """module;
#pragma pack(push, 2)
#define RECORD A
#include "field.inc"
#undef RECORD
#define RECORD B
#include "field.inc"
#pragma pack(pop)
export module base;
export using ::A;
export using ::B;""")
            self.invoke("", *flags, "--precompile", "base.cppm", "-o", "base.cfmi")
            for branch in ("left", "right"):
                self.write(branch + ".cppm", f"""export module {branch};
export import base;""")
                self.invoke("", *flags, "--module-file=base=base.cfmi",
                            "--precompile", branch + ".cppm", "-o", branch + ".cfmi")
            self.write("join.cppm", """export module join;
export import left;
export import right;
static_assert(sizeof(A) == 6 && sizeof(B) == 6);""")
            deps = ("--module-file=left=left.cfmi", "--module-file=right=right.cfmi")
            self.invoke("", *flags, *deps, "--precompile", "join.cppm", "-o", "one.cfmi")
            self.invoke("", *flags, *deps, "-c", "join.cppm",
                        "--module-output=two.cfmi", "-o", "join.obj")
            one = (self.path / "one.cfmi").read_bytes()
            self.assertEqual(one, (self.path / "two.cfmi").read_bytes())
            self.assertEqual([unit["name"] for unit in json.loads(one)["units"]],
                             ["base", "left", "right", "join"])

            def change_base(edit):
                image = json.loads((self.path / "right.cfmi").read_bytes())
                base = image["units"][0]
                groups = [i for i, path in enumerate(base["files"]) if path == "field.inc"]
                self.assertEqual(len(groups), 2)
                edit(base["tokens"], groups)
                self.write("changed.cfmi", json.dumps(image))
                return (deps[0], "--module-file=right=changed.cfmi")

            def renumber(rows, groups):
                for row in rows:
                    if row[2] in groups:
                        row[2] = groups[1 - groups.index(row[2])]

            def coalesce(rows, groups):
                for row in rows:
                    if row[2] == groups[1]:
                        row[2] = groups[0]

            def repack(rows, groups):
                for row in rows:
                    if row[2] == groups[1]:
                        row[6] = 1

            self.invoke("", *flags, *change_base(renumber), "-fsyntax-only", "join.cppm")
            for edit in (coalesce, repack):
                with self.subTest(change=edit.__name__):
                    self.diagnostic("E.module.duplicate", *flags, *change_base(edit),
                                    "-fsyntax-only", "join.cppm")

        def test_owned_partition_definitions(self):
            for part in ("merge", "namespace", "method", "effects", "after", "record"):
                for mode in ((), ("--module-import-only",), ("--module-semantic-only",)):
                    with self.subTest(part=part, mode=mode):
                        self.check_partition_objects(part, *mode)

        def check_partition_objects(self, part, *mode):
            name = "part_defaults_" + part
            flags = ("-std=c++20", "-O2")
            client = "partition-default-" + part + ".cpp"
            for stem in (name + "_core", name):
                self.fixture(stem + ".cppm")
            self.fixture(client)
            self.invoke("", *flags, "-c", *mode, name + "_core.cppm",
                        "--module-output=core.cfmi", "-o", "core.o")
            (self.path / (name + "_core.cppm")).unlink()
            self.invoke("", *flags, "-c", *mode, "--module-file=core.cfmi", name + ".cppm",
                        "--module-output=api.cfmi", "-o", "api.o")
            (self.path / (name + ".cppm")).unlink()
            (self.path / "core.cfmi").unlink()
            self.invoke("", *flags, "-c", "--module-file=api.cfmi", client, "-o", "use.o")
            self.invoke("", "core.o", "api.o", "use.o", "-o", "partition")
            p = subprocess.run([self.path / "partition"], cwd=self.path, timeout=15,
                               capture_output=True)
            self.assertEqual((p.returncode, p.stdout, p.stderr), (42, b"", b""))

        def check_partition_ir(self, part):
            flags = ("--target=vm", "-std=c++23", "-O2")
            name = "semantic_part_" + part.replace("-", "_")
            client = "semantic-part-" + part + ".cpp"
            stems = [name + "_0"]
            if part in ("chain", "nested", "using-chain-three", "using-trans-decl"):
                stems.append(name + "_1")
            stages = []
            previous = ()
            for i, stem in enumerate([*stems, name]):
                self.fixture(stem + ".cppm")
                obj = stem + ".cfir"
                image = stem + ".cfmi"
                self.invoke("", *flags, *previous, "--module-semantic-only",
                            "--module-output=" + image, "--emit-ir", stem + ".cppm",
                            "-o", obj)
                (self.path / (stem + ".cppm")).unlink()
                if i:
                    (self.path / (stems[i - 1] + ".cfmi")).unlink()
                previous = ("--module-file=" + image,)
                stages.append(obj)
            bundle = json.loads((self.path / image).read_text())
            self.assertEqual(len(bundle["units"]), len(stages))
            for unit in bundle["units"]:
                self.assertNotIn("tokens", unit)
                self.assertIn("declarations", unit)
            self.fixture(client)
            self.invoke("", *flags, *previous, "--emit-ir", client, "-o", "use.cfir")
            self.check_result(*flags, "use.cfir", *stages)
            return bundle

        def test_semantic_interface_partitions(self):
            for part in ("nested", "record", "object", "alias", "enumerator", "variable",
                         "template", "constraint", "instance", "member", "call",
                         "class-identity"):
                with self.subTest(part=part):
                    self.check_partition_ir(part)

        def test_partition_argument_bindings(self):
            for part in ("inherited", "indirect", "over-base", "overload",
                         "default-ptr", "ptr-after", "default-fn", "fn-ptr-noexcept",
                         "ptr-qual", "ptr-member", "fn-member", "array-decay",
                         "array-ref", "ptr-to-field", "hidden-ptr", "ptr-choose",
                         "prev-null", "ref-mut", "late-ref", "default-ref-func",
                         "default-bound", "method-ref", "nonzero-base",
                         "const-ref-temp", "const-agg", "ref-call", "agg-call",
                         "wide-str", "utf8", "utf16", "utf32", "str-field",
                         "strref", "str-offset"):
                with self.subTest(part=part):
                    self.check_partition_ir(part)

        def test_partition_argument_image(self):
            def check(part, name, kind, changes):
                saved = self.check_partition_ir(part)
                for change in changes:
                    with self.subTest(part=part, field=change):
                        data = copy.deepcopy(saved)
                        functions = data["units"][0]["declarations"]["functions"]
                        row, = [f for f in functions if f["name"] == name]
                        value = row["parameters"][0]["default_expression"]
                        if value["kind"] == "unary":
                            self.assertEqual(value["operator"], "&")
                            value = value["left"]
                        self.assertEqual(value["kind"], kind)
                        value.update(change)
                        self.write("invalid.cfmi", json.dumps(data))
                        self.diagnostic("E.module.image", "--target=vm", "-std=c++23",
                                        "--module-file=invalid.cfmi", "-fsyntax-only",
                                        "semantic-part-" + part + ".cpp")

            check("over-ptr", "call", "function-id",
                  ({"overload": 0}, {"overload": 1}, {"overload": 3},
                   {"name": "absent"}, {"unqualified": True}))
            check("str-bytes", "read", "string-literal",
                  ({"bytes": ""}, {"bytes": "fa5"}, {"bytes": "zx"},
                   {"bytes": "61002a01"}, {"type": "int"}))

        def test_partition_using_declarations(self):
            for part in ("using-func", "using-before", "using-after-exp", "using-nested",
                         "using-multi", "using-decl", "using-decl-after", "using-defaults",
                         "using-dep-over", "using-cls", "using-alias", "using-templ",
                         "using-alias-tpl", "using-each", "using-enumx", "using-multi-using",
                         "using-chain", "using-dup", "using-inside", "using-pick", "using-local",
                         "using-aliasdup", "using-aliasvar", "using-adl", "using-p-alias",
                         "using-var-template", "using-macros", "using-combined",
                         "using-in-default", "using-in-template", "using-in-constraint",
                         "using-chain-three", "using-trans-decl"):
                with self.subTest(part=part):
                    self.check_partition_ir(part)

        def test_partition_using_images(self):
            saved = self.check_partition_ir("using-mix")
            declarations = saved["units"][-1]["declarations"]
            rows = declarations["using_declarations"]
            self.assertEqual({row["kind"] for row in rows}, {"function", "template"})
            for index, row in enumerate(rows):
                self.assertIn("partition_declaration", row)
                self.assertNotIn("entity", row)
                self.assertEqual(row["occurrence"], 1)
                for change in (
                        lambda u: u.update(target="N::missing"),
                        lambda u: u.update(occurrence=0),
                        lambda u: u.update(occurrence=2),
                        lambda u: u.update(entity=1),
                        lambda u: u.pop("order"),
                        lambda u: u["partition_declaration"].update(line=900)):
                    with self.subTest(kind=row["kind"], line=change.__code__.co_firstlineno):
                        image = copy.deepcopy(saved)
                        change(image["units"][-1]["declarations"]["using_declarations"][index])
                        self.write("bad.cfmi", json.dumps(image))
                        self.diagnostic("E.module.image", "--target=vm", "-std=c++23",
                                        "--module-file=bad.cfmi", "-fsyntax-only",
                                        "semantic-part-using-mix.cpp")

            image = self.check_partition_ir("using-ue")
            row, = image["units"][-1]["declarations"]["using_enums"]
            row["enum"] = "N::missing"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", "--target=vm", "-std=c++23",
                            "--module-file=bad.cfmi", "-fsyntax-only",
                            "semantic-part-using-ue.cpp")

        def test_semantic_partition_redeclarations(self):
            saved = self.check_partition_ir("chain")
            first, mid, primary = [u["declarations"] for u in saved["units"]]
            self.assertEqual(len(first["functions"]), 1)
            for count, decl in enumerate((mid, primary), start=1):
                self.assertEqual(decl["functions"], [])
                update, = decl["partition_functions"]
                self.assertEqual(update["name"], "sum")
                self.assertEqual(update["inherited_defaults"], count)
                self.assertEqual(update["definition"], count == 2)
                self.assertEqual([i for i, p in enumerate(update["parameters"])
                                  if "default_initializer" in p], [2 - count])
            for change in (
                    lambda f: f.update(name="missing"),
                    lambda f: f["declaration"].update(line=900),
                    lambda f: f.update(inherited_defaults=0),
                    lambda f: f.update(inherited_defaults=4),
                    lambda f: f["parameters"][0]["type"].update(base="double"),
                    lambda f: f["parameters"][1].update(default_initializer="00000000"),
                    lambda f: f.update(publish=True)):
                with self.subTest(line=change.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    update, = image["units"][-1]["declarations"]["partition_functions"]
                    change(update)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "--target=vm", "-std=c++23",
                                    "--module-file=bad.cfmi", "-fsyntax-only",
                                    "semantic-part-chain.cpp")

        def test_semantic_partition_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            for part, code in (("method-duplicate", "E.sema"),
                               ("invalid-return", "E.sema"),
                               ("object-dup", "E.decl.redefinition"),
                               ("inconsistent", "E.decl.redefinition"),
                               ("wrong-tag", "E.type.elaborated")):
                with self.subTest(part=part):
                    provider = "semantic_part_" + part.replace("-", "_") + "_0.cppm"
                    client = "semantic-part-" + part + ".cpp"
                    self.fixture(provider)
                    self.fixture(client)
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                provider, "-o", "core.cfmi")
                    (self.path / provider).unlink()
                    self.diagnostic(code, *flags, "--module-file=core.cfmi",
                                    "-fsyntax-only", client)

        def test_bundle_of_partitions(self):
            for path in ("core.cppm", "calc.cppm", "partition.cpp"):
                self.fixture(path)
            self.invoke("", "--target=vm", "--precompile", "core.cppm", "-o", "calc-core.cfmi")
            data = self.invoke("", "--target=vm", "--module-path=.", "--precompile", "calc.cppm")
            image = json.loads(data)
            self.assertEqual([u["name"] for u in image["units"]], ["calc:core", "calc"])
            for file in ("core.cppm", "calc.cppm"):
                (self.path / file).unlink()
            self.write("calc.cfmi", data)
            self.check_result("partition.cpp", "calc.cfmi", "calc-core.cfmi")
            # An image used for lookup carries transitive declaration data.
            # Its code still belongs to the object of its original unit.
            (self.path / "calc-core.cfmi").unlink()
            ast = json.loads(self.invoke("", "--target=vm", "-fprebuilt-module-path=.",
                                         "--emit-ast", "partition.cpp"))
            self.assertEqual(ast["module"]["imports"][0]["name"], "calc")
            self.assertEqual(image["export_format"], "cfcpp.exports/1")
            exports = {item["name"]: item for item in image["exports"]}
            self.assertEqual(exports["Operand"]["type_owner"], "calc")
            self.assertEqual(exports["compute"]["signatures"][0]["owner"], "calc")
            self.assertTrue(image["units"][1]["imports"][0]["reexport"])
            for change in ("type", "file", "edge", "unit", "version", "index-version",
                           "reexport", "dependency-layout", "signature", "unrelated"):
                invalid = copy.deepcopy(image)
                if change == "type":
                    invalid["units"][0]["tokens"][0][0] = -1
                elif change == "file":
                    invalid["units"][0]["tokens"][0][2] = 999999
                elif change == "edge":
                    invalid["units"][1]["imports"][0]["unit"] = "calc"
                elif change == "index-version":
                    invalid["export_format"] = "cfcpp.exports/2"
                elif change == "reexport":
                    invalid["units"][1]["imports"][0]["reexport"] = False
                elif change == "dependency-layout":
                    entry = next(e for e in invalid["units"][0]["exports"]
                                 if e["name"] == "Operand")
                    entry["record"]["fields"][0]["offset"] += 1
                elif change == "signature":
                    entry = next(e for e in invalid["exports"] if e["name"] == "compute")
                    entry["signatures"][0]["result"] = "float"
                elif change == "unrelated":
                    invalid["units"].insert(0, {
                        "name": "@unrelated", "path": "unrelated.hpp", "header": True,
                        "imports": [], "files": [], "tokens": []
                    })
                elif change == "unit":
                    invalid["units"][0]["name"] = "wrong"
                else:
                    invalid["format"] = "cfcpp.bmi/2"
                self.write("broken.cfmi", json.dumps(invalid))
                with self.subTest(change=change):
                    self.diagnostic("E.module.image", "--target=vm", "-fsyntax-only",
                                    "--module-file=broken.cfmi", "partition.cpp")

            # Before export indices, only the tokens and edges were consumed.
            del image["export_format"]
            del image["units"][0]["exports"]
            for entry in image["units"][1]["imports"]:
                del entry["lookup"], entry["reexport"]
            self.write("legacy.cfmi", json.dumps(image))
            self.invoke("", "--target=vm", "-fsyntax-only",
                        "--module-file=legacy.cfmi", "partition.cpp")

        def test_exported_using_binding(self):
            self.write("api.cppm", """export module api;
export namespace detail { int value(int n) { return n * 2; } }
export namespace public_api { using detail::value; }""")
            self.write("use.cpp", "import api;\nint main(){return public_api::value(21);}")
            self.check_result("use.cpp", "api.cppm")
            image = json.loads(self.invoke("", "--precompile", "api.cppm"))
            symbols = {e["name"]: e["functions"] for e in image["exports"] if "functions" in e}
            self.assertEqual(symbols["public_api::value"], symbols["detail::value"])
            sem = json.loads(self.invoke("", "--precompile",
                                         "--module-semantic-only", "api.cppm"))
            self.assertEqual(sem["format"], "cfcpp.semantic/1")
            sem_symbols = {
                e["name"]: e["functions"]
                for e in sem["exports"] if "functions" in e
            }
            self.assertEqual(sem_symbols["public_api::value"],
                             sem_symbols["detail::value"])
            self.write("api.cfmi", json.dumps(sem))
            (self.path / "api.cppm").unlink()
            self.invoke("", "-fsyntax-only", "--module-file=api.cfmi",
                        "use.cpp")

        def test_semantic_alias_templates(self):
            source = """export module kinds;
namespace impl {
  template<class T> using ZPtr = T*;
  template<class T> using Locked = const T;
}
export namespace api {
  struct Item { int n; };
  template<class T = Item> using Ptr = impl::ZPtr<T>;
  template<class T, class U = Ptr<T>> using Handle = U;
  template<class T> using AView = Handle<T>;
  template<class T> using CPtr = impl::Locked<AView<T>>;
  template<class T> using Ref = T &;
  template<class T> using Any = const Item &;
  int get(Ptr<> p){return p->n;}
}"""
            self.write("use.cpp", """import kinds;
struct Item { char private_value; };
template<class T> int load(api::AView<T> p){return *p;}
template<class T> struct Code { static constexpr int n = 0; };
template<class T> struct Code<api::CPtr<T>> { static constexpr int n = 2; };
static_assert(Code<long *const>::n == 2 && Code<const long*>::n == 0);
template<template<class> class P> int use(P<int> p) { return load(p); }
int main(){
  api::Item it{19};
  api::Ptr<> p = &it;
  api::Any<char> ref = it;
  api::Ref<int> n = it.n;
  return api::get(p) + use<api::Handle>(&n) + Code<int *const>::n + (ref.n == 19 ? 2 : 0);
}""")
            for year in (20, 23, 26):
                self.write("kinds.cppm", source)
                flags = (f"-std=c++{year}",)
                self.invoke("", *flags, "-c", "kinds.cppm", "-o", "kinds.o",
                            "--module-semantic-only", "--module-output=kinds.cfmi")
                (self.path / "kinds.cppm").unlink()
                saved = json.loads((self.path / "kinds.cfmi").read_text())
                hidden = "impl::ZPtr"
                visible = {e["name"]: e for e in saved["exports"]}
                self.assertNotIn(hidden, visible)
                self.assertNotIn("tokens", saved["units"][0])
                pattern = visible["api::Handle"]["patterns"][0]
                default = pattern["parameters"][1]
                self.assertNotIn("default", default)
                self.assertEqual(default["default_type"]["name"], "api::Ptr")
                self.invoke("", *flags, "-O2", "--module-file=kinds.cfmi", "use.cpp",
                            "kinds.o", "-o", "app")
                self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            self.write("hidden.cpp", "import kinds;\nimpl::ZPtr<int> bad;")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=kinds.cfmi",
                        "hidden.cpp", ok=False)
            self.write("reflect.cpp", """#include <meta>
import kinds;
using namespace std::meta;
constexpr auto p = substitute(^^api::Handle, {^^int});
static_assert(template_of(p) == ^^api::Handle);
static_assert(template_arguments_of(p)[1] == ^^int *);
static_assert(dealias(p) == ^^int *);
static_assert(can_substitute(^^api::Ref, {^^int}));
static_assert(!can_substitute(^^api::Ref, {^^void}));
static_assert(dealias(substitute(^^api::Ptr, {})) == ^^api::Item *);
static_assert(dealias(substitute(^^api::Any, {^^void})) == ^^const api::Item &);""")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=kinds.cfmi", "reflect.cpp")

            for corrupt in (
                    lambda t: t[hidden]["target"].update(index=2),
                    lambda t: t["api::Ptr"]["target"].update(name="api::Ptr"),
                    lambda t: t["api::Ptr"]["target"].update(name="api::Handle"),
                    lambda t: t["api::Ptr"]["target"].update(arguments=[]),
                    lambda t: t["api::Handle"]["parameters"][1].update(name="T"),
                    lambda t: t["api::Handle"]["parameters"][1]["default_type"]
                    ["arguments"][0].update(index=1),
                    lambda t: t["api::Ref"]["target"]["layers"][0].update(const=True),
                    lambda t: t["api::Any"]["target"]["type"].update(base="missing"),
                    lambda t: t["api::Handle"].update(name="api::Item"),
                    lambda t: t["api::Handle"].update(parameters=[]),
                    lambda t: t["api::Handle"]["target"].update(index=0)):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    data = copy.deepcopy(saved)
                    fields = data["units"][0]["declarations"]["templates"]
                    corrupt({d["name"]: d for d in fields})
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_dependent_arrays(self):
            provider = """export module shapes;
namespace impl {
  template<class T, int N> using Row = T[N];
}
export namespace api {
  template<class T, int N = 6, int M = N + 1>
  using Grid = impl::Row<T, N>[M];
  template<class T, int N> using Pair = impl::Row<T, N * 2>;
  template<int N, class U = impl::Row<char, N>> using Data = U;
  template<class T> using Open = T[][2];
  int size(Grid<char> &a) {return sizeof(a);}
}"""
            self.write("use.cpp", """import shapes;
static_assert(sizeof(api::Pair<int, 2>) == 4*sizeof(int));
static_assert(sizeof(api::Data<42>) == 42);
static_assert(sizeof(api::Data<0, char>) == 1);
template<template<class, int> class A> int test(){return sizeof(A<char, 21>);}
template<class T, int N> int count(api::Grid<T, N>& v) {return N;}
template<class T> struct Size { static constexpr int n = -1; };
template<class T, int N> struct Size<api::Grid<T, N>> {static constexpr int n = N;};
static_assert(Size<int[3][2]>::n == 2 && Size<int[2][3]>::n == -1);
int main() {
  api::Grid<char> x{};
  if (count(x) != 6) return 1;
  api::Open<int> y = {{0, 1}, {2, 3}};
  return test<api::Pair>() == 42 && y[1][1] == 3 ? api::size(x) : 0;
}""")
            for year in (20, 23, 26):
                self.write("shapes.cppm", provider)
                flags = (f"-std=c++{year}",)
                self.invoke("", *flags, "-c", "shapes.cppm", "-o", "shapes.o",
                            "--module-semantic-only", "--module-output=shapes.cfmi")
                (self.path / "shapes.cppm").unlink()
                self.invoke("", *flags, "-O2", "--module-file=shapes.cfmi", "use.cpp",
                            "shapes.o", "-o", "app")
                self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            saved = json.loads((self.path / "shapes.cfmi").read_text())
            self.assertNotIn("tokens", saved["units"][0])
            public = {e["name"]: e for e in saved["exports"]}
            self.assertNotIn("impl::Row", public)
            params = public["api::Grid"]["patterns"][0]["parameters"]
            self.assertEqual(params[1]["value_type"], "int")
            self.assertEqual(params[2]["default_value"]["operator"], "+")
            self.assertNotIn("declaration", params[2])
            self.assertNotIn("default", params[2])
            self.write("reflect.cpp", """#include <meta>
import shapes;
using namespace std::meta;
static_assert(!can_substitute(^^api::Grid, {^^int, reflect_constant(0)}));
static_assert(!can_substitute(^^api::Grid, {^^void}));
static_assert(!can_substitute(^^api::Pair, {^^int, reflect_constant(-1)}));
constexpr auto p = substitute(^^api::Grid, {^^char, reflect_constant(6u)});
static_assert(template_of(p) == ^^api::Grid);
static_assert(template_arguments_of(p)[1] == reflect_constant(6));
static_assert(template_arguments_of(p)[2] == reflect_constant(7));
static_assert(sizeof(typename [:p:]) == 42);""")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=shapes.cfmi", "reflect.cpp")
            self.write("bad.cpp", "import shapes;\napi::Data<0> invalid;")
            problem = self.diagnostic("E.type.array", *flags, "-fsyntax-only",
                                      "--module-file=shapes.cfmi", "bad.cpp")
            self.assertTrue(problem["location"]["file"].endswith("shapes.cppm"))
            for corrupt in (
                    lambda t: t["api::Grid"]["parameters"][1].update(value_type="short"),
                    lambda t: t["api::Grid"]["parameters"][2]["default_value"]
                    ["left"].update(index=2),
                    lambda t: t["api::Grid"]["parameters"][2]["default_value"]
                    ["left"].update(index=0),
                    lambda t: t["api::Grid"]["parameters"][2]["default_value"]
                    .update(operator="="),
                    lambda t: t["api::Grid"]["target"]["arguments"].reverse(),
                    lambda t: t["api::Grid"]["target"]["arguments"][1]
                    ["expression"].update(index=0),
                    lambda t: t["impl::Row"]["target"].update(index=1),
                    lambda t: t["impl::Row"]["target"]["layers"][0]["bound"].update(index=42),
                    lambda t: t["api::Open"]["target"]["layers"][0].pop("bound"),
                    lambda t: t["api::Open"]["target"]["layers"][1].update(kind="pointer")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    data = copy.deepcopy(saved)
                    fields = data["units"][0]["declarations"]["templates"]
                    corrupt({d["name"]: d for d in fields})
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_objects(self):
            for year in (20, 23, 26):
                for vm in (False, True):
                    with self.subTest(year=year, vm=vm):
                        common = (f"-std=c++{year}",)
                        emit = ("--target=vm", "--emit-ir") if vm else ("-c",)
                        suffix = ".cfir" if vm else ".o"
                        flags = (*common, *emit, "-O2")
                        names = ("counters", "counters_api")
                        for name in names:
                            self.fixture(name + ".cppm")
                            self.invoke("", *flags, "--module-semantic-only", "--module-path=.",
                                        "--module-output=" + name + ".cfmi", name + ".cppm",
                                        "-o", name + suffix)
                            (self.path / (name + ".cppm")).unlink()
                        saved = json.loads((self.path / "counters_api.cfmi").read_text())
                        provider, bridge = saved["units"]
                        self.assertNotIn("objects", bridge["declarations"])
                        objects = {e["name"]: e for e in provider["declarations"]["objects"]}
                        self.assertFalse(objects["private_count"]["exported"])
                        self.assertNotIn("value", objects["meter::count"])
                        self.assertEqual(objects["meter::limit"]["value"], "2a000000")
                        self.assertTrue(objects["meter::queue"]["defined"])
                        self.assertTrue(objects["meter::lane"]["thread_local"])
                        self.assertFalse(objects["meter::delta"]["defined"])
                        self.assertEqual(objects["meter::delta"]["alignment"], 16)
                        entries = {e["name"]: e["object"] for e in saved["exports"] if "object" in e}
                        self.assertNotIn("bias", entries)
                        self.assertEqual(entries["meter::mask"]["owner"], "counters")
                        self.assertEqual(entries["meter::mask"]["value"], "ff" * 8)
                        self.fixture("counters_part.cppu")
                        self.invoke("", *flags, "--module-path=.", "counters_part.cppu",
                                    "-o", "part" + suffix)
                        if vm and year == 26:
                            self.fixture("reflect-object-binding.cpp")
                            self.invoke("", *flags, "--module-path=.", "reflect-object-binding.cpp",
                                        "-o", "reflect.cfir")
                            self.check_result(*common, "reflect.cfir", "counters.cfir",
                                              "counters_api.cfir", "part.cfir")
                        (self.path / "counters.cfmi").unlink()
                        self.fixture("object-binding.cpp")
                        self.invoke("", *flags, "--module-path=.", "object-binding.cpp",
                                    "-o", "main" + suffix)
                        parts = [n + suffix for n in (*names, "part", "main")]
                        if vm:
                            self.check_result(*common, *parts)
                        else:
                            self.invoke("", *parts, "-o", "app")
                            self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)

        def test_semantic_object_lookup(self):
            self.fixture("counters.cppm")
            self.fixture("counters_api.cppm")
            flags = ("--target=vm", "-std=c++26", "--module-path=.")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "counters.cppm", "-o", "counters.cfmi")
            (self.path / "counters.cppm").unlink()
            for option in ((), ("--module-semantic-only",)):
                self.invoke("", *flags, "--precompile", *option, "counters_api.cppm",
                            "-o", "counters_api.cfmi")
                for case, code in (("object-hidden", "E.lookup.name"),
                                   ("object-constinit", "E.constexpr"),
                                   ("object-alignment", "E.align.redeclaration")):
                    self.fixture(case + ".cpp")
                    self.diagnostic(code, *flags, "-fsyntax-only", case + ".cpp")
                self.fixture("reflect-object-binding.cpp")
                self.invoke("", *flags, "-fsyntax-only", "reflect-object-binding.cpp")

        def test_semantic_object_validation(self):
            self.fixture("counters.cppm")
            flags = ("--target=vm", "-std=c++26")
            saved = self.invoke("", *flags, "--precompile", "--module-semantic-only", "counters.cppm")
            self.write("use.cpp", "import counters;\nint main(){return meter::limit;}")
            for name, change in (
                    ("limit", {"value": "29000000"}), ("limit", {"value": "0"}),
                    ("limit", {"value": "not-data"}), ("limit", {"value": "00"}),
                    ("count", {"value": "2a000000"}), ("count", {"alignment": 2}),
                    ("count", {"symbol": "main"}), ("count", {"name": "meter::adjust"}),
                    ("count", {"name": "meter::ticks"}), ("count", {"name": "meter::Pair"}),
                    ("count", {"inline": True}), ("count", {"constexpr": True}),
                    ("count", {"thread_local": True}), ("lane", {"exported": False}),
                    ("delta", {"alignment": 5}), ("delta", {"value": "01000000"}),
                    ("mask", {"defined": False}), ("ready", {"value": "02"}),
                    ("none", {"value": "01" + "00" * 7})):
                with self.subTest(name=name, change=change):
                    data = json.loads(saved)
                    objects = data["units"][0]["declarations"]["objects"]
                    next(v for v in objects if v["name"] == "meter::" + name).update(change)
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def check_semantic_program(self, module, case, years=(20, 23, 26), *, bridge=None):
            """Link the provider and consumer after discarding the provider source."""
            self.fixture(case + ".cpp")
            for year in years:
                for vm in (False, True):
                    with self.subTest(year=year, vm=vm):
                        self.fixture(module + ".cppm")
                        target = ("--target=vm",) if vm else ()
                        common = (f"-std=c++{year}", *target)
                        flags = (*common, "--emit-ir" if vm else "-c", "-O2")
                        parts = [name + (".cfir" if vm else ".o") for name in ("api", "main")]
                        self.invoke("", *flags, module + ".cppm", "-o", parts[0],
                                    "--module-output=api.cfmi", "--module-semantic-only")
                        (self.path / (module + ".cppm")).unlink()
                        interface = "api.cfmi"
                        if bridge:
                            self.fixture(bridge + ".cppm")
                            self.invoke("", *common, "--precompile", "--module-semantic-only",
                                        "--module-file=api.cfmi", bridge + ".cppm", "-o", "bridge.cfmi")
                            (self.path / (bridge + ".cppm")).unlink()
                            (self.path / interface).unlink()
                            interface = "bridge.cfmi"
                        self.invoke("", *flags, "--module-file=" + interface, case + ".cpp",
                                    "-o", parts[1])
                        if vm:
                            self.check_result(*common, *parts)
                        else:
                            self.invoke("", *parts, "-o", "app")
                            self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)

        def test_semantic_base_addresses(self):
            self.check_semantic_program("base_addresses", "base-addresses")
            saved = (self.path / "api.cfmi").read_text()
            for name, change in (("sub", {"first": 0}), ("past", {"last": 24}),
                                 ("ref", {"offset": 8}), ("raw", {"erased_type": "4142"})):
                with self.subTest(name=name):
                    image = json.loads(saved)
                    objects = image["units"][0]["declarations"]["objects"]
                    addr, = next(o for o in objects if o["name"] == name)["addresses"]
                    self.assertEqual(addr["last"] - addr["first"], 4)
                    addr.update(change)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "--target=vm", "-std=c++26",
                                    "-fsyntax-only", "--module-file=bad.cfmi",
                                    "base-addresses.cpp")

        def test_semantic_aggregate_constants(self):
            self.check_semantic_program("readings", "object-aggregate")
            self.fixture("object-aggregate-mutable.cpp")
            flags = ("-std=c++26", "--target=vm", "-fsyntax-only")
            self.diagnostic("E.constexpr", *flags, "--module-file=api.cfmi",
                            "object-aggregate-mutable.cpp")
            saved = (self.path / "api.cfmi").read_text()
            self.write("use.cpp", "import readings;")
            for at, byte in ((4, 2), (12, 7), (16, 1), (23, 1), (24, 0)):
                # Keep the public index consistent with the damaged definition.
                # The importer must still validate its contents against the type.
                with self.subTest(at=at):
                    image = json.loads(saved)
                    objects = image["units"][0]["declarations"]["objects"]
                    frame = next(v for v in objects if v["name"] == "frame")
                    data = bytearray.fromhex(frame["value"])
                    data[at:at + 1] = bytes([byte])
                    frame["value"] = data.hex()
                    entry = next(v for v in image["exports"] if v["name"] == "frame")
                    entry["object"]["value"] = frame["value"]
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_addresses(self):
            self.check_semantic_program("addresses", "object-addresses")
            flags = ("-std=c++26", "--target=vm", "-fsyntax-only", "--module-file=api.cfmi")
            for case in ("object-address-argument", "object-address-reference"):
                self.fixture(case + ".cpp")
                self.invoke("", *flags, case + ".cpp")
            for case in ("member", "mutable", "past", "hidden"):
                source = "object-address-" + case + ".cpp"
                self.fixture(source)
                self.diagnostic("E.lookup.name" if case == "hidden" else "E.constexpr",
                                *flags, source)
            self.check_semantic_program("addresses", "reflect-object-address", (26,))

        def test_semantic_address_validation(self):
            self.fixture("addresses.cppm")
            flags = ("--target=vm", "-std=c++26")
            saved = self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "addresses.cppm")
            (self.path / "addresses.cppm").unlink()
            self.write("use.cpp", "import addresses;")
            for name, change in (
                    ("erased", {"erased_type": "float".encode().hex()}),
                    ("erased_string", {"erased_type": "int".encode().hex()}),
                    ("row", {"erased_type": "a2." + "int".encode().hex()}),
                    ("field", {"erased_type": "int".encode().hex()}),
                    ("field", {"name": "missing"}), ("field", {"name": "state"}),
                    ("field", {"symbol": "main"}), ("field", {"offset": 9}),
                    ("field", {"last": 16}), ("item", {"offset": 3}),
                    ("item", {"offset": 0}), ("item", {"first": 1}),
                    ("start", {"offset": 12}), ("start", {"offset": -1}),
                    ("head", {"name": "current"}), ("head", {"name": "counter"}),
                    ("past", {"last": 9}), ("past", {"last": 2147483647}),
                    ("tail", {"slot": -1}), ("tail", {"slot": 1}),
                    ("tail", {"slot": 8}), ("tail", {"slot": 2147483647})):
                with self.subTest(name=name, change=change):
                    image = json.loads(saved)
                    objects = image["units"][0]["declarations"]["objects"]
                    target = next(v for v in objects if v["name"] == name)
                    target["addresses"][0].update(change)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")
            image = json.loads(saved)
            objects = {e["name"]: e for e in image["units"][0]["declarations"]["objects"]}
            self.assertEqual(objects["field"]["addresses"],
                             [{"slot": 0, "name": "points", "offset": 8, "first": 8, "last": 12}])
            self.assertEqual(objects["length"]["addresses"][0]["name"], "distance")
            del objects["length"]["addresses"]
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_address_dependency(self):
            self.write("leaf.cppm", """export module leaf;
export namespace numbers { constexpr int table[] = {40, 2}; }""")
            self.write("api.cppm", """export module api;
import leaf;
export constexpr const int *second = &numbers::table[1];
export const int &first = numbers::table[0];""")
            flags = ("--target=vm", "-std=c++23")
            for name in ("leaf", "api"):
                self.invoke("", *flags, "--module-semantic-only", "--module-path=.",
                            "--module-output=" + name + ".cfmi", "--emit-ir", name + ".cppm",
                            "-o", name + ".cfir")
                (self.path / (name + ".cppm")).unlink()
            (self.path / "leaf.cfmi").unlink()
            self.write("use.cpp", """import api;
static_assert(first == 40 && *second == 2 && &first + 1 == second);
int main(){return first + *second;}""")
            self.invoke("", *flags, "--module-path=.", "--emit-ir", "use.cpp", "-o", "use.cfir")
            self.check_result(*flags, "leaf.cfir", "api.cfir", "use.cfir")
            self.write("bad.cpp", "import api;\nint x = numbers::table[0];")
            self.invoke("", *flags, "--module-path=.", "-fsyntax-only", "bad.cpp", ok=False)

        def test_semantic_class_templates(self):
            for case in ("class-template-fields", "class-template-deduction"):
                self.check_semantic_program("parcels", case)
            flags = ("--target=vm", "-std=c++26")
            self.fixture("class-template-hidden.cpp")
            self.diagnostic("E.template", *flags, "--module-file=api.cfmi", "-fsyntax-only",
                            "class-template-hidden.cpp")
            self.fixture("parcel_api.cppm")
            self.fixture("class-template-reexport.cpp")
            for options in ((), ("--module-semantic-only",)):
                self.invoke("", *flags, "--precompile", "--module-file=api.cfmi", *options,
                            "parcel_api.cppm", "-o", "bridge.cfmi")
                self.check_result(*flags, "--module-file=bridge.cfmi", "class-template-reexport.cpp")
            self.fixture("parcel_row.cppm")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "--module-file=bridge.cfmi", "parcel_row.cppm", "-o", "row.cfmi")
            (self.path / "parcel_row.cppm").unlink()
            (self.path / "parcel_api.cppm").unlink()
            self.fixture("reflect-class-template-generated.cpp")
            self.check_result(*flags, "--module-file=row.cfmi", "reflect-class-template-generated.cpp")

        def test_semantic_class_template_validation(self):
            self.fixture("parcels.cppm")
            flags = ("--target=vm", "-std=c++26")
            saved = self.invoke("", *flags, "--precompile", "--module-semantic-only", "parcels.cppm")
            self.write("use.cpp", "import parcels;")
            for change in (lambda r, f: r.update(key="enum"), lambda r, f: r.update(final=False),
                           lambda r, f: f[0].update(name="T"), lambda r, f: f.append(f[1]),
                           lambda r, f: f[1]["type"].update(kind="alias"),
                           lambda r, f: f[1]["type"].update(name="parcel::Packet"),
                           lambda r, f: f[2]["type"]["arguments"][0].update(index=4),
                           lambda r, f: f[3].update(mutable=False)):
                with self.subTest(line=change.__code__.co_firstlineno):
                    image = json.loads(saved)
                    patterns = image["units"][0]["declarations"]["templates"]
                    packet = next(t for t in patterns if t["name"] == "parcel::Packet")
                    record = packet["record"]
                    self.assertEqual(record["fields"][1]["type"]["name"], "detail::Item")
                    change(record, record["fields"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_integral_templates(self):
            self.check_semantic_program("integral_templates", "class-template-integral")
            flags = ("--target=vm", "-std=c++26")
            self.fixture("reflect-integral-template.cpp")
            self.check_result(*flags, "--module-file=api.cfmi", "reflect-integral-template.cpp")
            saved = json.loads((self.path / "api.cfmi").read_text())
            self.write("use.cpp", "import integral_templates;")
            for corrupt in (
                    lambda t: t["itpl::Block"]["parameters"][1].update(value_type="double"),
                    lambda t: t["itpl::Block"]["parameters"][2]["default_value"].update(
                        operator="?:"),
                    lambda t: t["itpl::Matrix"]["parameters"][2]["default_value"].update(
                        type="unsigned char", value="300"),
                    lambda t: t["itpl::Flags"]["parameters"][1]["default_value"].update(
                        kind="bool", value="true")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    patterns = {t["name"]: t for t in image["units"][0]["declarations"]["templates"]}
                    corrupt(patterns)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_concrete_specializations(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("concrete.cppm", "concrete_bridge.cppm",
                         "concrete-specialization.cpp",
                         "reflect-concrete-specialization.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "concrete.cppm",
                        "--module-semantic-only", "-o", "concrete.cfmi")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "--module-file=concrete.cfmi", "concrete_bridge.cppm",
                        "-o", "concrete_bridge.cfmi")
            saved = json.loads((self.path / "concrete.cfmi").read_text())
            self.invoke("", *flags, "--emit-ir", "concrete.cppm", "-o", "concrete.cfir")
            self.invoke("", *flags, "--emit-ir", "--module-file=concrete.cfmi",
                        "concrete_bridge.cppm", "-o", "concrete_bridge.cfir")
            (self.path / "concrete.cppm").unlink()
            (self.path / "concrete_bridge.cppm").unlink()
            self.invoke("", *flags, "--emit-ir",
                        "--module-file=concrete_bridge.cfmi",
                        "concrete-specialization.cpp", "-o", "use.cfir")
            # Run VM via combined source check first (with imported semantic interfaces)
            # and verify reflection consumer without producer sources.
            self.check_result(*flags, "--module-file=concrete.cfmi",
                              "reflect-concrete-specialization.cpp")
            # Native link across separate semantic modules (sources deleted).
            self.fixture("concrete.cppm")
            self.fixture("concrete_bridge.cppm")
            self.invoke("", "-std=c++23", "-c", "concrete.cppm", "-o", "concrete-nat.o",
                        "--module-semantic-only", "--module-output=concrete-nat.cfmi")
            self.invoke("", "-std=c++23", "-c", "concrete_bridge.cppm", "-o",
                        "concrete_bridge-nat.o", "--module-semantic-only",
                        "--module-file=concrete-nat.cfmi",
                        "--module-output=concrete_bridge-nat.cfmi")
            (self.path / "concrete.cppm").unlink()
            (self.path / "concrete_bridge.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2",
                        "--module-file=concrete_bridge-nat.cfmi",
                        "concrete-specialization.cpp", "concrete-nat.o",
                        "concrete_bridge-nat.o", "-o", "concrete-app")
            self.assertEqual(subprocess.run([self.path / "concrete-app"], timeout=15).returncode, 42)
            self.write("use.cpp", "import concrete;")
            for corrupt in (
                    lambda d: next(a for a in d["aliases"] if a["name"] == "api::IntPair")[
                        "target"]["arguments"].pop(),
                    lambda d: next(a for a in d["aliases"] if a["name"] == "api::IntPair")[
                        "target"].update(base="api::Missing"),
                    lambda d: next(a for a in d["aliases"] if a["name"] == "api::IntPair")[
                        "target"]["arguments"][0].update(kind="value", type="int", value="1"),
                    lambda d: next(a for a in d["aliases"] if a["name"] == "api::IntPair")[
                        "target"]["arguments"][1].update(type="unsigned", value="2")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")
            # Cyclic by-value specialization must be rejected cleanly.
            self.write("cycle.cppm",
                       "export module cycle;\n"
                       "export template<class T> struct Wrap { T v; };\n"
                       "export struct Self { Wrap<int> ok; };\n")
            cyclic = json.loads(self.invoke("", *flags, "--precompile",
                                            "--module-semantic-only", "cycle.cppm"))
            self_rec = next(r for r in cyclic["units"][0]["declarations"]["records"]
                            if r["name"] == "Self")
            self_rec["fields"][0]["type"]["arguments"][0]["type"] = {
                "base": "Self", "record": True, "const": False,
                "volatile": False, "layers": []}
            self.write("cycle.cfmi", json.dumps(cyclic))
            self.write("use_cycle.cpp", "import cycle;")
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=cycle.cfmi", "use_cycle.cpp")

        def test_semantic_nonconst_member_init(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("nonconst_member_init.cppm",
                         "semantic-nonconst-member-init.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "nonconst_member_init.cppm",
                        "--module-semantic-only", "-o",
                        "nonconst_member_init.cfmi")
            saved = json.loads(
                (self.path / "nonconst_member_init.cfmi").read_text())
            (self.path / "nonconst_member_init.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=nonconst_member_init.cfmi",
                        "semantic-nonconst-member-init.cpp")
            for std_flag in ("-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("nonconst_member_init.cppm")
                self.invoke("", std_flag, "-c", "nonconst_member_init.cppm",
                            "-o", f"nonconst_{tag}.o",
                            "--module-semantic-only",
                            f"--module-output=nonconst_{tag}.cfmi")
                (self.path / "nonconst_member_init.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=nonconst_{tag}.cfmi",
                            "semantic-nonconst-member-init.cpp",
                            f"nonconst_{tag}.o", "-o", f"nonconst_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"nonconst_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import nonconst_member_init;")
            for corrupt in (
                    lambda d: next(
                        f for f in next(
                            r for r in d["records"]
                            if r["name"] == "RuntimeCfg")["fields"]
                        if f["name"] == "a")["expression"].update(
                            callee="missing"),
                    lambda d: next(
                        f for f in next(
                            r for r in d["records"]
                            if r["name"] == "RuntimeCfg")["fields"]
                        if f["name"] == "b")["expression"]["right"].update(
                            name="missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_nonconst_aggregate_init(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("nonconst_aggregate_init.cppm",
                         "semantic-nonconst-aggregate-init.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "nonconst_aggregate_init.cppm",
                        "--module-semantic-only", "-o",
                        "nonconst_aggregate_init.cfmi")
            saved = json.loads(
                (self.path / "nonconst_aggregate_init.cfmi").read_text())
            (self.path / "nonconst_aggregate_init.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=nonconst_aggregate_init.cfmi",
                        "semantic-nonconst-aggregate-init.cpp")
            for std_flag in ("-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("nonconst_aggregate_init.cppm")
                self.invoke("", std_flag, "-c", "nonconst_aggregate_init.cppm",
                            "-o", f"nonconst_agg_{tag}.o",
                            "--module-semantic-only",
                            f"--module-output=nonconst_agg_{tag}.cfmi")
                (self.path / "nonconst_aggregate_init.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=nonconst_agg_{tag}.cfmi",
                            "semantic-nonconst-aggregate-init.cpp",
                            f"nonconst_agg_{tag}.o", "-o",
                            f"nonconst_agg_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"nonconst_agg_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import nonconst_aggregate_init;")
            for corrupt in (
                    lambda d: next(
                        f for f in next(
                            r for r in d["records"]
                            if r["name"] == "RuntimeAgg")["fields"]
                        if f["name"] == "arr")["expression"]["elements"].append(
                            {"kind": "integer", "value": 1,
                             "location": {"file": "x", "line": 1, "column": 1}}),
                    lambda d: next(
                        f for f in next(
                            r for r in d["records"]
                            if r["name"] == "RuntimeAgg")["fields"]
                        if f["name"] == "p")["expression"]["elements"][1].update(
                            callee="missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_pack_alias(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_pack_alias.cppm",
                         "semantic-pack-alias.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_pack_alias.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_pack_alias.cfmi")
            saved = json.loads(
                (self.path / "semantic_pack_alias.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_pack_alias.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_pack_alias.cfmi",
                        "semantic-pack-alias.cpp")
            self.fixture("semantic_pack_alias.cppm")
            self.invoke("", "-c", "semantic_pack_alias.cppm", "-o",
                        "spa.o", "--module-semantic-only",
                        "--module-output=spa.cfmi")
            (self.path / "semantic_pack_alias.cppm").unlink()
            self.invoke("", "-O2", "--module-file=spa.cfmi",
                        "semantic-pack-alias.cpp", "spa.o", "-o", "spa-app")
            self.assertEqual(
                subprocess.run([self.path / "spa-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_pack_alias;")
            def pack_not_last(d):
                t = next(x for x in d["templates"] if x["name"] == "First")
                t["parameters"][0]["pack"] = True
            def pack_on_class(d):
                t = next(x for x in d["templates"] if x["name"] == "AlwaysInt")
                t["record"] = {"key": "struct", "final": False, "fields": []}
                del t["target"]
            def sizeof_pack_on_nonpack(d):
                t = next(x for x in d["templates"] if x["name"] == "First")
                t["target"] = {
                    "cv": {"const": False, "volatile": False},
                    "layers": [{
                        "kind": "array",
                        "location": t["location"],
                        "bound": {"kind": "sizeof...", "index": 0,
                                  "location": t["location"]}
                    }],
                    "base": "char"
                }
            for corrupt in (pack_not_last, pack_on_class,
                            sizeof_pack_on_nonpack):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_anon_union_init(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_anon_union_init.cppm",
                         "semantic-anon-union-init.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_anon_union_init.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_anon_union_init.cfmi")
            saved = json.loads(
                (self.path / "semantic_anon_union_init.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_anon_union_init.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_anon_union_init.cfmi",
                        "semantic-anon-union-init.cpp")
            self.fixture("semantic_anon_union_init.cppm")
            self.invoke("", "-c", "semantic_anon_union_init.cppm", "-o",
                        "saui.o", "--module-semantic-only",
                        "--module-output=saui.cfmi")
            (self.path / "semantic_anon_union_init.cppm").unlink()
            self.invoke("", "-O2", "--module-file=saui.cfmi",
                        "semantic-anon-union-init.cpp", "saui.o", "-o",
                        "saui-app")
            self.assertEqual(
                subprocess.run([self.path / "saui-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_anon_union_init;")
            def two_inits(d):
                r = next(x for x in d["records"] if x["name"] == "ScalarInit")
                r["fields"][1]["fields"][1]["initializer"] = "0000000000000000"
            def expr_init(d):
                r = next(x for x in d["records"] if x["name"] == "ScalarInit")
                r["fields"][1]["fields"][0]["expression"] = {
                    "kind": "integer", "value": 1,
                    "location": r["fields"][1]["fields"][0]["location"]
                }
            for corrupt in (two_inits, expr_init):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_anon_union(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_anon_union.cppm",
                         "semantic-anon-union.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_anon_union.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_anon_union.cfmi")
            saved = json.loads(
                (self.path / "semantic_anon_union.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_anon_union.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_anon_union.cfmi",
                        "semantic-anon-union.cpp")
            self.fixture("semantic_anon_union.cppm")
            self.invoke("", "-c", "semantic_anon_union.cppm", "-o",
                        "sau.o", "--module-semantic-only",
                        "--module-output=sau.cfmi")
            (self.path / "semantic_anon_union.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sau.cfmi",
                        "semantic-anon-union.cpp", "sau.o", "-o", "sau-app")
            self.assertEqual(
                subprocess.run([self.path / "sau-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_anon_union;")
            def empty_union(d):
                r = next(x for x in d["records"] if x["name"] == "Tagged")
                r["fields"][1]["fields"] = []
            def colliding_name(d):
                r = next(x for x in d["records"] if x["name"] == "Tagged")
                r["fields"][1]["fields"][0]["name"] = "tag"
            for corrupt in (empty_union, colliding_name):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_inline_var(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_inline_var.cppm",
                         "semantic-inline-var.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_inline_var.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_inline_var.cfmi")
            saved = json.loads(
                (self.path / "semantic_inline_var.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_inline_var.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_inline_var.cfmi",
                        "semantic-inline-var.cpp")
            self.fixture("semantic_inline_var.cppm")
            self.invoke("", "-c", "semantic_inline_var.cppm", "-o",
                        "siv.o", "--module-semantic-only",
                        "--module-output=siv.cfmi")
            (self.path / "semantic_inline_var.cppm").unlink()
            self.invoke("", "-O2", "--module-file=siv.cfmi",
                        "semantic-inline-var.cpp", "siv.o", "-o", "siv-app")
            self.assertEqual(
                subprocess.run([self.path / "siv-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_inline_var;")
            image = copy.deepcopy(saved)
            obj = next(x for x in image["units"][0]["declarations"]["objects"]
                       if x["name"] == "counter")
            del obj["value"]
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_sizeof_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_sizeof_templates.cppm",
                         "semantic-sizeof-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_sizeof_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_sizeof_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_sizeof_templates.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_sizeof_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_sizeof_templates.cfmi",
                        "semantic-sizeof-templates.cpp")
            self.fixture("semantic_sizeof_templates.cppm")
            self.invoke("", "-c", "semantic_sizeof_templates.cppm", "-o",
                        "sst.o", "--module-semantic-only",
                        "--module-output=sst.cfmi")
            (self.path / "semantic_sizeof_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sst.cfmi",
                        "semantic-sizeof-templates.cpp", "sst.o", "-o",
                        "sst-app")
            self.assertEqual(
                subprocess.run([self.path / "sst-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_sizeof_templates;")
            def bad_sizeof_value_param(d):
                t = next(x for x in d["templates"] if x["name"] == "Metrics")
                t["parameters"][1]["default_value"] = {
                    "kind": "sizeof", "index": 1,
                    "location": t["location"]
                }
            def bad_sizeof_oob(d):
                t = next(x for x in d["templates"] if x["name"] == "Bytes")
                t["target"]["layers"][0]["bound"]["index"] = 99
            for corrupt in (bad_sizeof_value_param, bad_sizeof_oob):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_var_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_var_templates.cppm",
                         "semantic-var-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_var_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_var_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_var_templates.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"variable"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_var_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_var_templates.cfmi",
                        "semantic-var-templates.cpp")
            self.write("bad_constraint.cpp",
                       "import semantic_var_templates;\n"
                       "constexpr int x = pos_v<0>;\n")
            self.diagnostic("E.template", *flags, "-fsyntax-only",
                            "--module-file=semantic_var_templates.cfmi",
                            "bad_constraint.cpp")
            self.fixture("semantic_var_templates.cppm")
            self.invoke("", "-c", "semantic_var_templates.cppm", "-o",
                        "svt.o", "--module-semantic-only",
                        "--module-output=svt.cfmi")
            (self.path / "semantic_var_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=svt.cfmi",
                        "semantic-var-templates.cpp", "svt.o", "-o",
                        "svt-app")
            self.assertEqual(
                subprocess.run([self.path / "svt-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_var_templates;")
            def bad_var_param(d):
                t = next(x for x in d["templates"] if x["name"] == "doubled_v")
                t["variable"]["value"]["left"]["index"] = 99
            def var_and_target(d):
                t = next(x for x in d["templates"] if x["name"] == "doubled_v")
                t["target"] = {"kind": "type", "base": "int",
                               "const": False, "volatile": False,
                               "record": False, "layers": []}
            for corrupt in (bad_var_param, var_and_target):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_using_enum(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_using_enum.cppm",
                         "semantic-template-using-enum.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_using_enum.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_using_enum.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_using_enum.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"using_enums"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_using_enum.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_using_enum.cfmi",
                        "semantic-template-using-enum.cpp")
            self.fixture("semantic_template_using_enum.cppm")
            self.invoke("", "-c", "semantic_template_using_enum.cppm", "-o",
                        "stue.o", "--module-semantic-only",
                        "--module-output=stue.cfmi")
            (self.path / "semantic_template_using_enum.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stue.cfmi",
                        "semantic-template-using-enum.cpp", "stue.o", "-o",
                        "stue-app")
            self.assertEqual(
                subprocess.run([self.path / "stue-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_using_enum;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "ModeBox")
            t["record"]["using_enums"][0]["enum"] = "NoSuchEnum"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_mutating_methods(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_mutating_methods.cppm",
                         "semantic-mutating-methods.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_mutating_methods.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_mutating_methods.cfmi")
            saved = json.loads(
                (self.path / "semantic_mutating_methods.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "assign"', dumped)
            self.assertIn('"kind": "update"', dumped)
            self.assertIn('"kind": "seq"', dumped)
            (self.path / "semantic_mutating_methods.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_mutating_methods.cfmi",
                        "semantic-mutating-methods.cpp")
            self.fixture("semantic_mutating_methods.cppm")
            self.invoke("", "-c", "semantic_mutating_methods.cppm", "-o",
                        "smm.o", "--module-semantic-only",
                        "--module-output=smm.cfmi")
            (self.path / "semantic_mutating_methods.cppm").unlink()
            self.invoke("", "-O2", "--module-file=smm.cfmi",
                        "semantic-mutating-methods.cpp", "smm.o", "-o",
                        "smm-app")
            self.assertEqual(
                subprocess.run([self.path / "smm-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_mutating_methods;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Accumulator")
            reset_m = next(
                m for m in t["record"]["methods"] if m["name"] == "reset")
            bad_loc = reset_m["location"]
            reset_m["parameters"][0]["default"] = {
                "kind": "assign",
                "location": bad_loc,
                "operator": "=",
                "left": {"kind": "integer", "location": bad_loc, "value": 0},
                "right": {"kind": "integer", "location": bad_loc, "value": 1},
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_switch_do(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_switch_do.cppm", "semantic-switch-do.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_switch_do.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_switch_do.cfmi")
            saved = json.loads(
                (self.path / "semantic_switch_do.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "do-while"', dumped)
            self.assertIn('"kind": "switch"', dumped)
            self.assertIn('"kind": "case"', dumped)
            self.assertIn('"kind": "default"', dumped)
            (self.path / "semantic_switch_do.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_switch_do.cfmi",
                        "semantic-switch-do.cpp")
            self.fixture("semantic_switch_do.cppm")
            self.invoke("", "-c", "semantic_switch_do.cppm", "-o", "ssd.o",
                        "--module-semantic-only", "--module-output=ssd.cfmi")
            (self.path / "semantic_switch_do.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ssd.cfmi",
                        "semantic-switch-do.cpp", "ssd.o", "-o", "ssd-app")
            self.assertEqual(
                subprocess.run([self.path / "ssd-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_switch_do;")
            # case outside switch
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "classify")
            t["function"]["return_expr"] = {
                "kind": "case",
                "location": t["location"],
                "value": {"kind": "integer", "location": t["location"], "value": 1},
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")
            # continue inside switch outside loop
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "classify")
            t["function"]["return_expr"] = {
                "kind": "switch",
                "location": t["location"],
                "condition": {"kind": "integer", "location": t["location"], "value": 0},
                "body": {
                    "kind": "default",
                    "location": t["location"],
                    "body": {"kind": "continue", "location": t["location"]},
                },
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_spaceship(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_spaceship.cppm", "semantic-spaceship.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_spaceship.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_spaceship.cfmi")
            saved = json.loads(
                (self.path / "semantic_spaceship.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"spaceship": true', dumped)
            self.assertIn('"ordering": "strong_ordering"', dumped)
            self.assertIn('"ordering": "partial_ordering"', dumped)
            (self.path / "semantic_spaceship.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_spaceship.cfmi",
                        "semantic-spaceship.cpp")
            self.fixture("semantic_spaceship.cppm")
            self.invoke("", "-c", "semantic_spaceship.cppm", "-o", "ss.o",
                        "--module-semantic-only", "--module-output=ss.cfmi")
            (self.path / "semantic_spaceship.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ss.cfmi",
                        "semantic-spaceship.cpp", "ss.o", "-o", "ss-app")
            self.assertEqual(
                subprocess.run([self.path / "ss-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_spaceship;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Key")
            t["record"]["defaulted_eqs"][0]["ordering"] = "bogus_ordering"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_operators(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_operators.cppm", "semantic-operators.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_operators.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_operators.cfmi")
            saved = json.loads(
                (self.path / "semantic_operators.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "this"', dumped)
            (self.path / "semantic_operators.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_operators.cfmi",
                        "semantic-operators.cpp")
            self.fixture("semantic_operators.cppm")
            self.invoke("", "-c", "semantic_operators.cppm", "-o", "so.o",
                        "--module-semantic-only", "--module-output=so.cfmi")
            (self.path / "semantic_operators.cppm").unlink()
            self.invoke("", "-O2", "--module-file=so.cfmi",
                        "semantic-operators.cpp", "so.o", "-o", "so-app")
            self.assertEqual(
                subprocess.run([self.path / "so-app"],
                               timeout=15).returncode, 42)
            # Tamper: 'this' inside a static method must fail E.module.image
            self.write("use.cpp", "import semantic_operators;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "StaticOps")
            t["record"]["methods"][0]["return_expr"] = {
                "kind": "this",
                "location": t["location"],
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_sizeof(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_sizeof.cppm", "semantic-sizeof.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_sizeof.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_sizeof.cfmi")
            saved = json.loads(
                (self.path / "semantic_sizeof.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "sizeof-scalar"', dumped)
            self.assertIn('"kind": "alignof-scalar"', dumped)
            self.assertIn('"kind": "sizeof-expr"', dumped)
            (self.path / "semantic_sizeof.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_sizeof.cfmi",
                        "semantic-sizeof.cpp")
            self.fixture("semantic_sizeof.cppm")
            self.invoke("", "-c", "semantic_sizeof.cppm", "-o", "ssz.o",
                        "--module-semantic-only", "--module-output=ssz.cfmi")
            (self.path / "semantic_sizeof.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ssz.cfmi",
                        "semantic-sizeof.cpp", "ssz.o", "-o", "ssz-app")
            self.assertEqual(
                subprocess.run([self.path / "ssz-app"],
                               timeout=15).returncode, 42)
            # Tamper: invalid scalar kind in sizeof-scalar
            self.write("use.cpp", "import semantic_sizeof;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "FitsInLongLong")
            t["constraint"]["right"] = {
                "kind": "sizeof-scalar",
                "location": t["location"],
                "type": "nullptr_t",
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_refqual_this(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_refqual_this.cppm",
                         "semantic-refqual-this.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_refqual_this.cppm", "--module-semantic-only",
                        "-o", "semantic_refqual_this.cfmi")
            saved = json.loads(
                (self.path / "semantic_refqual_this.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"ref": "lvalue"', dumped)
            self.assertIn('"ref": "rvalue"', dumped)
            self.assertIn('"object": true', dumped)
            (self.path / "semantic_refqual_this.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_refqual_this.cfmi",
                        "semantic-refqual-this.cpp")
            self.fixture("semantic_refqual_this.cppm")
            self.invoke("", "-c", "semantic_refqual_this.cppm", "-o", "srt.o",
                        "--module-semantic-only", "--module-output=srt.cfmi")
            (self.path / "semantic_refqual_this.cppm").unlink()
            self.invoke("", "-O2", "--module-file=srt.cfmi",
                        "semantic-refqual-this.cpp", "srt.o", "-o", "srt-app")
            self.assertEqual(
                subprocess.run([self.path / "srt-app"],
                               timeout=15).returncode, 42)
            # Tamper 1: ref-qualifier on a static method
            self.write("use.cpp", "import semantic_refqual_this;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "QualBox")
            t["record"]["methods"][0]["static"] = True
            self.write("bad1.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad1.cfmi", "use.cpp")
            # Tamper 2: explicit object parameter combined with const
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "QualBox")
            m = next(x for x in t["record"]["methods"]
                     if x["name"] == "get_explicit")
            m["const"] = True
            self.write("bad2.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad2.cfmi", "use.cpp")

        def test_semantic_locals(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_locals.cppm", "semantic-locals.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_locals.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_locals.cfmi")
            saved = json.loads(
                (self.path / "semantic_locals.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"self": true', dumped)
            self.assertIn('"decl": "lvalue"', dumped)
            self.assertIn('"decl": "rvalue"', dumped)
            self.assertIn('"decl": "ptr"', dumped)
            (self.path / "semantic_locals.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_locals.cfmi",
                        "semantic-locals.cpp")
            self.fixture("semantic_locals.cppm")
            self.invoke("", "-c", "semantic_locals.cppm", "-o", "sl.o",
                        "--module-semantic-only", "--module-output=sl.cfmi")
            (self.path / "semantic_locals.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sl.cfmi",
                        "semantic-locals.cpp", "sl.o", "-o", "sl-app")
            self.assertEqual(
                subprocess.run([self.path / "sl-app"],
                               timeout=15).returncode, 42)
            # Tamper: "self": true inside a free function template
            self.write("use.cpp", "import semantic_locals;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "mutate_via_local")
            t["function"]["return_expr"] = {
                "kind": "let",
                "location": t["location"],
                "name": "bad",
                "self": True,
                "init": {"kind": "integer", "location": t["location"], "value": 1},
                "body": {"kind": "integer", "location": t["location"], "value": 1},
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_range_for(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_range_for.cppm", "semantic-range-for.cpp",
                         "semantic-range-adl.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_range_for.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_range_for.cfmi")
            saved = json.loads(
                (self.path / "semantic_range_for.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "range-for"', dumped)
            (self.path / "semantic_range_for.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_range_for.cfmi",
                        "semantic-range-for.cpp")
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_range_for.cfmi",
                        "semantic-range-adl.cpp")
            self.write("incomplete.cpp", """import semantic_range_for;
extern int values[];
int read() { return sum_range(values); }
""")
            self.diagnostic("E.type.incomplete", *flags, "-fsyntax-only",
                            "--module-file=semantic_range_for.cfmi",
                            "incomplete.cpp")
            self.fixture("semantic_range_for.cppm")
            self.invoke("", "-c", "semantic_range_for.cppm", "-o", "srf.o",
                        "--module-semantic-only", "--module-output=srf.cfmi")
            (self.path / "semantic_range_for.cppm").unlink()
            self.invoke("", "-O2", "--module-file=srf.cfmi",
                        "semantic-range-for.cpp", "srf.o", "-o", "srf-app")
            self.assertEqual(
                subprocess.run([self.path / "srf-app"],
                               timeout=15).returncode, 42)
            self.invoke("", "-O2", "--module-file=srf.cfmi",
                        "semantic-range-adl.cpp", "srf.o", "-o", "srf-adl")
            self.assertEqual(
                subprocess.run([self.path / "srf-adl"],
                               timeout=15).returncode, 42)
            # Tamper: "decl": "ptr" is invalid on range-for
            self.write("use.cpp", "import semantic_range_for;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "sum_range")
            t["function"]["return_expr"]["body"]["first"]["decl"] = "ptr"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_if_consteval(self):
            flags = ("--target=vm", "-std=c++23")
            for name in ("semantic_if_consteval.cppm", "semantic-if-consteval.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_if_consteval.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_if_consteval.cfmi")
            saved = json.loads(
                (self.path / "semantic_if_consteval.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "if-consteval"', dumped)
            self.assertIn('"kind": "if-not-consteval"', dumped)
            (self.path / "semantic_if_consteval.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_if_consteval.cfmi",
                        "semantic-if-consteval.cpp")
            self.fixture("semantic_if_consteval.cppm")
            self.invoke("", "-std=c++23", "-c", "semantic_if_consteval.cppm",
                        "-o", "sic.o", "--module-semantic-only",
                        "--module-output=sic.cfmi")
            (self.path / "semantic_if_consteval.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2", "--module-file=sic.cfmi",
                        "semantic-if-consteval.cpp", "sic.o", "-o", "sic-app")
            self.assertEqual(
                subprocess.run([self.path / "sic-app"],
                               timeout=15).returncode, 0)
            # Tamper 1: missing "then" on if-consteval
            self.write("use.cpp", "import semantic_if_consteval;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "eval_kind")
            del t["function"]["return_expr"]["then"]
            self.write("bad1.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad1.cfmi", "use.cpp")
            # Tamper 2: if-consteval in an expression (non-statement) slot
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "eval_kind")
            t["function"]["return_expr"] = {
                "kind": "binary",
                "operator": "+",
                "location": {"file": "semantic_if_consteval.cppm", "line": 6, "column": 3},
                "left": {"kind": "if-consteval",
                         "location": {"file": "semantic_if_consteval.cppm", "line": 6, "column": 3},
                         "then": {"kind": "integer", "value": 1,
                                  "location": {"file": "semantic_if_consteval.cppm", "line": 6, "column": 3}}},
                "right": {"kind": "integer", "value": 2,
                          "location": {"file": "semantic_if_consteval.cppm", "line": 6, "column": 3}},
            }
            self.write("bad2.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad2.cfmi", "use.cpp")

        def test_semantic_conditional_specs(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_conditional_specs.cppm",
                         "semantic-conditional-specs.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_conditional_specs.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_conditional_specs.cfmi")
            saved = json.loads(
                (self.path / "semantic_conditional_specs.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"explicit_expr"', dumped)
            self.assertIn('"noexcept_expr"', dumped)
            (self.path / "semantic_conditional_specs.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_conditional_specs.cfmi",
                        "semantic-conditional-specs.cpp")
            self.fixture("semantic_conditional_specs.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_conditional_specs.cppm", "-o", "scs.o",
                        "--module-semantic-only", "--module-output=scs.cfmi")
            (self.path / "semantic_conditional_specs.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=scs.cfmi",
                        "semantic-conditional-specs.cpp", "scs.o", "-o",
                        "scs-app")
            self.assertEqual(
                subprocess.run([self.path / "scs-app"],
                               timeout=15).returncode, 0)
            self.write("use.cpp", "import semantic_conditional_specs;")
            # Tamper 1: both explicit and explicit_expr on ctor
            image = copy.deepcopy(saved)
            g = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Guard")
            g["record"]["constructors"][0]["explicit"] = True
            self.write("bad1.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad1.cfmi", "use.cpp")
            # Tamper 2: explicit_expr on non-conversion method
            image = copy.deepcopy(saved)
            g = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Guard")
            get_m = next(m for m in g["record"]["methods"]
                         if m["name"] == "get")
            get_m["explicit_expr"] = g["record"]["constructors"][0][
                "explicit_expr"]
            self.write("bad2.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad2.cfmi", "use.cpp")
            # Tamper 3: both noexcept and noexcept_expr on free function template
            image = copy.deepcopy(saved)
            p = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "pass")
            p["function"]["noexcept"] = True
            self.write("bad3.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad3.cfmi", "use.cpp")

        def test_semantic_trailing_return(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_trailing_return.cppm",
                         "semantic-trailing-return.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_trailing_return.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_trailing_return.cfmi")
            saved = json.loads(
                (self.path / "semantic_trailing_return.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_trailing_return.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_trailing_return.cfmi",
                        "semantic-trailing-return.cpp")
            self.fixture("semantic_trailing_return.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_trailing_return.cppm", "-o", "str.o",
                        "--module-semantic-only", "--module-output=str.cfmi")
            (self.path / "semantic_trailing_return.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=str.cfmi",
                        "semantic-trailing-return.cpp", "str.o", "-o",
                        "str-app")
            self.assertEqual(
                subprocess.run([self.path / "str-app"],
                               timeout=15).returncode, 0)

        def test_semantic_member_requires(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_member_requires.cppm",
                         "semantic-member-requires.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_member_requires.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_member_requires.cfmi")
            saved = json.loads(
                (self.path / "semantic_member_requires.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"constraint_expr"', dumped)
            (self.path / "semantic_member_requires.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_member_requires.cfmi",
                        "semantic-member-requires.cpp")
            self.fixture("semantic_member_requires.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_member_requires.cppm", "-o", "smr.o",
                        "--module-semantic-only", "--module-output=smr.cfmi")
            (self.path / "semantic_member_requires.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=smr.cfmi",
                        "semantic-member-requires.cpp", "smr.o", "-o",
                        "smr-app")
            self.assertEqual(
                subprocess.run([self.path / "smr-app"],
                               timeout=15).returncode, 0)
            # Tamper: invalid expression kind inside constraint_expr
            self.write("use.cpp", "import semantic_member_requires;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Tagged")
            t["record"]["constructors"][0]["constraint_expr"] = {
                "kind": "not-a-valid-kind",
                "location": {"file": "semantic_member_requires.cppm", "line": 8, "column": 5},
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_record_spaceship(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_record_spaceship.cppm",
                         "semantic-record-spaceship.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_record_spaceship.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_record_spaceship.cfmi")
            saved = json.loads(
                (self.path / "semantic_record_spaceship.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"ordering": "strong_ordering"', dumped)
            self.assertIn('"ordering": "weak_ordering"', dumped)
            self.assertIn('"ordering": "partial_ordering"', dumped)
            (self.path / "semantic_record_spaceship.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_record_spaceship.cfmi",
                        "semantic-record-spaceship.cpp")
            self.fixture("semantic_record_spaceship.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_record_spaceship.cppm", "-o", "srs.o",
                        "--module-semantic-only", "--module-output=srs.cfmi")
            (self.path / "semantic_record_spaceship.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=srs.cfmi",
                        "semantic-record-spaceship.cpp", "srs.o", "-o",
                        "srs-app")
            self.assertEqual(
                subprocess.run([self.path / "srs-app"],
                               timeout=15).returncode, 0)
            # Tamper: invalid ordering category
            self.write("use.cpp", "import semantic_record_spaceship;")
            image = copy.deepcopy(saved)
            rec = next(r for r in image["units"][0]["declarations"]["records"]
                       if r["name"] == "Point")
            m = next(x for x in rec["methods"] if x["name"] == "operator<=>")
            m["ordering"] = "bogus_ordering"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_structured_bindings(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_structured_bindings.cppm",
                         "semantic-structured-bindings.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_structured_bindings.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_structured_bindings.cfmi")
            saved = json.loads(
                (self.path / "semantic_structured_bindings.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "bind"', dumped)
            (self.path / "semantic_structured_bindings.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_structured_bindings.cfmi",
                        "semantic-structured-bindings.cpp")
            self.fixture("semantic_structured_bindings.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_structured_bindings.cppm", "-o", "ssb.o",
                        "--module-semantic-only", "--module-output=ssb.cfmi")
            (self.path / "semantic_structured_bindings.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=ssb.cfmi",
                        "semantic-structured-bindings.cpp", "ssb.o", "-o",
                        "ssb-app")
            self.assertEqual(
                subprocess.run([self.path / "ssb-app"],
                               timeout=15).returncode, 0)
            self.write("use.cpp", "import semantic_structured_bindings;")
            # Tamper 1: duplicate binding name
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "sum_pair")
            t["function"]["return_expr"]["names"] = ["x", "x"]
            self.write("bad1.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad1.cfmi", "use.cpp")
            # Tamper 2: invalid decl kind "ptr" on bind
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "sum_pair")
            t["function"]["return_expr"]["decl"] = "ptr"
            self.write("bad2.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad2.cfmi", "use.cpp")
            # Tamper 3: range-for with both "name" and "names"
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "sum_pairs")
            t["function"]["return_expr"]["body"]["first"]["name"] = "x"
            self.write("bad3.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad3.cfmi", "use.cpp")

        def test_semantic_nested_class(self):
            flags = ("--target=vm", "-std=c++23")
            for name in ("semantic_nested_class.cppm",
                         "semantic-nested-class.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_nested_class.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_nested_class.cfmi")
            saved = json.loads(
                (self.path / "semantic_nested_class.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"nested_classes"', dumped)
            (self.path / "semantic_nested_class.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_nested_class.cfmi",
                        "semantic-nested-class.cpp")
            self.fixture("semantic_nested_class.cppm")
            self.invoke("", "-std=c++23", "-c",
                        "semantic_nested_class.cppm", "-o", "snc.o",
                        "--module-semantic-only", "--module-output=snc.cfmi")
            (self.path / "semantic_nested_class.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2", "--module-file=snc.cfmi",
                        "semantic-nested-class.cpp", "snc.o", "-o",
                        "snc-app")
            self.assertEqual(
                subprocess.run([self.path / "snc-app"],
                               timeout=15).returncode, 0)

        def test_semantic_template_enum(self):
            flags = ("--target=vm", "-std=c++23")
            for name in ("semantic_template_enum.cppm",
                         "semantic-template-enum.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_enum.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_enum.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_enum.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"nested_enums"', dumped)
            (self.path / "semantic_template_enum.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_enum.cfmi",
                        "semantic-template-enum.cpp")
            self.fixture("semantic_template_enum.cppm")
            self.invoke("", "-std=c++23", "-c",
                        "semantic_template_enum.cppm", "-o", "ste.o",
                        "--module-semantic-only", "--module-output=ste.cfmi")
            (self.path / "semantic_template_enum.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2", "--module-file=ste.cfmi",
                        "semantic-template-enum.cpp", "ste.o", "-o",
                        "ste-app")
            self.assertEqual(
                subprocess.run([self.path / "ste-app"],
                               timeout=15).returncode, 0)

        def test_semantic_member_templates(self):
            flags = ("--target=vm", "-std=c++23")
            for name in ("semantic_member_templates.cppm",
                         "semantic-member-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_member_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_member_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_member_templates.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"member_templates"', dumped)
            (self.path / "semantic_member_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_member_templates.cfmi",
                        "semantic-member-templates.cpp")
            self.write("bad_mt.cpp",
                       "import semantic_member_templates;\n"
                       "int main() { return Box<int>{1}.add_wide(short{2}); }\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_member_templates.cfmi",
                            "bad_mt.cpp")
            self.fixture("semantic_member_templates.cppm")
            self.invoke("", "-std=c++23", "-c",
                        "semantic_member_templates.cppm", "-o", "smt.o",
                        "--module-semantic-only", "--module-output=smt.cfmi")
            (self.path / "semantic_member_templates.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2", "--module-file=smt.cfmi",
                        "semantic-member-templates.cpp", "smt.o", "-o",
                        "smt-app")
            self.assertEqual(
                subprocess.run([self.path / "smt-app"],
                               timeout=15).returncode, 0)

        def test_semantic_delete_decay(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_delete_decay.cppm",
                         "semantic-delete-decay.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_delete_decay.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_delete_decay.cfmi")
            saved = json.loads(
                (self.path / "semantic_delete_decay.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"deletion_message": "no copy"', dumped)
            self.assertIn('"deletion_message": "no assign"', dumped)
            self.assertIn('"deletion_message": "not allowed"', dumped)
            self.assertIn('"deletion_message": "blocked call"', dumped)
            self.assertIn('"kind": "decay-copy"', dumped)
            (self.path / "semantic_delete_decay.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_delete_decay.cfmi",
                        "semantic-delete-decay.cpp")
            for snippet, code, msg in (
                ("Guarded<int> a{1}; Guarded<int> b{a};",
                 "E.copy.deleted", "no copy"),
                ("Guarded<int> a{1}; Guarded<int> b{2}; b = a;",
                 "E.overload.deleted", "no assign"),
                ("Guarded<int> a{1}; a.forbidden();",
                 "E.overload.deleted", "not allowed"),
                ("forbid_call(42);",
                 "E.overload.deleted", "blocked call"),
            ):
                self.write("bad.cpp",
                           "import semantic_delete_decay;\n"
                           f"int main() {{ {snippet} }}\n")
                err = self.diagnostic(
                    code, *flags, "-fsyntax-only",
                    "--module-file=semantic_delete_decay.cfmi", "bad.cpp")
                self.assertIn(msg, err["message"])
            self.fixture("semantic_delete_decay.cppm")
            self.invoke("", "-std=c++26", "-c", "semantic_delete_decay.cppm",
                        "-o", "sdd.o", "--module-semantic-only",
                        "--module-output=sdd.cfmi")
            (self.path / "semantic_delete_decay.cppm").unlink()
            self.invoke("", "-std=c++26", "-O2", "--module-file=sdd.cfmi",
                        "semantic-delete-decay.cpp", "sdd.o", "-o", "sdd-app")
            self.assertEqual(
                subprocess.run([self.path / "sdd-app"],
                               timeout=15).returncode, 0)

        def test_semantic_ttp(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_ttp.cppm", "semantic-ttp.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_ttp.cppm",
                        "--module-semantic-only", "-o", "semantic_ttp.cfmi")
            saved = json.loads((self.path / "semantic_ttp.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "template-param"', dumped)
            (self.path / "semantic_ttp.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_ttp.cfmi", "semantic-ttp.cpp")
            templates = {t["name"]: t for t in
                         saved["units"][0]["declarations"]["templates"]}
            outer = templates["OuterValue"]["parameters"][1]["parameters"][1]
            self.assertTrue(outer["outer_default"])
            self.assertEqual(outer["default_value"]["right"]["index"], 1)
            constraint = templates["Checked"]["parameters"][0]["head_constraint"]
            deep = templates["DeepValue"]["parameters"][1]["parameters"][1]
            total = deep["parameters"][1]["default_value"]
            # Outer N, middle M and inner I are visible at this point.
            self.assertEqual([total["right"]["index"],
                              total["left"]["right"]["index"],
                              total["left"]["left"]["index"]], [0, 1, 2])
            above = templates["Above"]["parameters"][1]
            self.assertTrue(above["outer_constraint"])
            check = above["head_constraint"]
            self.assertEqual(check["left"]["index"], 2)
            self.assertEqual(check["right"]["index"], 0)
            self.write("invalid.cpp", "import semantic_ttp; using Bad = Checked<Count, 1>;")
            self.diagnostic("E.template", *flags, "-fsyntax-only",
                            "--module-file=semantic_ttp.cfmi", "invalid.cpp")
            forward = templates["Forward"]
            head = forward["parameters"][0]["parameters"]
            self.assertTrue(head[0]["pack"])
            arg = forward["target"]["arguments"][0]
            self.assertTrue(arg["expand"])
            self.assertEqual(arg["index"], 1)
            group = templates["Group"]["parameters"][0]["parameters"]
            higher = templates["Apply"]
            nested = higher["parameters"][0]["parameters"][0]
            self.assertEqual(nested["kind"], "template")
            defaults = templates["Counts"]["parameters"][0]["parameters"]
            self.assertEqual(defaults[1]["default_value"]["left"]["index"], 0)
            self.write("import.cpp", "import semantic_ttp;")
            for item, key, value in (
                (outer, "outer_default", None),
                (deep["parameters"][1], "outer_default", None),
                (total["left"]["left"], "index", 3),
                (above, "outer_constraint", None),
                (check["right"], "index", 3),
                (higher["parameters"][0], "outer_constraint", True),
                (constraint["left"], "index", 2),
                (higher["target"]["arguments"][0], "index", 2),
                (nested, "parameters", []),
                (defaults[1]["default_value"]["left"], "index", 1),
                (defaults[0], "default_value", None),
                (group[0], "pack", True),
                (head[0], "pack", False),
                (arg, "expand", False),
                (arg, "index", 2),
                (head[0], "value_type", "int"),
                (templates["Triple"]["target"], "arguments", [
                    templates["Sequence"]["target"]["arguments"][0]]),
            ):
                with self.subTest(key=key, value=value):
                    previous = item.get(key)
                    item[key] = value
                    self.write("bad.cfmi", json.dumps(saved))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "import.cpp")
                    if previous is None:
                        del item[key]
                    else:
                        item[key] = previous
            self.fixture("semantic_ttp.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_ttp.cppm", "-o",
                        "sttp.o", "--module-semantic-only",
                        "--module-output=sttp.cfmi")
            (self.path / "semantic_ttp.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sttp.cfmi",
                        "semantic-ttp.cpp", "sttp.o", "-o", "sttp-app")
            self.assertEqual(
                subprocess.run([self.path / "sttp-app"],
                               timeout=15).returncode, 0)

        def test_semantic_fn_pack(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_fn_pack.cppm", "semantic-fn-pack.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_fn_pack.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_fn_pack.cfmi")
            saved = json.loads(
                (self.path / "semantic_fn_pack.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"method_pack": true', dumped)
            (self.path / "semantic_fn_pack.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_fn_pack.cfmi",
                        "semantic-fn-pack.cpp")
            templates = saved["units"][0]["declarations"]["templates"]
            weighted = next(t for t in templates if t["name"] == "weighted")
            fixed, pack = weighted["function"]["parameters"]
            pack["type"] = fixed["type"]
            self.write("bad.cfmi", json.dumps(saved))
            self.write("use.cpp", "import semantic_fn_pack;")
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")
            self.fixture("semantic_fn_pack.cppm")
            self.invoke("", "-std=c++26", "-c", "semantic_fn_pack.cppm",
                        "-o", "sfp.o", "--module-semantic-only",
                        "--module-output=sfp.cfmi")
            (self.path / "semantic_fn_pack.cppm").unlink()
            self.invoke("", "-std=c++26", "-O2", "--module-file=sfp.cfmi",
                        "semantic-fn-pack.cpp", "sfp.o", "-o", "sfp-app")
            self.assertEqual(
                subprocess.run([self.path / "sfp-app"],
                               timeout=15).returncode, 0)

        def test_semantic_requires_expr(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_requires_expr.cppm",
                         "semantic-requires-expr.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_requires_expr.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_requires_expr.cfmi")
            saved = json.loads(
                (self.path / "semantic_requires_expr.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "requires"', dumped)
            (self.path / "semantic_requires_expr.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_requires_expr.cfmi",
                        "semantic-requires-expr.cpp")
            self.write("bad_req.cpp",
                       "import semantic_requires_expr;\n"
                       "int x = read_val(WideHolder{1});\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_requires_expr.cfmi",
                            "bad_req.cpp")
            self.fixture("semantic_requires_expr.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_requires_expr.cppm",
                        "-o", "sre.o", "--module-semantic-only",
                        "--module-output=sre.cfmi")
            (self.path / "semantic_requires_expr.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sre.cfmi",
                        "semantic-requires-expr.cpp", "sre.o", "-o", "sre-app")
            self.assertEqual(
                subprocess.run([self.path / "sre-app"],
                               timeout=15).returncode, 0)

        def test_semantic_decltype(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_decltype.cppm", "semantic-decltype.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_decltype.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_decltype.cfmi")
            saved = json.loads(
                (self.path / "semantic_decltype.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "decltype"', dumped)
            (self.path / "semantic_decltype.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_decltype.cfmi",
                        "semantic-decltype.cpp")
            self.fixture("semantic_decltype.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_decltype.cppm",
                        "-o", "sdt.o", "--module-semantic-only",
                        "--module-output=sdt.cfmi")
            (self.path / "semantic_decltype.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sdt.cfmi",
                        "semantic-decltype.cpp", "sdt.o", "-o", "sdt-app")
            self.assertEqual(
                subprocess.run([self.path / "sdt-app"],
                               timeout=15).returncode, 0)

        def test_semantic_deduced_return(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_deduced_return.cppm",
                         "semantic-deduced-return.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_deduced_return.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_deduced_return.cfmi")
            saved = json.loads(
                (self.path / "semantic_deduced_return.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"deduced_result": "auto"', dumped)
            self.assertIn('"deduced_result": "decltype(auto)"', dumped)
            templates = {
                t["name"]: t
                for t in saved["units"][0]["declarations"]["templates"]
            }
            for fn_name in ("abbrev_add", "abbrev_wide", "abbrev_ref"):
                self.assertIn(fn_name, templates)
                self.assertIn("function", templates[fn_name])
            self.assertIn("constraint", templates["abbrev_wide"])
            (self.path / "semantic_deduced_return.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_deduced_return.cfmi",
                        "semantic-deduced-return.cpp")
            self.write("bad_abbrev.cpp",
                       "import semantic_deduced_return;\n"
                       "int x = abbrev_wide(short{1});\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_deduced_return.cfmi",
                            "bad_abbrev.cpp")
            self.fixture("semantic_deduced_return.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_deduced_return.cppm",
                        "-o", "sdr.o", "--module-semantic-only",
                        "--module-output=sdr.cfmi")
            (self.path / "semantic_deduced_return.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sdr.cfmi",
                        "semantic-deduced-return.cpp", "sdr.o", "-o",
                        "sdr-app")
            self.assertEqual(
                subprocess.run([self.path / "sdr-app"],
                               timeout=15).returncode, 0)

        def test_semantic_deduced_arguments(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_auto_argument", "semantic_deduced_type",
                         "semantic_deduced_enum", "semantic_deduced_specialization",
                         "semantic_deduced_pointer", "semantic_deduced_function",
                         "semantic_deduced_object"):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    aliases = image["units"][0]["declarations"]["aliases"]
                    scalar = {"base": "int", "const": False, "volatile": False,
                              "record": False, "layers": []}
                    for alias in aliases:
                        arg, = alias["target"]["arguments"]
                        stored = arg.get("deduced_type")
                        self.assertEqual(stored is None, arg["kind"] == "value")
                        changes = [scalar]
                        if stored:
                            changes.append(None)
                            if arg["kind"] == "function":
                                changes.append(dict(stored, noexcept=False))
                        for change in changes:
                            with self.subTest(alias=alias["name"], change=change):
                                if change is None:
                                    del arg["deduced_type"]
                                else:
                                    arg["deduced_type"] = change
                                self.write("bad.cfmi", json.dumps(image))
                                if stored:
                                    arg["deduced_type"] = stored
                                else:
                                    del arg["deduced_type"]
                                self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                                "--module-file=bad.cfmi", user)

        def test_semantic_auto_nttp(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_auto_nttp.cppm",
                         "semantic-auto-nttp.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_auto_nttp.cppm", "--module-semantic-only",
                        "-o", "semantic_auto_nttp.cfmi")
            saved = json.loads(
                (self.path / "semantic_auto_nttp.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"value_type": "auto"', dumped)
            self.assertIn('"kind": "decltype"', dumped)
            (self.path / "semantic_auto_nttp.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_auto_nttp.cfmi",
                        "semantic-auto-nttp.cpp")
            self.write("bad_wide.cpp",
                       "import semantic_auto_nttp;\n"
                       "int x = wide_add<short{1}>(1);\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_auto_nttp.cfmi",
                            "bad_wide.cpp")
            self.fixture("semantic_auto_nttp.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_auto_nttp.cppm",
                        "-o", "san.o", "--module-semantic-only",
                        "--module-output=san.cfmi")
            (self.path / "semantic_auto_nttp.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=san.cfmi",
                        "semantic-auto-nttp.cpp", "san.o", "-o", "san-app")
            self.assertEqual(
                subprocess.run([self.path / "san-app"],
                               timeout=15).returncode, 0)

        def test_semantic_pack_index(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_pack_index.cppm",
                         "semantic-pack-index.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_pack_index.cppm", "--module-semantic-only",
                        "-o", "semantic_pack_index.cfmi")
            saved = json.loads(
                (self.path / "semantic_pack_index.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "pack-index"', dumped)
            (self.path / "semantic_pack_index.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_pack_index.cfmi",
                        "semantic-pack-index.cpp")
            self.fixture("semantic_pack_index.cppm")
            self.invoke("", "-std=c++26", "-c", "semantic_pack_index.cppm",
                        "-o", "spi.o", "--module-semantic-only",
                        "--module-output=spi.cfmi")
            (self.path / "semantic_pack_index.cppm").unlink()
            self.invoke("", "-std=c++26", "-O2", "--module-file=spi.cfmi",
                        "semantic-pack-index.cpp", "spi.o", "-o", "spi-app")
            self.assertEqual(
                subprocess.run([self.path / "spi-app"],
                               timeout=15).returncode, 0)

        def test_semantic_fold_satisfaction(self):
            self.check_semantic_program("semantic_fold_satisfaction",
                                        "semantic-fold-satisfaction")

        def test_semantic_fold(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_fold.cppm", "semantic-fold.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_fold.cppm",
                        "--module-semantic-only", "-o", "semantic_fold.cfmi")
            saved = json.loads(
                (self.path / "semantic_fold.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "fold"', dumped)
            (self.path / "semantic_fold.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_fold.cfmi",
                        "semantic-fold.cpp")
            self.fixture("semantic_fold.cppm")
            self.invoke("", "-std=c++20", "-c", "semantic_fold.cppm", "-o",
                        "sf.o", "--module-semantic-only",
                        "--module-output=sf.cfmi")
            (self.path / "semantic_fold.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sf.cfmi",
                        "semantic-fold.cpp", "sf.o", "-o", "sf-app")
            self.assertEqual(
                subprocess.run([self.path / "sf-app"],
                               timeout=15).returncode, 0)

        def test_semantic_template_dtor_body(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_template_dtor_body.cppm",
                         "semantic-template-dtor-body.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_dtor_body.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_dtor_body.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_dtor_body.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"destructors"', dumped)
            self.assertIn('"body"', dumped)
            (self.path / "semantic_template_dtor_body.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_dtor_body.cfmi",
                        "semantic-template-dtor-body.cpp")
            self.fixture("semantic_template_dtor_body.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_template_dtor_body.cppm", "-o", "stdb.o",
                        "--module-semantic-only", "--module-output=stdb.cfmi")
            (self.path / "semantic_template_dtor_body.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=stdb.cfmi",
                        "semantic-template-dtor-body.cpp", "stdb.o", "-o",
                        "stdb-app")
            self.assertEqual(
                subprocess.run([self.path / "stdb-app"],
                               timeout=15).returncode, 0)

        def test_semantic_array_ref(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_array_ref.cppm",
                         "semantic-array-ref.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_array_ref.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_array_ref.cfmi")
            saved = json.loads(
                (self.path / "semantic_array_ref.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_array_ref.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_array_ref.cfmi",
                        "semantic-array-ref.cpp")
            self.fixture("semantic_array_ref.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_array_ref.cppm", "-o", "sar.o",
                        "--module-semantic-only", "--module-output=sar.cfmi")
            (self.path / "semantic_array_ref.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=sar.cfmi",
                        "semantic-array-ref.cpp", "sar.o", "-o",
                        "sar-app")
            self.assertEqual(
                subprocess.run([self.path / "sar-app"],
                               timeout=15).returncode, 0)

        def test_semantic_template_using(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_template_using.cppm",
                         "semantic-template-using.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_using.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_using.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_using.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"member_usings"', dumped)
            (self.path / "semantic_template_using.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_using.cfmi",
                        "semantic-template-using.cpp")
            templates = saved["units"][0]["declarations"]["templates"]
            derived = next(t for t in templates if t["name"] == "Derived")
            members = derived["record"]["member_usings"]
            value_type = next(m for m in members if m["name"] == "value_type")
            self.assertTrue(value_type["typename"])
            value_type["constructor"] = True
            self.write("bad.cfmi", json.dumps(saved))
            self.write("use.cpp", "import semantic_template_using;")
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")
            self.fixture("semantic_template_using.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_template_using.cppm", "-o", "stu.o",
                        "--module-semantic-only", "--module-output=stu.cfmi")
            (self.path / "semantic_template_using.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=stu.cfmi",
                        "semantic-template-using.cpp", "stu.o", "-o",
                        "stu-app")
            self.assertEqual(
                subprocess.run([self.path / "stu-app"],
                               timeout=15).returncode, 0)

        def test_semantic_template_using_access(self):
            flags = ("--target=vm", "-std=c++23")
            self.write("access.cppm", """export module access;
export template<class B> struct Expose : B {
  using B::item;
};
export template<class B> struct TypeOnly : B {
  using typename B::item;
};
export template<class B> struct Unrelated {
  using typename B::item;
};
""")
            self.invoke("", *flags, "--precompile", "access.cppm",
                        "--module-semantic-only", "-o", "access.cfmi")
            (self.path / "access.cppm").unlink()
            for member, code in (("int item;", "E.member.access"),
                                 ("void item() {}", "E.member.access"),
                                 ("using item = int;", "E.member.access"),
                                 ("int other;", "E.sema")):
                with self.subTest(member=member):
                    self.write("use.cpp", "import access; class Secret { " + member
                               + " }; Expose<Secret> object;")
                    error = self.diagnostic(code, *flags, "-fsyntax-only",
                                            "--module-file=access.cfmi", "use.cpp")
                    self.assertEqual(error["location"]["file"], "access.cppm")
                    self.assertEqual(error["location"]["line"], 3)
            for name, member, code in (
                    ("TypeOnly", "int item;", "E.lookup.type"),
                    ("TypeOnly", "void item();", "E.lookup.type"),
                    ("Unrelated", "using item = int;", "E.class.conversion")):
                with self.subTest(name=name, member=member):
                    self.write("use.cpp", "import access; struct Base { " + member
                               + " }; " + name + "<Base> object;")
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=access.cfmi", "use.cpp")
                    base = " : Base" if name == "TypeOnly" else ""
                    self.write("plain.cpp", "struct Base { " + member + " }; "
                               + "struct Derived" + base + " { using typename Base::item; };")
                    self.diagnostic(code, *flags, "-fsyntax-only", "plain.cpp")

        def test_semantic_template_deferred_signature(self):
            flags = ("--target=vm", "-std=c++23")
            source = """export module lazy;
export template<class T> struct Product {
  using Missing = typename T::missing;
};
export template<class T> struct Box {
  Product<T> identity(Product<T> v) const { return v; }
  Product<T> make() const { return {}; }
  int answer() const { return 42; }
};
"""
            self.write("lazy.cppm", source)
            self.invoke("", *flags, "--precompile", "lazy.cppm",
                        "--module-semantic-only", "-o", "lazy.cfmi")
            (self.path / "lazy.cppm").unlink()
            direct = source.replace("export module lazy;", "").replace("export ", "")
            for prefix, args, filename in ((direct, (), "use.cpp"),
                                           ("import lazy;", ("--module-file=lazy.cfmi",),
                                            "lazy.cppm")):
                with self.subTest(provider=filename):
                    start = prefix + "\nint main() { Box<int> b{}; "
                    self.write("use.cpp", start + "return b.answer(); }")
                    self.check_result(*flags, *args, "use.cpp")
                    self.write("use.cpp", start + "b.make(); return 0; }")
                    error = self.diagnostic("E.lookup.type", *flags, "-fsyntax-only",
                                            *args, "use.cpp")
                    self.assertEqual(error["location"]["file"], filename)
                    self.assertEqual(error["location"]["line"], 3)

        def test_semantic_special_constraints(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_special_constraints.cppm",
                         "semantic-special-constraints.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_special_constraints.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_special_constraints.cfmi")
            saved = json.loads(
                (self.path / "semantic_special_constraints.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"noexcept_expr"', dumped)
            self.assertIn('"constraint_expr"', dumped)
            self.assertIn('"destructors"', dumped)
            (self.path / "semantic_special_constraints.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_special_constraints.cfmi",
                        "semantic-special-constraints.cpp")
            self.fixture("semantic_special_constraints.cppm")
            self.invoke("", "-std=c++20", "-c",
                        "semantic_special_constraints.cppm", "-o", "ssc.o",
                        "--module-semantic-only", "--module-output=ssc.cfmi")
            (self.path / "semantic_special_constraints.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=ssc.cfmi",
                        "semantic-special-constraints.cpp", "ssc.o", "-o",
                        "ssc-app")
            self.assertEqual(
                subprocess.run([self.path / "ssc-app"],
                               timeout=15).returncode, 0)
            self.write("use.cpp", "import semantic_special_constraints;")
            # Tamper: both noexcept and noexcept_expr on destructor
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Cell")
            t["record"]["destructors"][0]["noexcept"] = True
            self.write("bad1.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad1.cfmi", "use.cpp")
            # Tamper: both noexcept and noexcept_expr on defaulted_eq
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Cell")
            t["record"]["defaulted_eqs"][0]["noexcept"] = True
            self.write("bad2.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad2.cfmi", "use.cpp")

        def test_semantic_cross_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_cross_base.cppm",
                         "semantic_cross_use.cppm",
                         "semantic-cross-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_cross_base.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_cross_base.cfmi")
            self.invoke("", *flags, "--precompile",
                        "semantic_cross_use.cppm",
                        "--module-file=semantic_cross_base.cfmi",
                        "--module-semantic-only", "-o",
                        "semantic_cross_use.cfmi")
            saved = json.loads(
                (self.path / "semantic_cross_use.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_cross_base.cppm").unlink()
            (self.path / "semantic_cross_use.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_cross_base.cfmi",
                        "--module-file=semantic_cross_use.cfmi",
                        "semantic-cross-templates.cpp")
            self.fixture("semantic_cross_base.cppm")
            self.fixture("semantic_cross_use.cppm")
            self.invoke("", "-c", "semantic_cross_base.cppm", "-o", "scb.o",
                        "--module-semantic-only", "--module-output=scb.cfmi")
            self.invoke("", "-c", "semantic_cross_use.cppm", "-o", "scu.o",
                        "--module-file=scb.cfmi",
                        "--module-semantic-only", "--module-output=scu.cfmi")
            (self.path / "semantic_cross_base.cppm").unlink()
            (self.path / "semantic_cross_use.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scb.cfmi",
                        "--module-file=scu.cfmi",
                        "semantic-cross-templates.cpp", "scb.o", "scu.o", "-o",
                        "sct-app")
            self.assertEqual(
                subprocess.run([self.path / "sct-app"],
                               timeout=15).returncode, 42)

        def test_semantic_loops(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_loops.cppm", "semantic-loops.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_loops.cppm",
                        "--module-semantic-only", "-o", "semantic_loops.cfmi")
            saved = json.loads(
                (self.path / "semantic_loops.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "while"', dumped)
            self.assertIn('"kind": "for"', dumped)
            self.assertIn('"kind": "break"', dumped)
            self.assertIn('"kind": "continue"', dumped)
            (self.path / "semantic_loops.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_loops.cfmi",
                        "semantic-loops.cpp")
            self.fixture("semantic_loops.cppm")
            self.invoke("", "-c", "semantic_loops.cppm", "-o", "sl.o",
                        "--module-semantic-only", "--module-output=sl.cfmi")
            (self.path / "semantic_loops.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sl.cfmi",
                        "semantic-loops.cpp", "sl.o", "-o", "sl-app")
            self.assertEqual(
                subprocess.run([self.path / "sl-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_loops;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "gcd_t")
            t["function"]["return_expr"] = {
                "kind": "break",
                "location": t["location"],
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_ctor_bodies(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_ctor_bodies.cppm",
                         "semantic-ctor-bodies.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_ctor_bodies.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_ctor_bodies.cfmi")
            saved = json.loads(
                (self.path / "semantic_ctor_bodies.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            t = next(x for x in saved["units"][0]["declarations"]["templates"]
                     if x["name"] == "Bounded")
            self.assertTrue(any("body" in c for c in t["record"]["constructors"]))
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_ctor_bodies.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_ctor_bodies.cfmi",
                        "semantic-ctor-bodies.cpp")
            self.fixture("semantic_ctor_bodies.cppm")
            self.invoke("", "-c", "semantic_ctor_bodies.cppm", "-o",
                        "scb.o", "--module-semantic-only",
                        "--module-output=scb.cfmi")
            (self.path / "semantic_ctor_bodies.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scb.cfmi",
                        "semantic-ctor-bodies.cpp", "scb.o", "-o",
                        "scb-app")
            self.assertEqual(
                subprocess.run([self.path / "scb-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_ctor_bodies;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Bounded")
            ctor = next(c for c in t["record"]["constructors"] if "body" in c)
            ctor["body"] = {"kind": "bogus", "location": ctor["location"]}
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_inherited_fields(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_inherited_fields.cppm",
                         "semantic-inherited-fields.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_inherited_fields.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_inherited_fields.cfmi")
            saved = json.loads(
                (self.path / "semantic_inherited_fields.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_inherited_fields.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_inherited_fields.cfmi",
                        "semantic-inherited-fields.cpp")
            self.fixture("semantic_inherited_fields.cppm")
            self.invoke("", "-c", "semantic_inherited_fields.cppm", "-o",
                        "sif.o", "--module-semantic-only",
                        "--module-output=sif.cfmi")
            (self.path / "semantic_inherited_fields.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sif.cfmi",
                        "semantic-inherited-fields.cpp", "sif.o", "-o",
                        "sif-app")
            self.assertEqual(
                subprocess.run([self.path / "sif-app"],
                               timeout=15).returncode, 42)

        def test_semantic_delegating_ctor(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_delegating_ctor.cppm",
                         "semantic-delegating-ctor.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_delegating_ctor.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_delegating_ctor.cfmi")
            saved = json.loads(
                (self.path / "semantic_delegating_ctor.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"delegating": true', dumped)
            (self.path / "semantic_delegating_ctor.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_delegating_ctor.cfmi",
                        "semantic-delegating-ctor.cpp")
            self.fixture("semantic_delegating_ctor.cppm")
            self.invoke("", "-c", "semantic_delegating_ctor.cppm", "-o",
                        "sdc.o", "--module-semantic-only",
                        "--module-output=sdc.cfmi")
            (self.path / "semantic_delegating_ctor.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sdc.cfmi",
                        "semantic-delegating-ctor.cpp", "sdc.o", "-o",
                        "sdc-app")
            self.assertEqual(
                subprocess.run([self.path / "sdc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_delegating_ctor;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Pair")
            t["record"]["constructors"][0]["initializers"][0]["target"] = "a"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_calls(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_calls.cppm",
                         "semantic-template-calls.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_calls.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_calls.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_calls.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"template_args":', dumped)
            (self.path / "semantic_template_calls.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_calls.cfmi",
                        "semantic-template-calls.cpp")
            self.fixture("semantic_template_calls.cppm")
            self.invoke("", "-c", "semantic_template_calls.cppm", "-o",
                        "stc.o", "--module-semantic-only",
                        "--module-output=stc.cfmi")
            (self.path / "semantic_template_calls.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stc.cfmi",
                        "semantic-template-calls.cpp", "stc.o", "-o",
                        "stc-app")
            self.assertEqual(
                subprocess.run([self.path / "stc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_calls;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "explicit_call")
            t["function"]["return_expr"]["template_args"] = [
                {"kind": "type-parameter", "index": 99}
            ]
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_dep_member_type(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_dep_member_type.cppm",
                         "semantic-dep-member-type.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_dep_member_type.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_dep_member_type.cfmi")
            saved = json.loads(
                (self.path / "semantic_dep_member_type.cfmi").read_text())
            self.assertEqual(saved["format"], "cfcpp.semantic/1")
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"members":', dumped)
            (self.path / "semantic_dep_member_type.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_dep_member_type.cfmi",
                        "semantic-dep-member-type.cpp")
            self.fixture("semantic_dep_member_type.cppm")
            self.invoke("", "-c", "semantic_dep_member_type.cppm", "-o",
                        "sdmt.o", "--module-semantic-only",
                        "--module-output=sdmt.cfmi")
            (self.path / "semantic_dep_member_type.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sdmt.cfmi",
                        "semantic-dep-member-type.cpp", "sdmt.o", "-o",
                        "sdmt-app")
            self.assertEqual(
                subprocess.run([self.path / "sdmt-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_dep_member_type;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "ValueOf")
            t["target"]["members"] = ["bad::name"]
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_local_vars(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_local_vars.cppm",
                         "semantic-local-vars.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_local_vars.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_local_vars.cfmi")
            saved = json.loads(
                (self.path / "semantic_local_vars.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "let"', dumped)
            self.assertIn('"kind": "let-constexpr"', dumped)
            (self.path / "semantic_local_vars.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_local_vars.cfmi",
                        "semantic-local-vars.cpp")
            self.fixture("semantic_local_vars.cppm")
            self.invoke("", "-c", "semantic_local_vars.cppm", "-o", "slv.o",
                        "--module-semantic-only", "--module-output=slv.cfmi")
            (self.path / "semantic_local_vars.cppm").unlink()
            self.invoke("", "-O2", "--module-file=slv.cfmi",
                        "semantic-local-vars.cpp", "slv.o", "-o", "slv-app")
            self.assertEqual(
                subprocess.run([self.path / "slv-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_local_vars;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "hyp_sq")
            init = t["function"]["return_expr"]["init"]
            t["function"]["return_expr"]["init"] = {
                "kind": "let",
                "location": init["location"],
                "name": "bad",
                "init": init,
                "body": init,
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_trailing_requires(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_trailing_requires.cppm",
                         "semantic-trailing-requires.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_trailing_requires.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_trailing_requires.cfmi")
            saved = json.loads(
                (self.path / "semantic_trailing_requires.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"trailing_constraint"', dumped)
            (self.path / "semantic_trailing_requires.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_trailing_requires.cfmi",
                        "semantic-trailing-requires.cpp")
            self.write("bad_call.cpp",
                       "import semantic_trailing_requires;\n"
                       "int f(){return safe_dbl(char{1});}")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_trailing_requires.cfmi",
                            "bad_call.cpp")
            self.fixture("semantic_trailing_requires.cppm")
            self.invoke("", "-c", "semantic_trailing_requires.cppm", "-o",
                        "strq.o", "--module-semantic-only",
                        "--module-output=strq.cfmi")
            (self.path / "semantic_trailing_requires.cppm").unlink()
            self.invoke("", "-O2", "--module-file=strq.cfmi",
                        "semantic-trailing-requires.cpp", "strq.o", "-o",
                        "strq-app")
            self.assertEqual(
                subprocess.run([self.path / "strq-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_trailing_requires;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "safe_dbl")
            tc = t["function"]["trailing_constraint"]
            t["function"]["trailing_constraint"] = {
                "kind": "if",
                "location": tc["location"],
                "condition": tc,
                "then": tc,
                "else": tc,
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_alias_mapping(self):
            unit = "semantic_alias_mapping.cppm"
            user = "semantic-alias-mapping.cpp"
            self.fixture(unit)
            self.fixture(user)
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                        "-o", "aliases.cfmi")
            (self.path / unit).unlink()
            self.check_result(*flags, "--module-file=aliases.cfmi", user)

        def test_semantic_value_mappings(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic-value-mapping", "semantic-argument-values",
                         "semantic-bound-size", "semantic-bound-width"):
                with self.subTest(name=name):
                    unit = name.replace("-", "_") + ".cppm"
                    user = name + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "mapping.cfmi")
                    saved = json.loads((self.path / "mapping.cfmi").read_text())
                    self.assertNotIn("tokens", saved["units"][0])
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=mapping.cfmi", user)

        def test_semantic_concept_expansion(self):
            for name in ("nested", "prefix", "result-local", "result-kind", "result-no-values",
                         "offset", "type-fold", "query-bound", "result-decltype", "member-empty"):
                with self.subTest(case=name):
                    case = "semantic-apply-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))
                    if name not in ("nested", "prefix", "result-local", "result-kind"):
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    templates = image["units"][0]["declarations"]["templates"]
                    via, = [t["constraint"] for t in templates if t["name"] == "Via"]
                    if name == "nested":
                        # An expansion inside Box cannot supply the outer ellipsis.
                        arg, = via["arguments"]
                        args = arg["pattern"]["pattern"]["arguments"]
                        args.pop(0)
                        self.assertTrue(args[0]["expand"])
                    elif name == "prefix":
                        # The length of the expansion cannot fill a fixed slot.
                        via["arguments"].pop(0)
                    else:
                        req, = via["requirements"]
                        if name == "result-kind":
                            # All takes only constants, including its first argument.
                            req["concept"] = "All"
                        else:
                            arg, = req["concept_args"]
                            operand = arg["pattern"]["expression"]["right"]["operand"]
                            self.assertEqual(operand["kind"], "method-parameter")
                            operand["index"] = 1
                    self.write("bad.cfmi", json.dumps(image))
                    self.write("unused.cpp", "import " + case.replace("-", "_") + ";\n")
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi", "unused.cpp")

        def test_semantic_concept_head_expansion(self):
            for name in ("prefix", "result", "sizes", "empty", "classes", "fold"):
                with self.subTest(case=name):
                    case = "semantic-apply-head-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(26,))
                    if name == "prefix":
                        image = json.loads((self.path / "api.cfmi").read_text())
                        templates = image["units"][0]["declarations"]["templates"]
                        fn, = [t for t in templates if t["name"] == "eval"]
                        fn["constraint"]["arguments"].pop(0)
                        self.write("bad.cfmi", json.dumps(image))
                        self.write("unused.cpp", "import " + case.replace("-", "_") + ";\n")
                        self.diagnostic("E.module.image", "-std=c++26", "--target=vm",
                                        "-fsyntax-only", "--module-file=bad.cfmi", "unused.cpp")

        def test_semantic_hidden_concept_arguments(self):
            # Hidden helpers have no export-index entry to catch a bad argument.
            self.write("api.cppm", """\
export module typed;
template<class... Ts> concept Types = sizeof...(Ts)>0;
template<int... Ns> concept Values = sizeof...(Ns)>0;
template<class R, int... Ns> concept Check = sizeof(R)==4 && sizeof...(Ns)>0;
template<class... Ts> concept ByType = Types<Ts...>;
template<class... Ts> concept ByValue = Values<sizeof(Ts)...>;
template<class... Ts> concept Typed = requires(int x) { { x } -> Types<Ts...>; };
template<class... Ts> concept Sized = requires(int x) { { x } -> Check<sizeof(Ts)...>; };
template<template<class...> concept C, class... Ts>
  requires C<Ts...> int by_type() { return 42; }
template<template<int...> concept C, class... Ts>
  requires C<sizeof(Ts)...> int by_value() { return 42; }
template<template<class, class...> concept C, class... Ts>
  requires requires(int x) { { x } -> C<Ts...>; } int typed_result(){return 42;}
template<template<class, int...> concept C, class... Ts>
  requires requires(int x) { { x } -> C<sizeof(Ts)...>; } int sized_result(){return 42;}
template<template<class, class> concept C, class T>
  requires requires(int x){ { x } -> C<T>; } int fixed(){return 42;}
export template<class... Ts>
  requires (ByType<Ts...> && ByValue<Ts...> && Typed<Ts...> && Sized<Ts...>)
  int check() { return 42; }
""")
            flags = ("-std=c++26", "--target=vm")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.write("use.cpp", "import typed;\nint main() { return check<int>(); }")
            self.check_result(*flags, "--module-file=api.cfmi", "use.cpp")
            self.write("unused.cpp", "import typed;\n")
            saved = (self.path / "api.cfmi").read_text()

            def arguments(c):
                if "arguments" in c:
                    return c, "arguments"
                return c["requirements"][0], "concept_args"

            pairs = (("ByType", "ByValue"), ("Typed", "Sized"),
                     ("by_type", "by_value"), ("typed_result", "sized_result"))
            for first, second in (*pairs, *((b, a) for a, b in pairs),
                                  ("fixed", None), ("Typed", None)):
                with self.subTest(target=first, source=second):
                    image = json.loads(saved)
                    templates = image["units"][0]["declarations"]["templates"]
                    constraints = {t["name"]: t["constraint"] for t in templates}
                    target, key = arguments(constraints[first])
                    if second:
                        # Each argument is valid in isolation. The referenced
                        # head determines which kind of pack can expand here.
                        source, other = arguments(constraints[second])
                        target[key] = source[other]
                    elif first == "fixed":
                        del target[key]
                    else:
                        del target["concept"]
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "unused.cpp")

        def test_semantic_atomic_mappings(self):
            for name in ("mapped-alias-mixed", "mapped-alias-pack", "mapped-default-chain",
                         "mapped-template", "mapped-array", "mapped-arg", "query-alignment",
                         "query-unsigned", "query-condition", "query-chain", "query-values",
                         "projected-matrix", "projected-value-default", "projected-composed",
                         "projected-array-reference", "projected-unused", "projected-capture",
                         "projected-mixed-heads", "projected-exception", "projected-same-call",
                         "projected-same-nested", "projected-fixed-size"):
                with self.subTest(case=name):
                    case = "semantic-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

        def test_semantic_enclosing_constraints(self):
            for year, name in ((20, "outer-forward"), (20, "outer-size-concept"),
                               (26, "enclosing-global"), (26, "enclosing-requires"),
                               (26, "enclosing-disjunction"), (26, "enclosing-copy")):
                with self.subTest(case=name):
                    case = "semantic-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(year,))

            diagnostics = self.sources.parent / "diagnostics"
            for year, name in ((20, "outer-depth"), (20, "outer-constant-positions"),
                               (26, "enclosing-forward"), (26, "enclosing-forward-pack"),
                               (26, "enclosing-copy")):
                with self.subTest(case=name):
                    group, suffix = name.split("-", 1)
                    unit = f"semantic_{group}_bad_{suffix.replace('-', '_')}.cppm"
                    self.write(unit, (diagnostics / "units" / unit).read_text())
                    self.write("use.cpp", (diagnostics / f"module-{name}.cpp").read_text())
                    flags = ("--target=vm", f"-std=c++{year}")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                unit, "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.diagnostic("E.overload.ambiguous", *flags, "-fsyntax-only",
                                    "--module-file=api.cfmi", "use.cpp")

        def test_semantic_immediate_signatures(self):
            for name in ("function", "member", "member-template", "static", "constructor",
                         "pack", "default-copy", "default-assign"):
                with self.subTest(case=name):
                    case = "semantic-reflection-signature-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(26,))

        def test_semantic_immediate_declaration(self):
            for name, declaration in (("deleted-copy", "X(const X &"),
                                      ("deleted-assign", "operator=(const X &"),
                                      ("deleted-method", "void f(T)"), ("unused", "int f(T)")):
                with self.subTest(case=name):
                    case = "semantic-reflection-signature-" + name
                    module = case.replace("-", "_")
                    self.check_semantic_program(module, case, years=(26,))
                    # The same class template accepts an integer. Substituting
                    # a reflection makes the unused signature ill-formed.
                    self.write("use.cpp", f"import {module};\n"
                               "static_assert(sizeof(X<decltype(^^::)>) > 0);")
                    problem = self.diagnostic("E.reflect.function", "--target=vm", "-std=c++26",
                                              "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")
                    location = problem["location"]
                    self.assertEqual(Path(location["file"]).name, module + ".cppm")
                    lines = (self.sources / "units" / (module + ".cppm")).read_text().splitlines()
                    self.assertIn(declaration, lines[location["line"] - 1])

        def test_semantic_static_constraints(self):
            for name in ("copy", "assignment", "constructor", "fallback", "list",
                         "method-head", "method-order", "pack", "global", "lookup"):
                with self.subTest(case=name):
                    case = "semantic-static-constraint-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

            # The last module has both a namespace Q and a static Q. Bind
            # the latter independently in two specializations of the same image.
            flags = ("--target=vm", "-std=c++20")
            self.write("use.cpp", "import semantic_static_constraint_lookup;\n"
                       "int main() { return X<0>{}.f() == 1 ? X<4>{}.f() : 0; }")
            self.check_result(*flags, "--module-file=api.cfmi", "use.cpp")
            image = json.loads((self.path / "api.cfmi").read_text())
            templates = image["units"][0]["declarations"]["templates"]
            cls, = [t for t in templates if t["name"] == "X"]
            method = cls["record"]["methods"][0]
            use = method["constraint_expr"]["arguments"][0]["expression"]
            self.assertEqual((use["kind"], use["name"]), ("field", "Q"))
            use["name"] = "missing"
            self.write("bad.cfmi", json.dumps(image))
            self.write("unused.cpp", "import semantic_static_constraint_lookup;")
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "unused.cpp")

        def test_semantic_transfer_constraints(self):
            for name in ("copy-fallback", "move-copy-fallback", "copy-trivial-strong",
                         "move-inhibit-copy", "copy-assign-disabled", "move-assign-no-trivial"):
                with self.subTest(case=name):
                    case = "semantic-transfer-constraint-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

        def test_semantic_transfer_exceptions(self):
            for kind, arg in (("copy", "a"), ("move", "static_cast<Y &&>(a)")):
                with self.subTest(kind=kind):
                    case = f"semantic-transfer-constraint-{kind}-unused-exception"
                    module = case.replace("-", "_")
                    self.check_semantic_program(module, case, years=(20,))
                    # The same image must diagnose the exception specification
                    # when the importer actually selects this declaration.
                    self.write("use.cpp", f"import {module};\nusing Y = X<int>;\n"
                               f"int main() {{ Y a; Y b({arg}); }}")
                    problem = self.diagnostic("E.lookup.name", "--target=vm", "-std=c++20",
                                              "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")
                    location = problem["location"]
                    self.assertEqual(Path(location["file"]).name, module + ".cppm")
                    lines = (self.sources / "units" / (module + ".cppm")).read_text().splitlines()
                    self.assertIn("T::missing", lines[location["line"] - 1])

        def test_semantic_member_type_aliases(self):
            for name in ("map-alias-const-pointer", "map-alias-collapse",
                         "map-alias-composed", "map-dependent-bound", "map-leading",
                         "type-typedef", "type-pointer-list", "type-noexcept",
                         "type-default-type", "type-requirement-parameter"):
                with self.subTest(case=name):
                    case = "semantic-member-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

            flags = ("--target=vm", "-std=c++20")
            for name, use, code in (
                    ("assert", "X<long long> x;", "E.static_assert"),
                    ("dependent", "X<int> x;", "E.lookup.type"),
                    ("path", "X<int> x;", "E.lookup.type"),
                    ("default-type", "int main() { X<void>{}.f(); }", "E.return"),
                    ("references", "X<void> x;", "E.type.reference")):
                with self.subTest(case=name):
                    module = "semantic_member_type_" + name.replace("-", "_")
                    unit = module + ".cppm"
                    self.fixture(unit)
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                unit, "-o", "types.cfmi")
                    (self.path / unit).unlink()
                    self.write("use.cpp", f"import {module};\n{use}")
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=types.cfmi", "use.cpp")

        def test_semantic_member_alias_positions(self):
            self.check_semantic_program("semantic_member_type_pointer_list",
                                        "semantic-member-type-pointer-list", years=(20,))
            image = json.loads((self.path / "api.cfmi").read_text())
            cls, = image["units"][0]["declarations"]["templates"]
            record = cls["record"]
            alias, = record["aliases"]
            first, second = record["fields"]
            for item, layers in ((alias, 1), (first, 2), (second, 1)):
                with self.subTest(name=item["name"]):
                    use = item["type"]
                    self.assertEqual((use["kind"], use["index"]), ("parameter", 0))
                    self.assertEqual([p["kind"] for p in use["layers"]], ["pointer"] * layers)
                    use["index"] = 1
                    self.write("bad.cfmi", json.dumps(image))
                    use["index"] = 0
                    self.write("unused.cpp", "import semantic_member_type_pointer_list;")
                    self.diagnostic("E.module.image", "--target=vm", "-std=c++20",
                                    "-fsyntax-only", "--module-file=bad.cfmi", "unused.cpp")

        def test_semantic_empty_concept_id(self):
            for case, year in (("semantic-query-default", 20),
                               ("semantic-empty-head-implicit", 26)):
                with self.subTest(case=case):
                    self.check_semantic_program(case.replace("-", "_"), case, years=(year,))
                    image = json.loads((self.path / "api.cfmi").read_text())
                    templates = image["units"][0]["declarations"]["templates"]
                    # A defaulted head accepts C<>. Removing the default must
                    # invalidate the same reference even before a call is made.
                    if year == 20:
                        concept, = [t for t in templates if t["name"] == "Via"]
                        head = concept["parameters"]
                        use, = [t["constraint"]["left"] for t in templates
                                if t.get("constraint", {}).get("operator") == "&&"]
                        self.assertEqual(use["name"], "Via")
                    else:
                        fn, = [t for t in templates if t["name"] == "test"]
                        head = fn["parameters"][0]["parameters"]
                        use = fn["constraint"]
                        self.assertEqual(use["parameter"], 0)
                    self.assertEqual(use["arguments"], [])
                    del head[0]["default_type"]
                    self.write("bad.cfmi", json.dumps(image))
                    self.write("unused.cpp", "import " + case.replace("-", "_") + ";\n")
                    self.diagnostic("E.module.image", f"-std=c++{year}", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi", "unused.cpp")

        def check_template_bindings(self, names, inspect):
            flags = ("--target=vm", "-std=c++26")
            for name in names:
                with self.subTest(name=name):
                    unit = "semantic_" + name.replace("-", "_") + ".cppm"
                    user = f"semantic-{name}.cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "bindings.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=bindings.cfmi", user)
                    image = json.loads((self.path / "bindings.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    templates = image["units"][0]["declarations"]["templates"]
                    for field, change in inspect(name, {t["name"]: t for t in templates}):
                        with self.subTest(change=change):
                            saved = field.copy()
                            field.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            field.clear()
                            field.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_nominated_sets(self):
            def inspect(name, items):
                if name not in ("nominate-pair", "nominate-qid", "nominate-three"):
                    return []
                call = items["run"]["function"]["return_expr"]
                paths = call["lookup_paths"]
                self.assertEqual(set(paths), {"A::pick", "B::pick", "C::pick"}
                                 if name == "nominate-three" else {"A::pick", "B::pick"})
                if name == "nominate-qid":
                    self.assertNotIn("unqualified", call)
                    self.assertEqual(call["callee"], "API::pick")
                else:
                    self.assertIs(call["unqualified"], True)
                    self.assertEqual(call["callee"], "pick")
                return [(call, {"lookup_paths": []}), (call, {"lookup_paths": paths[:1]}),
                        (call, {"lookup_paths": [paths[0], paths[0]]}),
                        (call, {"lookup_paths": [paths[0], "B::other"]}),
                        (call, {"lookup_paths": [paths[0], "::pick"]}),
                        (call, {"lookup_paths": [paths[0], "A::int::pick"]}),
                        (call, {"adl_only": True}),
                        (call["arguments"][0], {"lookup_paths": paths})]

            self.check_template_bindings(
                ("nominate-pair", "nominate-rev", "nominate-three", "nominate-nested",
                 "nominate-qual", "nominate-abs", "nominate-alias", "nominate-diamond",
                 "nominate-same", "nominate-inline", "nominate-pointer", "nominate-id",
                 "nominate-qid", "nominate-empty", "nominate-adlbetter", "nominate-qualno",
                 "nominate-cycle"),
                inspect)

        def test_global_namespace_in_template_definition(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("lookup.cppm", """export module lookup;
namespace root {
  namespace inner { inline int pick(long) { return 40; } }
  template<class T> struct Traits { static constexpr int n = 2; };
}
namespace api = root;
export namespace lib {
  namespace root {
    namespace inner { inline int pick(int) { return 1; } }
    template<class T> struct Traits { static constexpr int n = 3; };
  }
  template<class T> int call(T x) { return ::root::inner::pick(x); }
  template<class T> int count() { return ::api::Traits<T>::n; }
}""")
            self.write("main.cpp", """import lookup;
int main() { return lib::call(0) + lib::count<int>(); }""")
            self.check_result(*flags, "lookup.cppm", "main.cpp")
            for mode in ("full", "semantic"):
                args = ("--module-semantic-only",) if mode == "semantic" else ()
                self.invoke("", *flags, "--precompile", "lookup.cppm", *args,
                            "-o", mode + ".cfmi")
            (self.path / "lookup.cppm").unlink()
            for mode in ("full", "semantic"):
                with self.subTest(mode=mode):
                    self.check_result(*flags, "--module-file=" + mode + ".cfmi", "main.cpp")
            # A namespace nested in lib cannot satisfy an absolute qualifier.
            self.write("bad.cppm", """export module bad;
namespace root {}
export namespace lib {
  namespace root { namespace inner { inline int pick(int) { return 1; } } }
  template<class T> int call(T x) { return ::root::inner::pick(x); }
}""")
            self.diagnostic("E.lookup.name", *flags, "-fsyntax-only", "bad.cppm")

        def test_semantic_nominated_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_nominate_pair.cppm")
            self.invoke("", *flags, "--precompile", "semantic_nominate_pair.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_nominate_pair.cppm").unlink()
            for decl, code in (("", "E.overload.none"),
                               ("operator int() const; operator long() const;",
                                "E.overload.ambiguous")):
                with self.subTest(decl=decl):
                    self.write("use.cpp", f"import semantic_nominate_pair; struct X {{ {decl} }};\n"
                               "int main() { return run(X{}); }")
                    self.diagnostic(code, *flags, "-fsyntax-only", "--module-file=api.cfmi",
                                    "use.cpp")

        def test_semantic_adl_bindings(self):
            def inspect(name, items):
                if name not in ("adl-only", "adl-explicit", "adl-empty", "adl-before",
                                "adl-near", "adl-hiding", "adl-overloads"):
                    return []
                entry = items["run" if name in ("adl-only", "adl-explicit", "adl-empty",
                                                "adl-before") else "API::run"]
                call = entry["function"]["return_expr"]
                self.assertEqual(call["kind"], "call")
                self.assertIs(call["unqualified"], True)
                if entry["name"] == "API::run":
                    self.assertNotIn("adl_only", call)
                    self.assertEqual(call["callee"], "API::pick")
                    return [(call, {"adl_only": True})]
                self.assertIs(call["adl_only"], True)
                self.assertEqual(call["callee"], "pick")
                return [(call, {"unqualified": False}), (call, {"adl_only": 1}),
                        (call, {"callee": "detail::pick"}), (call, {"callee": "int"}),
                        (call["arguments"][0], {"adl_only": True})]

            self.check_template_bindings(
                ("adl-only", "adl-friend", "adl-templated", "adl-empty", "adl-explicit",
                 "adl-value", "adl-publicbase", "adl-assoc", "adl-nest", "adl-pack",
                 "adl-fold", "adl-cond", "adl-before", "adl-near", "adl-hiding",
                 "adl-overloads", "adl-over", "using-alias", "using-aliasid", "using-plain",
                 "using-template", "using-late", "using-fallback", "using-mixed",
                 "using-repeated", "using-split", "using-indirect", "using-adl",
                 "using-def", "using-latetemplate", "using-during", "using-after",
                 "using-both", "using-earlynested"),
                inspect)

        def test_semantic_adl_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_adl_only.cppm")
            self.invoke("", *flags, "--precompile", "semantic_adl_only.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_adl_only.cppm").unlink()
            for decl, arg, code in (
                    ("int pick(int);", "1", "E.lookup.name"),
                    ("namespace N { struct X {}; int pick(X) = delete; }",
                     "N::X{}", "E.overload.deleted"),
                    ("namespace N { struct X {}; int pick(X, int); }",
                     "N::X{}", "E.overload.none")):
                with self.subTest(decl=decl):
                    self.write("use.cpp", f"import semantic_adl_only; {decl}\n"
                               f"int main() {{ return run({arg}); }}")
                    self.diagnostic(code, *flags, "-fsyntax-only", "--module-file=api.cfmi",
                                    "use.cpp")

        def test_semantic_linkage(self):
            self.check_semantic_program("semantic_link_external", "semantic-link-external")
            self.check_template_bindings(
                ("link-alias", "link-tdef", "link-chaina", "link-visible", "link-deft",
                 "link-cxxclass", "link-ctype", "link-cxxobj", "link-cxxtpl", "link-ctplpair",
                 "link-cmixed", "link-cchain", "link-crecord", "link-concept", "link-vcxx",
                 "link-late", "link-ordinary", "link-shownmix", "link-shownself"),
                lambda name, items: [])

        def test_global_fragment_namespace_lookup(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.hpp", """namespace empty {}
namespace api {
  using Index = int;
  struct Key { Index value; };
  template<class T> struct Box { T item; };
  enum class Mode { one = 1 };
  inline int offset = 2;
  inline constexpr int eval(Index i) { return i; }
  inline constexpr int eval(Key k) { return k.value; }
  inline namespace v1 {
    template<class T> constexpr T get(Box<T> b) { return b.item; }
  }
  int hidden();
}""")
            self.write("api.cppm", """module;
#include "api.hpp"
export module facade;
using namespace empty;
export namespace api {
  using ::api::Index, ::api::Key, ::api::Box;
  using ::api::Mode, ::api::offset, ::api::eval;
  using ::api::get;
}""")
            self.write("use.cpp", """import facade;
int main() {
  api::Box<api::Index> b{20};
  return api::eval(api::Key{api::get(b)}) + api::eval(19)
       + api::offset + int(api::Mode::one);
}""")
            self.write("hidden.cpp", "import facade;\nint main() {return api::hidden();}")
            self.check_result(*flags, "api.cppm", "use.cpp")
            for name, mode in (("full", ()), ("import", ("--module-import-only",))):
                self.invoke("", *flags, "--precompile", *mode, "api.cppm", "-o", name + ".cfmi")
            (self.path / "api.cppm").unlink()
            (self.path / "api.hpp").unlink()
            self.check_result(*flags, "--module-file=facade=full.cfmi", "use.cpp")
            for name in ("full", "import"):
                image = "--module-file=facade=" + name + ".cfmi"
                self.invoke("", *flags, "-fsyntax-only", image, "use.cpp")
                self.diagnostic("E.lookup.name", *flags, "-fsyntax-only", image, "hidden.cpp")

        def test_dependent_adl_header_contexts(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.cppm", """export module api;
export template<class T> int run(T value) { return select(value); }""")
            self.write("other.hpp", """namespace plugin {
  template<class T> int select(T) { return 1; }
}""")
            self.write("other.cppm", """module;
#include "other.hpp"
export module other;
export int unrelated() { return 0; }""")
            self.write("client.hpp", """namespace plugin {
  struct Item { operator long() const { return 42; } };
  inline int select(long x) { return int(x); }
}""")
            self.write("use.cpp", """import other;
import api;
#include "client.hpp"
int main() { return run(plugin::Item{}); }""")
            # The private template would be an exact match. Only the
            # converting overload is visible from the instantiation.
            self.check_result(*flags, "other.cppm", "api.cppm", "use.cpp")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.check_result(*flags, "--module-file=api.cfmi", "other.cppm", "use.cpp")
            self.write("bad.cpp", """import other;
import api;
namespace plugin { struct Item {}; }
int main() { return run(plugin::Item{}); }""")
            self.diagnostic("E.lookup.name", *flags, "-fsyntax-only",
                            "--module-file=api.cfmi", "other.cppm", "bad.cpp")

        def test_dependent_adl_private_importer(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.cppm", """export module api;
export template<class T> int run(T value) { return select(value); }""")
            self.write("client.cppm", """export module client;
import api;
namespace app {
  struct Item {};
  int select(Item) { return 20; }
  struct Other {};
  template<class T> int select(T) { return 22; }
}
export int result() { return run(app::Item{}) + run(app::Other{}); }""")
            self.write("use.cpp", "import client;\nint main() { return result(); }")
            self.check_result(*flags, "api.cppm", "client.cppm", "use.cpp")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.check_result(*flags, "--module-file=api.cfmi", "client.cppm", "use.cpp")
            self.write("hidden.cpp", "import client;\napp::Item x;")
            self.diagnostic("E.lookup.type", *flags, "-fsyntax-only", "--module-file=api.cfmi",
                            "client.cppm", "hidden.cpp")

        def test_header_adl_nondependent(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("fallback.hpp", """namespace client {
  struct X { constexpr operator long() const { return 1; } };
  inline int pick(long) { return 20; }
}""")
            self.write("api.cppm", """module;
#include "fallback.hpp"
export module api;
export template<class T> int run(T x) {
  return pick(client::X{}) + pick(x);
}""")
            self.write("use.cpp", """#include "fallback.hpp"
import api;
namespace client { int pick(X) { return 22; } }
int main() { return run(client::X{}); }""")
            self.check_result(*flags, "api.cppm", "use.cpp")
            self.invoke("", *flags, "--precompile", "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.check_result(*flags, "--module-file=api.cfmi", "use.cpp")

        def test_import_preserves_header_lookup(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.hpp", """template<class T, class E> struct Box { T item; };
namespace api {
  struct Error {};
  struct Reply { int data; };
  template<class T> using Result = Box<T, Error>;
  template<class T> T take(Result<T> r) { return r.item; }
  inline Result<Reply> read() { return {{20}}; }
  constexpr int adjust(long) { return 11; }
  template<class T> constexpr int scale(T) { return 11; }
  template<class T> int score(T x) { return adjust(x) + ::api::scale(x); }
  constexpr int adjust(int) { return 1; }
  constexpr int scale(int) { return 2; }
}""")
            self.write("api.cppm", """module;
#include "api.hpp"
export module facade;
export namespace api {
  using ::api::Result, ::api::Error, ::api::Reply;
  using ::api::take, ::api::read, ::api::adjust, ::api::scale, ::api::score;
}""")
            self.write("use.cpp", """import facade;
int main() { return api::take(api::read()).data + api::score(0); }""")
            self.write("hidden.cpp", """import facade;
Box<api::Reply, api::Error> raw;""")
            self.check_result(*flags, "api.cppm", "use.cpp")
            for name, mode in (("full", ()), ("import", ("--module-import-only",))):
                self.invoke("", *flags, "--precompile", *mode, "api.cppm", "-o", name + ".cfmi")
            (self.path / "api.cppm").unlink()
            (self.path / "api.hpp").unlink()
            self.check_result(*flags, "--module-file=facade=full.cfmi", "use.cpp")
            for name in ("full", "import"):
                image = "--module-file=facade=" + name + ".cfmi"
                self.invoke("", *flags, "-fsyntax-only", image, "use.cpp")
                missing = self.diagnostic("E.template", *flags, "-fsyntax-only", image, "hidden.cpp")
                self.assertIn("no matching class template 'Box'", missing["message"])

        def test_earlier_overload_before_import(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("pick.hpp", "namespace api { constexpr int pick(int) { return 42; } }")
            self.write("a.cppm", """module;
#include "pick.hpp"
export module A;
export int other();""")
            self.write("b.cppm", """module;
#include "pick.hpp"
export module B;
export namespace api { using ::api::pick; }""")
            # A has already read the header but has not exported pick.
            # B must neither move an earlier declaration nor add a new
            # overload to the definition context of call.
            for before, expected in (("", 11), ('#include "pick.hpp"\n', 42)):
                self.write("main.cpp", before + """import A;
namespace api {
  constexpr int pick(long) { return 11; }
  template<class T> int call(T x) { return pick(x); }
}
import B;
int main() { return api::pick(0) == 42 ? api::call(0) : 1; }""")
                self.check_result(*flags, "a.cppm", "b.cppm", "main.cpp", expected=expected)
                self.write("direct.cpp", (self.path / "main.cpp").read_text().replace("import A;", ""))
                self.check_result(*flags, "b.cppm", "direct.cpp", expected=expected)

        def test_global_fragment_overload_sets(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("ops.hpp", """namespace api {
  constexpr int choose(int) {return 20;}
  constexpr int other(int) {return 21;}
}""")
            self.write("api.cppm", """module;
#include "ops.hpp"
export module ops;
export namespace api {
  constexpr int choose(long) {return 1;}
  constexpr int other(double) {return 2;}
  constexpr int sum() {return choose(0) + ::api::other(0);}
}""")
            self.write("use.cpp", """import ops;
int main() {return api::sum()+api::choose(0);}""")
            self.check_result(*flags, "api.cppm", "use.cpp")
            self.invoke("", *flags, "--precompile", "api.cppm", "-o", "ops.cfmi")
            self.check_result(*flags, "--module-file=ops.cfmi", "use.cpp")

        def test_header_expansions(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("define.inc", """namespace config {
template<class T = int> struct TYPE { T value; };
constexpr int get(TYPE<> x) { return x.value + BONUS; }
}""")
            self.write("common.hpp", """#pragma once
#define TYPE First
#define BONUS 1
#include "define.inc"
#undef TYPE
#undef BONUS""")
            self.write("both.hpp", """#pragma once
#include "common.hpp"
#define TYPE Second
#define BONUS 2
#include "define.inc"
#undef TYPE
#undef BONUS""")
            self.write("A.cppm", """module;
#include "common.hpp"
export module A;
export namespace config { using ::config::First; }
export constexpr int first() { return config::get(config::First<>{19}); }""")
            self.write("B.cppm", """module;
#include "both.hpp"
export module B;
export namespace config { using ::config::Second; }
export constexpr int second() { return config::get(config::Second<>{20}); }""")
            self.write("use.cpp", """import A;
import B;
int main() {return first()+second();}""")
            self.write("back.cpp", """import B;
import A;
int main() {return first()+second();}""")
            for consumer in ("use.cpp", "back.cpp"):
                self.check_result(*flags, consumer, "A.cppm", "B.cppm")

            images = []
            for name in ("A", "B"):
                image = name + ".cfmi"
                self.invoke("", *flags, "--precompile", name + ".cppm", "-o", image)
                images.append("--module-file=" + name + "=" + image)
            # Only the first expansion is present in the consumer. Importing
            # the second class must not expose its private function overload.
            self.write("private.cpp", """import B;
#include "common.hpp"
int main() {return config::get(config::Second<>{40});}""")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            *images, "private.cpp")

            for name in ("A.cppm", "B.cppm", "common.hpp", "both.hpp", "define.inc"):
                (self.path / name).unlink()
            for consumer in ("use.cpp", "back.cpp"):
                self.check_result(*flags, *images, consumer)

        def test_private_header_namespace_bindings(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("original.hpp", """namespace source {
using Index = int;
constexpr int value() { return 42; }
}
namespace api { using source::Index; using namespace source; }
namespace local = source;
using namespace source;""")
            self.write("bridge.cppm", """module;
#include "original.hpp"
export module bridge;
export namespace source { using ::source::value; }
export namespace api { using ::api::Index; }
export namespace forwarded = ::local;""")
            self.invoke("", *flags, "--precompile", "bridge.cppm", "-o", "bridge.cfmi")
            image = "--module-file=bridge=bridge.cfmi"
            self.write("use.cpp", """import bridge;
int main() { api::Index x = forwarded::value(); return x; }""")
            self.check_result(*flags, image, "use.cpp")
            for path in ("local::value", "api::value", "value"):
                with self.subTest(path=path):
                    caller = f"int main() {{return {path}();}}"
                    self.write("use.cpp", "import bridge;\n" + caller)
                    self.diagnostic("E.lookup.name", *flags, "-fsyntax-only", image, "use.cpp")
                    self.write("use.cpp", 'import bridge;\n#include "original.hpp"\n' + caller)
                    self.check_result(*flags, image, "use.cpp")
            # A directive written in the importer restores its own lookup
            # without making the provider's namespace alias visible.
            self.write("use.cpp", """import bridge;
using namespace source;
int main() {return value();}""")
            self.check_result(*flags, image, "use.cpp")

        def test_header_namespace_conflicts(self):
            prefix = 'module;\n#include "original.hpp"\nexport module bridge;\n'
            for original, extension in (
                ("namespace Item {}", "struct Item {};"),
                ("namespace Item {}", "enum class Item {};"),
                ("struct Item {};", "namespace Item {}"),
                ("namespace Item = ::base;", "namespace Item {}"),
                ("namespace Item {}", "namespace Item = ::base;"),
            ):
                with self.subTest(original=original, extension=extension):
                    self.write("original.hpp", "namespace base {} namespace N {" + original + "}")
                    self.write("bridge.cppm", prefix + "namespace N {" + extension + "}")
                    self.diagnostic("E.namespace.conflict", "--target=vm", "-std=c++20",
                                    "-fsyntax-only", "bridge.cppm")

        def test_header_class_boundaries(self):
            flags = ("--target=vm", "-std=c++23")
            self.write("A.cppm", """module;
#include "a.hpp"
export module A;
export namespace N { using ::N::Item; }""")
            self.write("use.cpp", "import B;\nint main() {return answer();}")

            def layout(image):
                return next(row["record"] for row in image["exports"]
                            if row["name"] == "N::Item")

            definition = "struct Item { int value; };"
            forward = "struct Item;"
            for a, b in ((definition, forward), (forward, definition), (forward, forward)):
                with self.subTest(a=a, b=b):
                    self.write("a.hpp", "namespace N {" + a + "}")
                    self.write("b.hpp", "namespace N {" + b + "}")
                    complete = definition in (a, b)
                    value = "N::Item{42}.value" if complete else "sizeof(N::Item*) ? 42 : 0"
                    self.write("B.cppm", """module;
#include "b.hpp"
export module B;
export import A;
export constexpr int answer() {return """ + value + ";}")
                    self.invoke("", *flags, "--precompile", "A.cppm", "-o", "A.cfmi")
                    self.invoke("", *flags, "--precompile", "B.cppm", "--module-file=A=A.cfmi",
                                "-o", "B.cfmi")
                    image = json.loads((self.path / "B.cfmi").read_bytes())
                    original = layout(image["units"][0])
                    self.assertEqual(original["location"]["file"], "a.hpp")
                    self.assertEqual(original["complete"], a == definition)
                    self.assertEqual(layout(image)["complete"], complete)
                    if complete:
                        owner = "a.hpp" if a == definition else "b.hpp"
                        self.assertEqual(layout(image)["location"]["file"], owner)
                    self.check_result(*flags, "--module-file=B=B.cfmi", "use.cpp")

                    # The provider's independently captured index still has to
                    # agree, including the class-key location and completeness.
                    original["location"]["line"] += 1
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=B=bad.cfmi", "use.cpp")

        def test_header_class_fragments(self):
            flags = ("--target=vm", "-std=c++23")
            self.write("member.inc", """Element n;
constexpr int read() const { return n; }""")
            for name, element in (("First", "int"), ("Second", "long")):
                self.write(name + ".hpp", f"""struct {name} {{
  using Element = {element};
#include "member.inc"
}};""")
            self.write("A.cppm", """module;
#include "Second.hpp"
export module A;
export constexpr int a() {return Second{17}.read();}""")
            self.write("B.cppm", """module;
#include "First.hpp"
#include "Second.hpp"
export module B;
export constexpr int b() {return First{20}.read() + Second{5}.read();}""")
            images = []
            for name in ("A", "B"):
                image = name + ".cfmi"
                self.invoke("", *flags, "--precompile", name + ".cppm", "-o", image)
                images.append("--module-file=" + name + "=" + image)
            for direction in ("AB", "BA"):
                with self.subTest(direction=direction):
                    imports = "".join(f"import {name};\n" for name in direction)
                    self.write("use.cpp", imports + "int main() {return a() + b();}")
                    self.check_result(*flags, *images, "use.cpp")
                    self.check_result(*flags, "A.cppm", "B.cppm", "use.cpp")

        def test_header_enum_redeclarations(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("first.cppm", """module;
#include "a.hpp"
export module first;
export namespace N { using ::N::Code; }""")
            self.write("second.cppm", """module;
#include "b.hpp"
export module second;
export import first;
export int value() {return int(N::Code::answer);}""")
            self.write("use.cpp", "import second;\nint main() {return value();}")
            for head in ("enum class Code", "enum Code : int"):
                opaque, definition = head + ";", head + " { answer = 42 };"
                for a, b in ((opaque, definition), (definition, opaque)):
                    with self.subTest(a=a, b=b):
                        self.write("a.hpp", "namespace N {" + a + "}")
                        self.write("b.hpp", "namespace N {" + b + "}")
                        self.invoke("", *flags, "--precompile", "first.cppm", "-o", "first.cfmi")
                        self.invoke("", *flags, "--module-file=first=first.cfmi", "--precompile",
                                    "second.cppm", "-o", "second.cfmi")
                        self.check_result(*flags, "--module-file=second=second.cfmi", "use.cpp")
            self.write("a.hpp", "namespace N {enum class Code {answer = 42};}")
            self.write("b.hpp", "namespace N {enum class Code : unsigned;}")
            self.invoke("", *flags, "--precompile", "first.cppm", "-o", "first.cfmi")
            self.diagnostic("E.enum.base", *flags, "--module-file=first=first.cfmi",
                            "-fsyntax-only", "second.cppm")

        def test_global_fragment_redeclaration(self):
            flags = ("--target=vm", "-std=c++20", "-fsyntax-only")
            cases = (
                ("int f(); int g();", "export using ::f; int g();"),
                ("int f(const int);", "int f(int);"),
                ("int f(int a[2]);", "int f(int *x);"),
                ("int f(int, ...);", "int f(int, ...);"),
                ("struct X {}; int f(X);", "int f(X n) {return 42;}"),
                ("namespace api {int f(int);}", "namespace api {int f(int);}"),
                ("struct X;", "struct X {int n;};"),
                ("namespace api {struct X;}", "namespace api {struct X {int n;};}"),
                ("namespace api {enum class E;}", "namespace api {enum class E {a};}"),
                ("enum class E;", "enum class E {a};"),
                ("namespace api {extern int x;}", "namespace api {int x = 42;}"),
                ("template<class T> struct A;", "template<class T> struct A {T n;};"),
                ("template<class T> using A = T;", "template<class U> using A = U;"),
                ("template<class T> extern T x;", "template<class T> T x = T(42);"),
                ("template<class T> T get(T);", "template<class U> U get(U x) {return x;}"),
            )
            prefix = 'module;\n#include "decls.hpp"\nexport module provider;\n'
            for header, body in cases:
                with self.subTest(header=header):
                    self.write("decls.hpp", header)
                    self.write("api.cppm", prefix + body)
                    error = self.diagnostic("E.module.redeclaration", *flags, "api.cppm")
                    self.assertEqual(error["location"]["line"], 4)

            self.write("decls.hpp", """int f(); int g(int); int sum(int, ...);
struct X; extern int v;
template<class T> T get(T);
""")
            self.write("api.cppm", prefix + """export using ::f;
export int g(long n) {return int(n);}
export int sum(int n) {return n;}
export template<class U> U get(U *p) {return *p;}
extern "C++" {struct X {int n;}; int v = 42;}
namespace local {int g(int n) {return n;}}
""")
            self.invoke("", *flags, "api.cppm")

        def test_hidden_header_attachment(self):
            # Importing a unit does not implicitly import the names in its
            # global module fragment. Keep the header visible only to the
            # provider and check a different overload in its named purview.
            flags = ("--target=vm", "-std=c++20")
            self.write("decls.hpp", """int f(int); int f(short);
extern int v;
struct Item;
template<class T> int pick(T *);""")
            self.write("api.cppm", """module;
#include "decls.hpp"
export module api;
export int f(long n) {return int(n + 1);}""")
            for body in (
                "int main() {return f(41);}",
                """struct Item {int i;};
int v = 42;
int f(int n) {return n;}
int main() {return f(short(Item{v}.i));}""",
                """template<class T> int pick(T p) {return *p;}
int main() {int v = 42; return pick(&v);}""",
                """template<class T> int pick(T p) {return *p;}
int main() {int v = 42; return pick<int*>(&v);}""",
            ):
                with self.subTest(body=body):
                    self.write("use.cpp", "import api;\n" + body)
                    self.check_result(*flags, "api.cppm", "use.cpp")

            for body, code in (
                ("int main() {int v = 42; return pick(&v);}", "E.lookup.name"),
                ("using Fn = int (*)(short); Fn ptr = f;", "E.type.conversion"),
            ):
                with self.subTest(body=body):
                    self.write("use.cpp", "import api;\n" + body)
                    error = self.diagnostic(code, *flags, "-fsyntax-only",
                                            "api.cppm", "use.cpp")
                    self.assertEqual(error["location"]["line"], 2)

            self.write("other.cppm", """export module other;
import api;
struct Item {int i;};
int v = 42;
int f(int n) {return n;}
export int run() {return f(Item{v}.i);}""")
            self.write("use.cpp", "import other;\nint main() {return run();}")
            self.check_result(*flags, "api.cppm", "other.cppm", "use.cpp")

        def test_redeclaration_after_import(self):
            flags = ("--target=vm", "-std=c++20")
            base = self.sources.parent / "diagnostics"
            for name in ("func", "fstat", "fns", "fext", "obj", "objd", "record",
                         "recorddef", "enum", "enumdef", "temp", "atpl", "ftpl", "classlink",
                         "fdmi", "fdmi2", "fdmi3", "fdmi4", "fdiffnt", "vtmi", "fcon"):
                with self.subTest(name=name):
                    module = "attach_cross_" + name
                    unit = module + ".cppm"
                    user = "module-attach-import-" + name + ".cpp"
                    self.write(unit, (base / "units" / unit).read_text())
                    use = (base / user).read_text()
                    self.write(user, use)
                    direct = self.diagnostic("E.module.redeclaration", *flags,
                                             "-fsyntax-only", unit, user)
                    self.invoke("", *flags, "--precompile", unit,
                                "--module-semantic-only", "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.assertEqual(direct, self.diagnostic(
                        "E.module.redeclaration", *flags, "-fsyntax-only",
                        "--module-file=api.cfmi", user))
                    self.write("bridge.cppm", f"export module bridge; export import {module};")
                    self.invoke("", *flags, "--precompile", "bridge.cppm",
                                "--module-file=api.cfmi", "--module-semantic-only",
                                "-o", "bridge.cfmi")
                    (self.path / "bridge.cppm").unlink()
                    (self.path / "api.cfmi").unlink()
                    self.write(user, use.replace("import " + module, "import bridge"))
                    self.diagnostic("E.module.redeclaration", *flags, "-fsyntax-only",
                                    "--module-file=bridge.cfmi", user)

        def test_semantic_global_attachment(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_link_external.cppm")
            self.invoke("", *flags, "--precompile", "semantic_link_external.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_link_external.cppm").unlink()
            image = json.loads((self.path / "api.cfmi").read_text())
            decls = image["units"][0]["declarations"]
            global_module = decls["global_module"]
            self.assertEqual(global_module["names"], ["detail::input", "detail::offset"])
            orders = {f["name"]: f["order"] for f in decls["functions"]}
            self.assertEqual(global_module["overloads"], sorted(orders.values()))
            self.assertFalse(any(f["exported"] for f in decls["functions"]))
            self.write("use.cpp", "import semantic_link_external; int f(){return detail::add(1);}")
            self.diagnostic("E.lookup.name", *flags, "-fsyntax-only",
                            "--module-file=api.cfmi", "use.cpp")
            self.write("use.cpp", "import semantic_link_external;")
            order = orders["detail::twice"]
            intro = next(u["order"] for u in decls["using_declarations"] if "order" in u)
            for change in ({"names": ["unknown"]}, {"names": ["api::input"]},
                           {"names": ["detail::offset"] * 2}, {"overloads": [0]},
                           {"overloads": [intro]}, {"overloads": [order, order]},
                           {"overloads": [order]}):
                with self.subTest(change=change):
                    bad = copy.deepcopy(image)
                    bad["units"][0]["declarations"]["global_module"].update(change)
                    self.write("bad.cfmi", json.dumps(bad))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_using_reflections(self):
            flags = ("--target=vm", "-std=c++26")
            base = self.sources.parent / "diagnostics"
            for name in ("record", "alias", "enum", "obj", "func", "ftmpl", "template",
                         "concept", "enitem", "enall", "classenum", "nested", "method",
                         "field", "chain", "ctype", "local"):
                with self.subTest(name=name):
                    module = "reflect_import_" + name
                    unit = module + ".cppm"
                    user = "reflect-import-" + name + ".cpp"
                    self.write(unit, (base / "units" / unit).read_text())
                    use = (base / user).read_text()
                    self.write(user, use)
                    direct = self.diagnostic("E.reflect.using", *flags, "-fsyntax-only",
                                             unit, user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.assertEqual(direct, self.diagnostic(
                        "E.reflect.using", *flags, "-fsyntax-only", "--module-file=api.cfmi",
                        user))
                    if name in ("record", "func", "nested", "enall", "template", "chain"):
                        self.write("bridge.cppm", f"export module bridge; export import {module};")
                        self.invoke("", *flags, "--precompile", "bridge.cppm",
                                    "--module-file=api.cfmi", "--module-semantic-only",
                                    "-o", "bridge.cfmi")
                        (self.path / "bridge.cppm").unlink()
                        (self.path / "api.cfmi").unlink()
                        self.write(user, use.replace("import " + module, "import bridge"))
                        self.diagnostic("E.reflect.using", *flags, "-fsyntax-only",
                                        "--module-file=bridge.cfmi", user)

        def test_semantic_attachment_queries(self):
            self.check_template_bindings(
                ("attachment-alias", "attachment-record", "attachment-nested",
                 "attachment-enum", "attachment-hidden", "attachment-template",
                 "attachment-function", "attachment-variable", "attachment-type",
                 "attachment-object"),
                lambda name, items: [])

        def test_semantic_using_positions(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_using_repeated.cppm")
            self.invoke("", *flags, "--precompile", "semantic_using_repeated.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_using_repeated.cppm").unlink()
            self.write("use.cpp", "import semantic_using_repeated;")
            image = json.loads((self.path / "api.cfmi").read_text())
            decls = image["units"][0]["declarations"]
            a, b = decls["using_declarations"]
            first, last = decls["templates"]
            self.assertLess(a["entity"], a["order"])
            self.assertLess(a["order"], first["order"])
            self.assertLess(first["order"], b["entity"])
            self.assertLess(b["entity"], b["order"])
            self.assertLess(b["order"], last["order"])
            for update in ({"order": 0}, {"order": first["order"]},
                           {"entity": -1}, {"entity": first["order"]},
                           {"entity": b["order"]}, {"kind": "object"},
                           {"kind": "template"}, {"target": "API::first"}):
                with self.subTest(update=update):
                    bad = copy.deepcopy(image)
                    bad["units"][0]["declarations"]["using_declarations"][1].update(update)
                    self.write("bad.cfmi", json.dumps(bad))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_call_lookup(self):
            def inspect(name, items):
                if name not in ("lookup-ordinary", "lookup-qualified", "lookup-definition"):
                    return []
                entry = items["run"]
                call = entry["function"]["return_expr"]
                self.assertEqual(call["kind"], "call")
                if name == "lookup-qualified":
                    self.assertNotIn("unqualified", call)
                else:
                    self.assertIs(call["unqualified"], True)
                changes = [(entry, {"order": 0}), (entry, {"order": 99}),
                           (entry, {"definition_order": 99}),
                           (call, {"unqualified": "true"}),
                           (call["arguments"][0], {"unqualified": True})]
                if name == "lookup-definition":
                    self.assertEqual(entry["order"], 1)
                    self.assertEqual(entry["definition_order"], 2)
                    changes += [(entry, {"order": 2}), (entry, {"definition_order": 0})]
                else:
                    self.assertEqual(entry["order"], 2)
                    changes += [(entry, {"definition_order": 1})]
                return changes

            self.check_template_bindings(
                ("lookup-ordinary", "lookup-friend", "lookup-nontemplate",
                 "lookup-qualified", "lookup-namespace", "lookup-explicit-type",
                 "lookup-empty", "lookup-overload", "lookup-late", "lookup-late-function",
                 "lookup-late-template", "lookup-default", "lookup-definition",
                 "lookup-qualified-late", "lookup-explicit-value", "lookup-conversion",
                 "lookup-mixed", "lookup-late-explicit", "lookup-constrained",
                 "parameter-prior-default", "parameter-default-type", "parameter-renamed",
                 "parameter-unnamed", "parameter-void", "parameter-array",
                 "parameter-array-unnamed", "parameter-matrix", "parameter-array-alias",
                 "parameter-array-order", "parameter-array-type", "parameter-function-type",
                 "parameter-array-reference", "lookup-fixed-value", "lookup-fixed-type",
                 "lookup-fixed-scalar", "lookup-fixed-mixed", "lookup-fixed-nested"),
                inspect)

        def test_semantic_lookup_deleted(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_lookup_ordinary.cppm")
            self.invoke("", *flags, "--precompile", "semantic_lookup_ordinary.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_lookup_ordinary.cppm").unlink()
            self.write("use.cpp", """import semantic_lookup_ordinary;
namespace N {
struct X { operator long() const { return 42; } };
int pick(X) = delete;
}
int main() { return run(N::X{}); }
""")
            self.diagnostic("E.overload.deleted", *flags, "-fsyntax-only",
                            "--module-file=api.cfmi", "use.cpp")

        def test_semantic_member_template_id(self):
            def inspect(name, items):
                if name not in ("memberid-scalar", "memberid-type", "memberid-value",
                                "memberid-arrow", "memberid-empty", "memberid-freeempty",
                                "memberid-reference", "memberid-nested"):
                    return []
                call = items["eval"]["function"]["return_expr"]
                kind = {"memberid-arrow": "arrow-call", "memberid-freeempty": "call"}
                self.assertEqual(call["kind"], kind.get(name, "dot-call"))
                arguments = call["template_args"]
                changes = [(call, {"template_args": "invalid"}),
                           (call, {"template_args": [{"kind": "type-parameter", "index": 99}]})]
                if name.endswith("empty"):
                    self.assertEqual(arguments, [])
                    return changes
                self.assertEqual(len(arguments), 1)
                arg = arguments[0]
                changes += [(arg, {"kind": "unknown"}), (call, {"template_args": arguments * 17}),
                            (call["object"], {"template_args": []})]
                if name == "memberid-type":
                    self.assertEqual(arg, {"kind": "type-parameter", "index": 1})
                elif name == "memberid-value":
                    self.assertEqual(arg["kind"], "value")
                    changes += [(arg, {"expression": None})]
                elif name == "memberid-reference":
                    self.assertEqual(arg["type"]["ref"], "lvalue")
                    changes += [(arg["type"], {"ref": "unknown"})]
                elif name == "memberid-nested":
                    self.assertEqual(arg["pattern"]["name"], "Tag")
                    changes += [(arg["pattern"], {"name": "Missing"})]
                else:
                    self.assertEqual(arg, {"kind": "scalar", "type": "int"})
                return changes

            self.check_template_bindings(
                ("memberid-scalar", "memberid-type", "memberid-value", "memberid-arrow",
                 "memberid-base", "memberid-alias", "memberid-empty", "memberid-args",
                 "memberid-receiver", "memberid-staticcall", "memberid-nested",
                 "memberid-ordered", "memberid-defaults", "memberid-constexpr",
                 "memberid-reference", "memberid-chain", "memberid-requirement",
                 "memberid-freeempty", "memberid-argpack"),
                inspect)

        def test_semantic_member_template_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_memberid_scalar.cppm")
            self.invoke("", *flags, "--precompile", "semantic_memberid_scalar.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_memberid_scalar.cppm").unlink()
            for decl, code in (
                    ("struct Target { int get(); };", "E.template"),
                    ("struct Target { int get; };", "E.template"),
                    ("class Target { template<class T> int get(); };", "E.member.access"),
                    ("struct Target { template<int N> int get(); };", "E.overload.none")):
                with self.subTest(decl=decl):
                    self.write("use.cpp", f"import semantic_memberid_scalar; {decl}\n"
                               "int main() { Target t; return eval(t); }")
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=api.cfmi", "use.cpp")

        def test_semantic_global_templates(self):
            for case in ("class", "alias", "prototype", "argument", "pack",
                         "dependent-default", "several", "member", "partial",
                         "write", "qualified", "lookup", "function", "address",
                         "early-call"):
                with self.subTest(case=case):
                    self.check_semantic_program("attach_global_" + case.replace("-", "_"),
                                                "attach-global-" + case)

        def test_semantic_forward_functions(self):
            for case in ("overload", "multiple", "pack", "dependent-default",
                         "address", "specialization", "unevaluated", "handler",
                         "combined", "parameter-requires", "parameter-exception"):
                with self.subTest(case=case):
                    self.check_semantic_program("semantic_fwd_" + case.replace("-", "_"),
                                                "semantic-fwd-" + case)

            flags = ("--target=vm", "-std=c++20", "-fsyntax-only")
            module = "semantic_fwd_parameter_exception"
            self.write("use.cpp", f"import {module};")
            self.fixture(module + ".cppm")
            self.invoke("", "--target=vm", "-std=c++20", "--precompile",
                        "--module-semantic-only", module + ".cppm", "-o", "api.cfmi")
            (self.path / (module + ".cppm")).unlink()
            saved = (self.path / "api.cfmi").read_text()
            self.invoke("", *flags, "--module-file=api.cfmi", "use.cpp")
            for kind in ("missing", "deleted", "body", "index", "type"):
                with self.subTest(kind=kind):
                    unit = json.loads(saved)
                    row = unit["units"][0]
                    self.assertNotIn("tokens", row)
                    fn = row["declarations"]["templates"][0]["function"]
                    self.assertTrue(fn["declaration_only"])
                    self.assertNotIn("return_expr", fn)
                    self.assertNotIn("deleted", fn)
                    expr = fn["noexcept_expr"]
                    self.assertEqual(expr["left"]["operand"]["index"], 0)
                    if kind == "missing":
                        del fn["declaration_only"]
                    elif kind == "deleted":
                        fn["deleted"] = True
                    elif kind == "body":
                        fn["return_expr"] = expr["right"]
                    elif kind == "index":
                        expr["left"]["operand"]["index"] = 1
                    else:
                        fn["declaration_only"] = "true"
                    self.write("bad.cfmi", json.dumps(unit))
                    self.diagnostic("E.module.image", *flags,
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_forward_redeclarations(self):
            flags = ("--target=vm", "-std=c++20")
            base = self.sources.parent / "diagnostics"
            for case, code in (("condition-change", "E.except.spec"),
                               ("exception-change", "E.except.spec"),
                               ("result", "E.sema"),
                               ("unsatisfied", "E.overload.none")):
                with self.subTest(case=case):
                    provider = "semantic_fwd_" + case.replace("-", "_") + ".cppm"
                    user = "module-fwd-" + case + ".cpp"
                    self.write(provider, (base / "units" / provider).read_text())
                    self.write(user, (base / user).read_text())
                    direct = self.diagnostic(code, *flags, "-fsyntax-only",
                                             provider, user)
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                provider, "-o", "api.cfmi")
                    (self.path / provider).unlink()
                    self.assertEqual(direct, self.diagnostic(
                        code, *flags, "-fsyntax-only",
                        "--module-file=api.cfmi", user))

        def test_semantic_instantiated_templates(self):
            # A generated specialization must not enter ordinary lookup as
            # an extra, non-template overload in a source-free importer.
            for case, functions, templates in (
                ("use", ["total"], ["add"]),
                ("same", [], ["twice"]),
                ("overload", ["rank"], ["rank"]),
                ("choose", [], ["rank", "rank"]),
                ("addr", ["pick"], ["add"]),
                ("pack", [], ["total"]),
            ):
                with self.subTest(case=case):
                    self.check_semantic_program("semantic_instantiated_" + case,
                                                "semantic-instantiated-" + case)
                    unit = json.loads((self.path / "api.cfmi").read_text())["units"][0]
                    self.assertNotIn("tokens", unit)
                    decls = unit["declarations"]
                    self.assertEqual([f["name"] for f in decls["functions"]], functions)
                    self.assertEqual([t["name"] for t in decls["templates"]], templates)

        def test_semantic_call_pack(self):
            for name in ("free-empty", "outer-mixed", "nested-fold", "member", "size-count",
                         "forward", "repeat", "requirement", "lambda", "types"):
                with self.subTest(case=name):
                    self.check_semantic_program("semantic_call_pack_" + name.replace("-", "_"),
                                                "semantic-call-pack-" + name, years=(20,))

            image = json.loads((self.path / "api.cfmi").read_text())

            def args(data):
                unit, = data["units"]
                self.assertNotIn("tokens", unit)
                fn, = unit["declarations"]["templates"]
                return fn["function"]["return_expr"]["template_args"]

            arg, = args(image)
            self.assertEqual(arg, {"kind": "pack-expansion",
                                   "pattern": {"kind": "type-parameter", "index": 1}})
            for invalid in (arg["pattern"], {"kind": "pack-expansion"},
                            {"kind": "pack-expansion", "pattern": arg},
                            {"kind": "pack-expansion", "pattern": {"kind": "scalar", "type": "int"}},
                            {"kind": "pack-expansion",
                             "pattern": {"kind": "type-parameter", "index": 0}}):
                with self.subTest(argument=invalid):
                    bad = copy.deepcopy(image)
                    args(bad)[0] = invalid
                    self.write("bad.cfmi", json.dumps(bad))
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi",
                                    "semantic-call-pack-types.cpp")

        def test_semantic_form_pack(self):
            for name in ("array-ref", "pointer-array", "matrix", "indirect", "call-xvalue",
                         "forwarding", "forwarding-lvalue", "empty", "offset", "lvalue"):
                with self.subTest(case=name):
                    self.check_semantic_program("semantic_form_pack_" + name.replace("-", "_"),
                                                "semantic-form-pack-" + name, years=(20,))
                    if name not in ("offset", "lvalue"):
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    fn, = image["units"][0]["declarations"]["templates"]
                    arg, = fn["function"]["return_expr"]["template_args"]
                    self.assertEqual(arg["kind"], "pack-expansion")
                    pattern = arg["pattern"]
                    if name == "lvalue":
                        self.assertEqual(pattern["kind"], "decltype")
                        slot = pattern["expression"]
                        self.assertTrue(slot["parenthesized"])
                    else:
                        layer, = pattern["pattern"]["layers"]
                        self.assertEqual(layer["kind"], "array")
                        slot = layer["bound"]["right"]
                        self.assertEqual(slot["kind"], "sizeof")
                    # Slot 0 is a valid parameter, but it is not a pack.
                    self.assertEqual(slot["index"], 1)
                    slot["index"] = 0
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi",
                                    "semantic-form-pack-" + name + ".cpp")

        def test_semantic_member_pack_match(self):
            for name in ("member-pair-prefix", "member-pair-separate", "member-pair-expression",
                         "kind-match-direct", "kind-match-single", "kind-match-cv", "kind-zero"):
                with self.subTest(case=name):
                    self.check_semantic_program("semantic_" + name.replace("-", "_"),
                                                "semantic-" + name, years=(20,))

        def test_semantic_decltype_expansion(self):
            for name in ("ptr", "inside", "boundcall", "combine", "local-ref", "local-bound",
                         "innerempty", "arrayref", "nestedmix", "aliasref", "repeat"):
                with self.subTest(case=name):
                    case = "semantic-decltype-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))
                    if name not in ("ptr", "inside", "boundcall", "combine"):
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    fn, = [t["function"] for t in image["units"][0]["declarations"]["templates"]
                           if "function" in t]
                    arg, = fn["return_expr"]["template_args"]
                    if name == "inside":
                        nested, = arg["pattern"]["arguments"]
                        self.assertTrue(nested.pop("expand"))
                    else:
                        self.assertEqual(arg["kind"], "pack-expansion")
                        pattern = arg["pattern"]["pattern"]
                        if name == "combine":
                            # The inner ellipsis does not provide an outer expansion.
                            first, inner = pattern["arguments"]
                            self.assertTrue(inner["arguments"][0]["expand"])
                            slot = first["expression"]
                        elif name == "boundcall":
                            layer, = pattern["layers"]
                            slot = layer["bound"]["operand"]
                        else:
                            slot = pattern["expression"]
                        self.assertEqual(slot["kind"], "method-parameter")
                        self.assertEqual(slot["index"], 1)
                        # Slot 0 exists but is not a pack. Slot 2 is out of range.
                        slot["index"] = 2 if name == "boundcall" else 0
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi", case + ".cpp")

        def test_semantic_character_literals(self):
            for part in ("types", "escapes", "lambda", "zero"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_character_" + part,
                                                "semantic-character-" + part)

        def test_semantic_character_image(self):
            flags = ("--target=vm", "-std=c++20")
            for part in ("types", "zero"):
                name = "semantic_character_" + part
                self.fixture(name + ".cppm")
                self.invoke("", *flags, "--precompile", "--module-semantic-only",
                            name + ".cppm", "-o", "api.cfmi")
                (self.path / (name + ".cppm")).unlink()
                image = json.loads((self.path / "api.cfmi").read_text())
                unit, = image["units"]
                self.assertNotIn("tokens", unit)
                returns = {t["name"]: t["function"]["return_expr"]
                           for t in unit["declarations"]["templates"]}
                if part == "zero":
                    self.assertEqual(returns["empty"]["kind"], "integer")
                    self.assertEqual(returns["convert"]["kind"], "character")
                    self.write("bad.cpp", f"import {name};\n"
                               "int main() { return convert<int*>() != nullptr; }")
                    self.diagnostic("E.type.conversion", *flags, "--module-file=api.cfmi",
                                    "-fsyntax-only", "bad.cpp")
                    continue
                self.write("use.cpp", f"import {name};")
                for func, kind, bits, overflow in (
                        ("narrow", "char", 65, 256),
                        ("wide", "wchar_t", 937, 1 << 32),
                        ("byte", "char8_t", 255, 256),
                        ("word", "char16_t", 937, 65536),
                        ("point", "char32_t", 128512, 1 << 32)):
                    node = returns[func]
                    self.assertEqual((node["kind"], node["type"], node["value"]),
                                     ("character", kind, str(bits)))
                    for change in ({"type": None}, {"type": "short"}, {"type": "bool"},
                                   {"value": str(overflow)}, {"value": "12x"}):
                        with self.subTest(func=func, change=change):
                            saved = node.copy()
                            node.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            node.update(saved)
                            self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                            "-fsyntax-only", "use.cpp")

        def test_semantic_block_declarations(self):
            for part in ("types", "decl", "init", "range", "scope", "lambda"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_block_" + part,
                                                "semantic-block-" + part)

        def test_semantic_block_image(self):
            flags = ("--target=vm", "-std=c++20")
            for part in ("init", "decl", "scope", "lambda"):
                name = "semantic_block_" + part
                self.fixture(name + ".cppm")
                self.invoke("", *flags, "--precompile", "--module-semantic-only",
                            name + ".cppm", "-o", "api.cfmi")
                (self.path / (name + ".cppm")).unlink()
                image = json.loads((self.path / "api.cfmi").read_text())
                unit, = image["units"]
                self.assertNotIn("tokens", unit)
                returns = {t["name"]: t["function"]["return_expr"]
                           for t in unit["declarations"]["templates"]}
                self.write("use.cpp", f"import {name};")

                def reject(node, **changes):
                    with self.subTest(part=part, change=changes):
                        saved = node.copy()
                        node.update(changes)
                        self.write("bad.cfmi", json.dumps(image))
                        node.clear()
                        node.update(saved)
                        self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                        "-fsyntax-only", "use.cpp")

                def invalid(code, statement):
                    with self.subTest(part=part, statement=statement):
                        self.write("bad.cpp", f"import {name};\n" + statement)
                        return self.diagnostic(code, *flags, "--module-file=api.cfmi",
                                               "-fsyntax-only", "bad.cpp")

                if part == "init":
                    ctor = returns["construct"]
                    arg, = ctor["arguments"]
                    self.assertEqual(arg["kind"], "pack-expansion")
                    self.assertTrue(returns["assign"]["default"])
                    reject(ctor, arguments=[])
                    reject(ctor, arguments=[arg] * 17)
                    reject(ctor, default=True)
                    reject(ctor, arguments=[{**arg, "pack": 99}])
                    reject(returns["assign"], default=False)
                    invalid("E.sema", "int main() { return scalar<int>(1, 2); }")
                    invalid("E.overload.deleted", "struct X { X() = delete; int value; };\n"
                            "int main() { return construct<X>(); }")
                    invalid("E.member.access",
                            "struct X { int value; private: ~X() = default; };\n"
                            "int main() { return construct<X>(42); }")
                elif part == "decl":
                    local = returns["augment"]
                    self.assertEqual(local["target"]["pattern"]["kind"], "decltype")
                    alias = local["body"]
                    self.assertEqual((alias["kind"], alias["name"]), ("local-alias", "Ref"))
                    reject(alias, name="42bad")
                    reject(alias, name="T")
                    reject(alias, default=True)
                    reject(alias, target={"kind": "type-pattern", "pattern": {"kind": "bad"}})
                    reject(local, type="int")
                    reject(local, init=alias["body"]["init"])
                    invalid("E.init.narrowing",
                            "struct X { using number = short; int value; };\n"
                            "int main() { return convert(X{42}); }")
                elif part == "lambda":
                    closure = returns["capture_type"]["body"]["init"]
                    self.assertEqual(closure["kind"], "lambda")
                    self.assertEqual(closure["captures"], [])
                    self.assertEqual(closure["enclosing_types"], 1)
                    reject(closure, enclosing_types=0)
                    reject(closure, enclosing_types=2)
                else:
                    invalid("E.lookup.type", "struct X { int value; };\n"
                            "int main() { return require_number(X{40}); }")

        def test_semantic_construction(self):
            for part in ("target", "args", "list"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_construct_" + part,
                                                "semantic-construct-" + part)

        def test_semantic_qualified_object_paths(self):
            for part in ("virtual", "enum", "requirement", "bases", "dependent",
                         "member-template", "this", "pointer", "surrogate"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_path_" + part.replace("-", "_"),
                                                "semantic-path-" + part)

        def test_semantic_result_declarators(self):
            for part in ("reference", "qualified", "forward", "pointer", "slot",
                         "member", "method-template", "trailing", "array", "collapse",
                         "lambda-ref", "lambda-const", "lambda-pointer", "lambda-generic",
                         "lambda-local"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_result_" + part.replace("-", "_"),
                                                "semantic-result-" + part)

        def test_semantic_qualified_member_images(self):
            flags = ("--target=vm", "-std=c++20")
            for part, field, path in (("enum", "name", ["Base", "Kind", "active"]),
                                      ("virtual", "callee", ["Base", "read"])):
                stem = "semantic_path_" + part
                self.fixture(stem + ".cppm")
                self.invoke("", *flags, "--precompile", "--module-semantic-only",
                            stem + ".cppm", "-o", "api.cfmi")
                (self.path / (stem + ".cppm")).unlink()
                self.write("use.cpp", "import " + stem + ";")
                saved = json.loads((self.path / "api.cfmi").read_text())
                unit, = saved["units"]
                self.assertNotIn("tokens", unit)
                template, = unit["declarations"]["templates"]
                expr = template["function"]["return_expr"]
                self.assertEqual(expr[field], path)
                for bad in ([], ["read"], ["", "read"], ["::Base", "x"],
                            ["T", "X::Y"], ["Base", "while"], ["T"] * 33,
                            ["T", 1], "::".join(path)):
                    with self.subTest(part=part, bad=bad):
                        expr[field] = bad
                        self.write("bad.cfmi", json.dumps(saved))
                        self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                        "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_result_images(self):
            flags = ("--target=vm", "-std=c++20")
            name = "semantic_result_slot"
            self.fixture(name + ".cppm")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        name + ".cppm", "-o", "api.cfmi")
            (self.path / (name + ".cppm")).unlink()
            self.write("use.cpp", "import " + name + ";")
            saved = json.loads((self.path / "api.cfmi").read_text())
            unit, = saved["units"]
            self.assertNotIn("tokens", unit)
            template, = unit["declarations"]["templates"]
            fn = template["function"]
            self.assertNotIn("deduced_result", fn)
            self.assertEqual(fn["result"]["kind"], "auto")
            self.assertEqual([x["kind"] for x in fn["result"]["layers"]],
                             ["pointer", "lvalue-reference"])
            for change in (
                lambda f: f.update(deduced_result="auto"),
                lambda f: f["result"].update(kind="decltype(auto)"),
                lambda f: f["result"].update(index=0),
                lambda f: f["result"].update(members=["X"]),
                lambda f: f["result"]["layers"].reverse(),
                lambda f: f["result"]["layers"][-1].update(const=True),
                lambda f: f["result"]["layers"][-1].update(kind="array"),
            ):
                with self.subTest(line=change.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    row, = image["units"][0]["declarations"]["templates"]
                    change(row["function"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_result_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.cppm", """export module api;
export template<class T> auto &ref(T &x) { return x + 1; }
export template<class T> auto *ptr(T x) { return x; }
export template<class T> const auto &view(T &x) { return x; }
export template<class T> auto &slot(T &x) { return x.Base::value; }
""")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            for expr, code in (("ref(n)", "E.type.reference"),
                               ("*ptr(n)", "E.deduction.pattern"),
                               ("view(n) += 2", "E.type.modify"),
                               ("slot(obj)", "E.member.access")):
                with self.subTest(expr=expr):
                    self.write("use.cpp", "import api;\n"
                               "class Base { int value; };\n"
                               "struct D : Base {};\n"
                               "int main() { int n = 42; D obj; return " + expr + "; }")
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=api.cfmi", "use.cpp")

        def test_semantic_call_lists(self):
            for part in ("callback", "clauses", "pack", "constructor", "requirement"):
                with self.subTest(part=part):
                    self.check_semantic_program("semantic_argument_" + part,
                                                "semantic-argument-" + part)

        def test_semantic_call_list_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            name = "semantic_argument_callback.cppm"
            self.fixture(name)
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        name, "-o", "api.cfmi")
            (self.path / name).unlink()
            for parameter, value, code in (("int", "40.5", "E.init.narrowing"),
                                           ("Box", "42", "E.init.explicit")):
                with self.subTest(code=code):
                    self.write("use.cpp", "import semantic_argument_callback;\n"
                               "struct Box { explicit Box(int); };\n"
                               f"struct Action {{ int operator()({parameter}) const; }};\n"
                               f"int main() {{ return invoke_list(Action{{}}, {value}); }}")
                    problem = self.diagnostic(code, *flags, "--module-file=api.cfmi",
                                              "-fsyntax-only", "use.cpp")
                    self.assertEqual(problem["location"]["file"], name)
                    self.assertEqual(problem["location"]["line"], 4)

            image = json.loads((self.path / "api.cfmi").read_text())
            unit, = image["units"]
            self.assertNotIn("tokens", unit)
            expr = next(t["function"]["return_expr"]
                        for t in unit["declarations"]["templates"]
                        if t["name"] == "invoke_list")
            arg, = expr["arguments"]
            self.assertEqual((expr["kind"], arg["kind"]), ("invoke", "init"))
            self.assertNotIn("direct", arg)
            self.write("import.cpp", "import semantic_argument_callback;")
            for direct in (True, False):
                with self.subTest(direct=direct):
                    arg["direct"] = direct
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                    "-fsyntax-only", "import.cpp")

        def test_semantic_construction_arguments(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_construct_args.cppm")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "semantic_construct_args.cppm", "-o", "api.cfmi")
            (self.path / "semantic_construct_args.cppm").unlink()
            for expr, code in (("make_value<int>(1, 2)", "E.sema"),
                               ("make_value<int &>()", "E.type.reference"),
                               ("make_value<X>()", "E.overload.deleted"),
                               ("integer<int>(1.5)", "E.init.narrowing")):
                with self.subTest(expr=expr):
                    self.write("bad.cpp", "import semantic_construct_args;\n"
                               "struct X { X() = delete; };\n"
                               f"int main() {{ {expr}; }}")
                    error = self.diagnostic(code, *flags, "--module-file=api.cfmi",
                                            "-fsyntax-only", "bad.cpp")
                    if code == "E.init.narrowing":
                        self.assertEqual(error["location"],
                                         {"file": "semantic_construct_args.cppm",
                                          "line": 7, "column": 12})

            image = json.loads((self.path / "api.cfmi").read_text())
            unit, = image["units"]
            self.assertNotIn("tokens", unit)
            exprs = {t["name"]: t["function"]["return_expr"]
                     for t in unit["declarations"]["templates"]}
            make = exprs["make_value"]
            arg, = make["arguments"]
            self.assertEqual((make["kind"], arg["kind"]), ("cast", "pack-expansion"))
            self.assertEqual(exprs["zero"]["right"]["arguments"], [])
            self.assertTrue(exprs["zero"]["left"]["value"]["direct"])
            self.write("use.cpp", "import semantic_construct_args;")
            bad_list = {**exprs["integer"]["value"], "direct": False}
            for change in ({"arguments": [arg] * 17}, {"arguments": [bad_list]},
                           {"arguments": [{**arg, "pack": 99}]},
                           {"value": bad_list}, {"index": 1}):
                with self.subTest(change=change):
                    saved = make.copy()
                    make.update(change)
                    self.write("bad.cfmi", json.dumps(image))
                    make.clear()
                    make.update(saved)
                    self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                    "-fsyntax-only", "use.cpp")

        def test_semantic_functional_casts(self):
            self.check_semantic_program("functional_casts", "semantic-functional-casts")
            saved = (self.path / "api.cfmi").read_text()
            unit = json.loads(saved)["units"][0]
            self.assertNotIn("tokens", unit)
            returns = {t["name"]: t["function"]["return_expr"]
                       for t in unit["declarations"]["templates"]}
            self.assertIs(returns["convert"]["functional"], True)
            self.assertNotIn("functional", returns["checked"])
            flags = ("--target=vm", "-std=c++26", "-fsyntax-only")
            for expr, code in (("convert<int>(&n)", "E.cast.reinterpret"),
                               ("checked<unsigned long long>(&n)", "E.sema")):
                self.write("bad.cpp", "import functional_casts;\n"
                           f"int f() {{ int n; return {expr}; }}")
                self.diagnostic(code, *flags, "--module-file=api.cfmi", "bad.cpp")
            for value in (False, "yes", None):
                with self.subTest(functional=value):
                    data = json.loads(saved)
                    templates = data["units"][0]["declarations"]["templates"]
                    item = next(t for t in templates if t["name"] == "convert")
                    item["function"]["return_expr"]["functional"] = value
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                    "semantic-functional-casts.cpp")

        def test_semantic_cast_target(self):
            for name in ("eval-move", "eval-values", "eval-castonly", "eval-voids", "eval-forward",
                         "eval-mutate", "eval-empty", "type-ptrbound", "type-alias", "type-decl"):
                with self.subTest(case=name):
                    case = "semantic-cast-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))
                    if name not in ("eval-move", "eval-values", "eval-castonly", "eval-voids"):
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    fn, = image["units"][0]["declarations"]["templates"]
                    expr = fn["function"]["return_expr"]
                    if name == "eval-move":
                        expr, = expr["arguments"]
                    cast = expr["pattern"]
                    self.assertEqual(cast["kind"], "cast")
                    if name in ("eval-move", "eval-values"):
                        self.assertEqual(expr["packs"], [{"pack": 1}, {"pack": 1, "method_pack": True}])
                    if name == "eval-move":
                        self.assertEqual(cast["target"]["pattern"]["index"], 1)
                        expr["packs"].reverse()
                    elif name == "eval-values":
                        cast["type"] = "int"  # Cannot specify both index and scalar.
                    elif name == "eval-castonly":
                        cast["index"] = 0  # The ellipsis would no longer expand a pack.
                    else:
                        self.assertEqual(cast.pop("type"), "void")
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi", case + ".cpp")

        def test_semantic_nested_parameter_expansion(self):
            for name in ("member-pair-list", "member-list-repeated", "member-list-empty",
                         "parameter-list-prefix", "parameter-list-same", "parameter-list-nested",
                         "nested-args-doubled", "nested-args-grouped", "nested-args-greater",
                         "nested-args-valuehead", "nested-args-typehead", "nested-args-shift"):
                with self.subTest(case=name):
                    case = "semantic-" + name
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))
                    if not name.startswith("nested-args-"):
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    fn, = [t["function"] for t in image["units"][0]["declarations"]["templates"]
                           if "function" in t]
                    param = fn["parameters"][-1]
                    args = param["type"]["arguments"]
                    if name == "nested-args-doubled":
                        inner, outer = args
                        self.assertTrue(param.pop("pack"))
                        self.assertTrue(inner["arguments"][0]["expand"])
                        self.assertNotIn("expand", outer)
                    elif name == "nested-args-grouped":
                        self.assertTrue(param["pack"])
                        self.assertNotIn("expand", args[0])
                        # The inner expansion would leave the outer pack empty.
                        args[0]["expand"] = True
                    else:
                        self.assertNotIn("pack", param)
                        self.assertTrue(args[0].pop("expand"))
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "-std=c++20", "--target=vm",
                                    "-fsyntax-only", "--module-file=bad.cfmi", case + ".cpp")

        def test_semantic_call_pack_width(self):
            self.check_semantic_program("semantic_call_pack_zip", "semantic-call-pack-zip")
            for values in ("", "1", "1, 2, 3"):
                with self.subTest(values=values):
                    self.write("bad.cpp", f"""
import semantic_call_pack_zip;
struct Target {{ template<int... Ns> int run() {{ return 42; }} }};
int main() {{
    Target x;
    return A<int, short>{{}}.eval(x{', ' if values else ''}{values});
}}
""")
                    self.diagnostic("E.template.pack", "-std=c++26", "--target=vm",
                                    "-fsyntax-only", "--module-file=api.cfmi", "bad.cpp")

        def test_semantic_selected_calls(self):
            # The first and second template are viable in the final interface
            # in both examples. Only one was selected at the original call.
            for name, index in (("constraint", 1), ("ordered", 2)):
                with self.subTest(case=name):
                    self.check_semantic_program("semantic_selected_" + name,
                                                "semantic-selected-" + name)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    unit = image["units"][0]
                    self.assertNotIn("tokens", unit)
                    decls = unit["declarations"]
                    self.assertEqual([t["name"] for t in decls["templates"]], ["f", "f"])
                    fn, = decls["functions"]
                    call = fn["return_expr"]
                    self.assertEqual(call["overload"], index)
                    arg, = call["template_args"]
                    self.assertEqual(arg["pattern"]["type"]["base"], "int")
                    for update in ({"overload": 0}, {"overload": 3},
                                   {"overload": -1}, {"unqualified": True},
                                   {"template_args": []},
                                   {"template_args": [arg, arg]},
                                   {"template_args": [{"kind": "value",
                                                       "expression": call["arguments"][0]}]}):
                        with self.subTest(change=update):
                            bad = copy.deepcopy(image)
                            bad["units"][0]["declarations"]["functions"][0]["return_expr"].update(update)
                            self.write("bad.cfmi", json.dumps(bad))
                            self.diagnostic("E.module.image", "-fsyntax-only",
                                            "-std=c++26", "--target=vm",
                                            "--module-file=bad.cfmi",
                                            "semantic-selected-" + name + ".cpp")

        def test_semantic_selected_initializers(self):
            for name in ("mixed", "ordinary", "same", "ctor-nested", "ctor-overload",
                         "base", "field", "default-arg", "values", "empty", "array-ref"):
                with self.subTest(case=name):
                    self.check_semantic_program("semantic_selected_" + name.replace("-", "_"),
                                                "semantic-selected-" + name, years=(20,))

        def test_semantic_ordinary_templates(self):
            def inspect(name, items):
                if name != "ordinary-plain":
                    return []
                runtime = items["select"]["function"]
                self.assertFalse(runtime["inline"])
                self.assertFalse(runtime["constexpr"])
                self.assertFalse(runtime["consteval"])
                self.assertTrue(items["chain"]["function"]["inline"])
                self.assertTrue(items["keep"]["function"]["constexpr"])
                return [(runtime, {"return_expr": None}), (runtime, {"deleted": True}),
                        (runtime, {"constexpr": True, "consteval": True})]

            self.check_template_bindings(
                ("ordinary-plain", "ordinary-overload", "ordinary-address", "ordinary-extern"),
                inspect)

            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_ordinary_address.cppm")
            self.invoke("", *flags, "--precompile", "semantic_ordinary_address.cppm",
                        "--module-semantic-only", "-o", "address.cfmi")
            (self.path / "semantic_ordinary_address.cppm").unlink()
            self.write("other.cpp", """
import semantic_ordinary_address;
using Fn = int (*)(int);
Fn other() { return &inc<int>; }
""")
            self.write("main.cpp", """
import semantic_ordinary_address;
using Fn = int (*)(int);
Fn other();
int main() {
  Fn p = &inc<int>;
  return p == other() ? p(41) : 1;
}
""")
            self.check_result(*flags, "--module-file=address.cfmi", "other.cpp", "main.cpp")
            self.write("bad.cpp", """
import semantic_ordinary_address;
static_assert(inc(41) == 42);
""")
            self.diagnostic("E.constexpr", *flags, "--module-file=address.cfmi",
                            "-fsyntax-only", "bad.cpp")

        def test_semantic_destructor_calls(self):
            def inspect(name, items):
                if name not in ("dtor-param", "dtor-base", "dtor-calls",
                                "dtor-qualified", "dtor-pack"):
                    return []

                def calls(row):
                    if isinstance(row, list):
                        for part in row:
                            yield from calls(part)
                    if isinstance(row, dict):
                        if row.get("kind") in ("dot-destroy", "arrow-destroy"):
                            yield row
                        for part in row.values():
                            yield from calls(part)

                nodes = list(calls(items))
                self.assertEqual(len(nodes), 1)
                node = nodes[0]
                self.assertEqual(node["kind"], "dot-destroy" if name == "dtor-base"
                                 else "arrow-destroy")
                self.assertEqual(node["qualified"], name in ("dtor-base", "dtor-qualified"))
                changes = [(node, {"object": None}), (node, {"qualified": "true"}),
                           (node, {"arguments": []}), (node, {"index": 99})]
                if name in ("dtor-calls", "dtor-qualified"):
                    self.assertNotIn("index", node)
                    typ = node["type"]["pattern"]
                    self.assertEqual(typ["name"], "api::Cell")
                    changes += [(node, {"index": 0}), (node, {"type": None}),
                                (typ, {"const": True}),
                                (typ, {"name": "other::Cell"})]
                else:
                    self.assertNotIn("type", node)
                    self.assertEqual(node["index"], 1 if name == "dtor-base" else 0)
                if name == "dtor-pack":
                    fold = items["end"]["function"]["return_expr"]["value"]
                    slots = fold["packs"]
                    self.assertEqual(slots, [{"pack": 0, "method_pack": True}, {"pack": 0}])
                    changes.append((fold, {"packs": slots[::-1]}))
                return changes

            self.check_template_bindings(
                ("dtor-param", "dtor-reference", "dtor-scalar", "dtor-constant",
                 "dtor-proxy", "dtor-virtual", "dtor-base", "dtor-calls",
                 "dtor-qualified", "dtor-alias", "dtor-template", "dtor-pack",
                 "dtor-requirement", "dtor-injected", "dtor-id"),
                inspect)

        def test_semantic_destructor_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.cppm", """
export module destroy;
export template<class U, class T> void end(T *p) { p->~U(); }
""")
            self.invoke("", *flags, "--precompile", "api.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            for declaration, name, code in (
                    ("struct S {};", "int", "E.dtor.type"),
                    ("struct S { ~S() = delete; };", "S", "E.dtor.deleted"),
                    ("class S { ~S() {} };", "S", "E.member.access")):
                with self.subTest(code=code):
                    self.write("use.cpp", f"import destroy; {declaration}\n"
                               f"void dispose(S *s) {{ end<{name}>(s); }}")
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=api.cfmi", "use.cpp")

        def test_semantic_qualified_members(self):
            def inspect(name, items):
                def result(fn):
                    return items[fn]["function"]["return_expr"]

                if name == "qualified-shadow":
                    member = result("count")
                    self.assertEqual(member["kind"], "type-member")
                    self.assertNotIn("index", member)
                    owner = member["type"]["pattern"]
                    self.assertEqual(owner["name"], "provider::Data")
                    return [(member, {"name": "n::value"}),
                            (member, {"name": "n()"}),
                            (member, {"index": 0}),
                            (member, {"type": None}),
                            (owner, {"const": True}),
                            (owner, {"name": "unknown::Data"})]
                if name == "qualified-nested":
                    owner = result("count")["type"]["pattern"]
                    self.assertEqual(owner["members"], ["Inner"])
                    return [(owner, {"members": ["Inner()"]}),
                            (owner["arguments"][0], {"index": 1})]
                if name == "qualified-pack":
                    fold = result("sum")
                    self.assertEqual(fold["pattern"]["kind"], "type-member")
                    self.assertEqual(fold["pack"], 0)
                    return [(fold, {"pack": 1}), (fold, {"method_pack": True})]
                if name == "qualified-directindex":
                    owner = result("read")["type"]["pattern"]
                    self.assertEqual(owner["kind"], "pack-index")
                    return [(owner, {"index": 1}),
                            (owner, {"pack_index": None})]
                return []

            self.check_template_bindings(
                ("qualified-size", "qualified-alias",
                 "qualified-member", "qualified-nested",
                 "qualified-fixed", "qualified-query",
                 "qualified-def", "qualified-bound",
                 "qualified-sfinae", "qualified-priv",
                 "qualified-ttp", "qualified-defaulted",
                 "qualified-calls", "qualified-pack",
                 "qualified-address", "qualified-chain",
                 "qualified-fold", "qualified-deeper",
                 "qualified-arg", "qualified-value",
                 "qualified-fn", "qualified-base",
                 "qualified-shadow", "qualified-same",
                 "qualified-index", "qualified-globalns",
                 "qualified-outside", "qualified-nestedfold",
                 "qualified-reqpack", "qualified-directindex",
                 "qualified-qryindex"), inspect)

        def test_semantic_argument_expansions(self):
            def inspect(name, items):
                if name == "expand-type":
                    target = items["Pointers"]["target"]
                    arg, = target["arguments"]
                    self.assertTrue(arg["expand"])
                    return [(arg, {"expand": False}),
                            (arg, {"index": 1}),
                            (target, {"name": "Single", "kind": "alias"})]
                if name == "expand-values":
                    args = items["Shift"]["target"]["arguments"]
                    self.assertEqual([bool(a.get("expand")) for a in args],
                                     [False, True, False])
                    return [(args[1], {"expand": False}),
                            (args[2], {"expand": True})]
                if name == "expand-fixed":
                    args = items["Fixed"]["target"]["arguments"]
                    self.assertEqual(len(args), 3)
                    self.assertEqual(items["Empty"]["target"]["arguments"], [])
                    return [(args[0], {"expand": True}),
                            (items["List"]["parameters"][0], {"pack": False})]
                if name == "expand-nested":
                    outer, = items["Rotate"]["target"]["arguments"]
                    inner, = outer["arguments"][1]["arguments"]
                    self.assertTrue(outer["expand"])
                    self.assertTrue(inner["expand"])
                    return [(outer, {"expand": False})]
                return []

            self.check_template_bindings(
                ("expand-type", "expand-forward", "expand-values",
                 "expand-qualified", "expand-nested", "expand-storage",
                 "expand-sfinae", "expand-fixed", "expand-order",
                 "expand-defaulted", "expand-indexed", "expand-deduce"), inspect)

        def test_semantic_template_bindings(self):
            def inspect(name, items):
                params = {k: t["parameters"] for k, t in items.items()}
                if name == "template-chain":
                    return []
                if name == "template-binding":
                    ref = params["Wrap"][1]["default_template"]
                    self.assertEqual(ref["name"], "provider::Slot")
                    return [(ref, {"name": ""}), (ref, {"name": "Missing"}),
                            (ref, {"parameter": 0}),
                            (params["Wrap"][0], {"default_template": ref})]
                if name == "template-forwarding":
                    inner = params["Nested"][1]["parameters"][1]
                    self.assertTrue(inner["outer_default"])
                    self.assertEqual(inner["default_template"]["parameter"], 0)
                    ref = params["Forward"][1]["default_template"]
                    self.assertEqual(ref["parameter"], 0)
                    self.assertEqual(params["Forward"][2]["default_template"]["parameter"], 1)
                    return [(ref, {"parameter": 1}), (ref, {"parameter": -1}),
                            (ref, {"name": "Cell"}),
                            (inner["default_template"], {"parameter": 1})]
                head = params["Width"]
                self.assertEqual(head[1]["default_template"]["name"], "Wide")
                ref = head[2]["default_template"]
                self.assertEqual(ref["parameter"], 1)
                return [(ref, {"parameter": 0}), (ref, {"parameter": 2}),
                        (head[2], {"kind": "template"})]

            self.check_template_bindings(("template-chain", "template-binding",
                                          "template-forwarding", "concept-default"), inspect)

        def test_semantic_template_applications(self):
            def inspect(name, items):
                def argument(alias):
                    return items[alias]["target"]["arguments"][0]

                if name == "template-head-name":
                    ref = argument("Named")
                    self.assertEqual(ref["name"], "Cell")
                    self.assertEqual(argument("Pair")["name"], "Array")
                    return [(ref, {"kind": "concept-template"}), (ref, {"layers": []}),
                            (ref, {"expand": True})]
                if name == "template-application":
                    ref, arg = argument("Stored"), argument("Wrapped")
                    self.assertEqual(ref["kind"], "template")
                    self.assertEqual(ref["name"], "provider::Slot")
                    self.assertEqual(argument("Address")["name"], "provider::Ptr")
                else:
                    ref, arg = argument("Large"), argument("Satisfying")
                    self.assertEqual(ref["kind"], "concept-template")
                    self.assertEqual(ref["name"], "Wide")
                self.assertEqual(arg["parameter"], 1)
                return [(ref, {"parameter": 0}), (ref, {"name": "Unknown"}),
                        (ref, {"const": True}), (arg, {"parameter": 0}),
                        (arg, {"parameter": 2}), (arg, {"name": ref["name"]})]

            self.check_template_bindings(("template-application", "template-head-name",
                                          "concept-application"), inspect)

        def test_semantic_concept_packs(self):
            def inspect(name, items):
                if name == "concept-pack":
                    head = items["All"]["parameters"][1]
                    fold = items["All"]["constraint"]
                    arg = items["Forward"]["constraint"]["arguments"][1]
                    self.assertTrue(head["pack"])
                    self.assertEqual(fold["pattern"]["parameter"], 1)
                    self.assertEqual(arg, {"kind": "concept", "parameter": 1, "expand": True})
                    return [(head, {"kind": "template"}), (head, {"pack": False}),
                            (fold, {"pack": 0}), (fold["pattern"], {"parameter": 0}),
                            (arg, {"expand": False}), (arg, {"parameter": 0})]
                fold = items["Each"]["constraint"]
                ref = fold["pattern"]["arguments"][1]
                req = items["Checks"]["constraint"]["requirements"][0]
                arg = req["concept_args"][0]
                self.assertNotIn("expand", ref)
                self.assertTrue(arg["expand"])
                # A forwarded pack belongs to the argument list. Its use
                # cannot satisfy the surrounding fold's need for a pack.
                return [(ref, {"expand": True}), (ref, {"parameter": 0}),
                        (arg, {"expand": False}), (arg, {"name": "Each"})]

            self.check_template_bindings(("concept-pack", "concept-pack-requirement"), inspect)

        def test_semantic_deduce_default(self):
            unit = "semantic_deduce_default.cppm"
            user = "semantic-deduce-default.cpp"
            self.fixture(unit)
            self.fixture(user)
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                        "-o", "defaults.cfmi")
            (self.path / unit).unlink()
            self.check_result(*flags, "--module-file=defaults.cfmi", user)

        def test_imported_concept_template_arguments(self):
            flags = ("--target=vm", "-std=c++20")
            unit = "semantic_local_template.cppm"
            user = "semantic-local-template.cpp"
            self.fixture(unit)
            self.fixture(user)
            self.write("nested.cpp", """import semantic_local_template;
class Owner {
  template<class T> struct Box { T value; };
  template<class T> using PtrBox = Box<T *>;
  template<class T> struct Other { T different; };
public:
  static int check() {
    static_assert(HasValue<Box, int> && HasValue<PtrBox, int>);
    static_assert(!HasValue<Other, int>);
    return 42;
  }
};
int main() { return Owner::check(); }""")
            self.write("bad.cpp", """import semantic_local_template;
class Owner { template<class T> struct Box { T value; }; };
static_assert(HasValue<Owner::Box, int>);""")
            for mode in ("full", "semantic"):
                args = ("--module-semantic-only",) if mode == "semantic" else ()
                self.invoke("", *flags, "--precompile", unit, *args, "-o", mode + ".cfmi")
            (self.path / unit).unlink()
            for mode in ("full", "semantic"):
                with self.subTest(mode=mode):
                    image = "--module-file=" + mode + ".cfmi"
                    self.check_result(*flags, image, user)
                    self.check_result(*flags, image, "nested.cpp")
                    self.diagnostic("E.member.access", *flags, image, "-fsyntax-only", "bad.cpp")

        def test_semantic_concept_arguments(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("argument", "head", "result"):
                with self.subTest(name=name):
                    unit = f"semantic_concept_{name}.cppm"
                    user = f"semantic-concept-{name}.cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "concepts.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=concepts.cfmi", user)
                    image = json.loads((self.path / "concepts.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    if name != "argument":
                        continue
                    items = image["units"][0]["declarations"]["templates"]
                    apply = next(t for t in items if t["name"] == "Apply")
                    forward = next(t for t in items if t["name"] == "Forward")
                    head = apply["parameters"][1]
                    use = apply["constraint"]
                    arg = forward["constraint"]["arguments"][1]
                    self.assertEqual(head["kind"], "concept-template")
                    self.assertEqual(use["parameter"], 1)
                    self.assertEqual(arg, {"kind": "concept", "parameter": 0})
                    # Reject stale indices, a type in a concept slot, or two
                    # competing representations of a single reference.
                    for field, change in (
                            (head, {"kind": "template"}),
                            (head, {"head_constraint": use}),
                            (use, {"parameter": 0}),
                            (use, {"parameter": 999}),
                            (use, {"name": "Small"}),
                            (arg, {"parameter": 1}),
                            (arg, {"parameter": -1}),
                            (arg, {"name": "Sized"})):
                        with self.subTest(change=change):
                            saved = field.copy()
                            field.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            field.clear()
                            field.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_concept_applications(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_concept_class_id", "semantic_concept_template_id",
                         "semantic_concept_return_class", "semantic_call_class_id",
                         "semantic_concept_class_head", "semantic_concept_identity"):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    if name != "semantic_concept_template_id":
                        continue
                    templates = image["units"][0]["declarations"]["templates"]
                    constraints = {t["name"]: t["constraint"] for t in templates
                                   if "constraint" in t}
                    application = constraints["Wrap"]["arguments"][0]["pattern"]
                    forwarded = constraints["Forward"]["arguments"][0]["pattern"]
                    named = constraints["Set"]["left"]["arguments"][0]["pattern"]
                    self.assertEqual(application["kind"], "template-param")
                    self.assertEqual(named["name"], "Box")
                    for field, change in (
                            (application, {"index": 1}),
                            (application, {"arguments": []}),
                            (application["arguments"][0], {"index": 99}),
                            (forwarded, {"parameter": 1}),
                            (forwarded, {"name": "Box"}),
                            (named, {"name": "Missing"})):
                        with self.subTest(change=change):
                            saved = field.copy()
                            field.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            field.clear()
                            field.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_forward_templates(self):
            flags = ("--target=vm", "-std=c++20")
            for name, key in (("semantic_template_incomplete", "struct"),
                              ("semantic_opaque", "class"),
                              ("semantic_forward_primary", "struct"),
                              ("semantic_forward_partial", "struct"),
                              ("semantic_forward_specialization", "struct"),
                              ("semantic_opaque_union", "union")):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    templates = image["units"][0]["declarations"]["templates"]
                    forward, = (row for row in templates if "forward" in row)
                    self.assertEqual(forward["forward"], key)
                    self.assertNotIn("record", forward)
                    if name == "semantic_template_incomplete":
                        self.write("size.cpp", f"import {name}; int n = sizeof(Box<int>);")
                        self.diagnostic("E.sema", *flags, "-fsyntax-only",
                                        "--module-file=api.cfmi", "size.cpp")
                    if name == "semantic_forward_primary":
                        self.write("member.cpp", """import semantic_forward_primary;
template<class T> requires HasField<T> int get() { return 42; }
int n = get<int>();""")
                        self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                                        "--module-file=api.cfmi", "member.cpp")
                    if name == "semantic_forward_specialization":
                        spec, = image["units"][0]["declarations"]["specializations"]
                        spec["body"]["key"] = "union"
                        self.write("bad.cfmi", json.dumps(image))
                        self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                        "--module-file=bad.cfmi", user)
                    if name != "semantic_forward_partial":
                        continue
                    record = next(t["record"] for t in templates if "record" in t)
                    for change in ({"forward": "enum"}, {"forward": "union"},
                                   {"record": record}, {"target": {}},
                                   {"function": {}}, {"variable": {}}, {"concept": True},
                                   {"exported": True}, {"name": "Missing"}):
                        with self.subTest(change=change):
                            saved = forward.copy()
                            forward.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            forward.clear()
                            forward.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_forward_definition(self):
            flags = ("--target=vm", "-std=c++20")
            self.write("api.cppm", """export module semantic_forward_complete;
export template<class T, class U = T *> struct Cell;
export using Link = Cell<int> *;
export int result();""")
            self.write("impl.cpp", """module semantic_forward_complete;
template<class X, class Y> struct Cell { X value; Y ptr; };
int result() { Cell<int> c{42, nullptr}; Link p = &c; return p->value; }""")
            self.write("use.cpp", "import semantic_forward_complete; int main(){return result();}")
            self.invoke("", *flags, "--precompile", "api.cppm", "--module-semantic-only",
                        "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.check_result(*flags, "--module-file=api.cfmi", "impl.cpp", "use.cpp")

        def test_semantic_class_redeclaration(self):
            flags = ("--target=vm", "-std=c++20")
            for declaration, definition in (
                    ("template<class T> requires (sizeof(T) > 1) struct C;",
                     "template<class U> requires (sizeof(U) > 1) class C {};"),
                    ("template<template<class A> requires (sizeof(A) > 1) class Z> struct C;",
                     "template<template<class X> requires (sizeof(X) > 1) class Y> struct C {};"),
                    ("template<class T> struct C;\ntemplate<class T> struct C<T *>;",
                     "template<class X> struct C<X *> {};")):
                with self.subTest(declaration=declaration):
                    self.write("api.cppm", "export module app;\nexport " + declaration)
                    self.write("impl.cpp", "module app;\n" + definition)
                    self.invoke("", *flags, "--precompile", "api.cppm", "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / "api.cppm").unlink()
                    self.invoke("", *flags, "-fsyntax-only", "--module-file=api.cfmi", "impl.cpp")
                    if "> 1" in definition:
                        self.write("impl.cpp", "module app;\n" + definition.replace("> 1", "> 2"))
                        self.diagnostic("E.template.redecl", *flags, "-fsyntax-only",
                                        "--module-file=api.cfmi", "impl.cpp")

        def test_semantic_requirement_parameters(self):
            flags = ("--target=vm", "-std=c++20")
            for suffix in ("nested", "template", "alias", "decay", "indirect", "parameter"):
                with self.subTest(suffix=suffix):
                    unit = f"semantic_local_{suffix}.cppm"
                    user = f"semantic-local-{suffix}.cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    if suffix != "template":
                        continue
                    image = json.loads((self.path / "api.cfmi").read_text())
                    templates = image["units"][0]["declarations"]["templates"]
                    param, = templates[0]["constraint"]["parameters"]
                    pattern = param["type"]["pattern"]
                    self.assertEqual(pattern["kind"], "template-param")
                    for change in ({"index": 1}, {"arguments": []}, {"kind": "template"}):
                        with self.subTest(change=change):
                            saved = pattern.copy()
                            pattern.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            pattern.clear()
                            pattern.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_type_queries(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_template_size", "semantic_template_requirement",
                         "semantic_template_query", "semantic_template_member",
                         "semantic_template_alias_requirement", "semantic_template_size_default",
                         "semantic_type_query", "semantic_type_value"):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    templates = image["units"][0]["declarations"]["templates"]
                    constraints = {t["name"]: t["constraint"] for t in templates
                                   if "constraint" in t}
                    if name == "semantic_template_requirement":
                        req = constraints["Names"]["requirements"][0]
                        pattern = req["type"]["pattern"]
                        self.assertEqual(pattern["kind"], "template-param")
                        invalid = ((pattern, {"index": 1}), (pattern, {"arguments": []}),
                                   (pattern, {"const": True}), (pattern, {"kind": "template"}))
                    elif name == "semantic_template_query":
                        op = constraints["Correct"]["left"]["left"]
                        self.assertEqual(op["kind"], "alignof-type")
                        pattern = op["type"]["pattern"]
                        self.assertEqual(pattern["kind"], "alias")
                        invalid = ((op, {"index": 0}), (pattern, {"kind": "template"}),
                                   (pattern, {"name": "Block"}),
                                   (pattern["arguments"][0], {"index": 99}))
                    else:
                        continue
                    for field, change in invalid:
                        with self.subTest(change=change):
                            saved = field.copy()
                            field.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            field.clear()
                            field.update(saved)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_concept_types(self):
            unit = "semantic_concept_types.cppm"
            user = "semantic-concept-types.cpp"
            self.fixture(unit)
            self.fixture(user)
            flags = ("--target=vm", "-std=c++23")
            self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                        "-o", "types.cfmi")
            (self.path / unit).unlink()
            self.check_result(*flags, "--module-file=types.cfmi", user)
            saved = json.loads((self.path / "types.cfmi").read_text())
            self.assertNotIn("tokens", saved["units"][0])
            for key, value in (("index", 9), ("ref", "invalid"), ("members", ["x::y"])):
                image = copy.deepcopy(saved)
                templates = image["units"][0]["declarations"]["templates"]
                concept = next(item for item in templates if item["name"] == "Indirect")
                arg = concept["constraint"]["arguments"][0]
                self.assertEqual(arg["kind"], "type")
                self.assertEqual(arg["type"]["ref"], "pointer")
                arg["type"][key] = value
                self.write("bad.cfmi", json.dumps(image))
                self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                "--module-file=bad.cfmi", user)

        def test_semantic_variable_applications(self):
            # Read the declaration image after removing every provider.
            for year in (20, 23, 26):
                flags = ("--target=vm", f"-std=c++{year}")
                for suffix in ("id", "visibility", "expansion", "predicate", "bridge"):
                    with self.subTest(year=year, client=suffix):
                        name = "semantic_value_" + suffix
                        user = "semantic-value-" + suffix + ".cpp"
                        self.fixture(user)
                        self.fixture(name + ".cppm")
                        deps = ("--module-file=semantic_value_id.cfmi",) if suffix == "bridge" else ()
                        self.invoke("", *flags, *deps, "--precompile", "--module-semantic-only",
                                    name + ".cppm", "-o", name + ".cfmi")
                        (self.path / (name + ".cppm")).unlink()
                        units = json.loads((self.path / (name + ".cfmi")).read_text())["units"]
                        self.assertTrue(all("declarations" in u and "tokens" not in u for u in units))
                        self.assertIn('"variable-template-id"', json.dumps(units))
                        use = (*flags, "--module-file=" + name + ".cfmi")
                        self.check_result(*use, "-O2", user)
                        error = {"visibility": ("private", "E.lookup.name"),
                                 "predicate": ("reject", "E.overload.none"),
                                 "id": ("missing", "E.template")}.get(suffix)
                        if error:
                            bad = "semantic-value-" + error[0] + ".cpp"
                            self.fixture(bad)
                            self.diagnostic(error[1], *use, "-fsyntax-only", bad)

        def test_semantic_variable_image(self):
            flags = ("--target=vm", "-std=c++20")
            self.fixture("semantic_value_id.cppm")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "semantic_value_id.cppm", "-o", "app.cfmi")
            (self.path / "semantic_value_id.cppm").unlink()
            image = json.loads((self.path / "app.cfmi").read_text())
            self.write("use.cpp", "import semantic_value_id;")
            templates = image["units"][0]["declarations"]["templates"]
            double_width = next(t for t in templates if t["name"] == "doubled")
            use = double_width["variable"]["value"]["left"]
            self.assertEqual((use["kind"], use["name"]), ("variable-template-id", "width"))
            arg, = use["arguments"]
            self.assertEqual(arg["kind"], "type-parameter")
            for change in ({"kind": "concept-id"}, {"name": "missing"},
                           {"name": "doubled"}, {"parameter": 0},
                           {"arguments": []}, {"arguments": [arg, arg]},
                           {"arguments": [arg, arg, arg]}):
                with self.subTest(change=change):
                    double_width["variable"]["value"]["left"] = {**use, **change}
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "--module-file=bad.cfmi",
                                    "-fsyntax-only", "use.cpp")

        def test_semantic_concept_id(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_concept_id.cppm",
                         "semantic-concept-id.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_concept_id.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_concept_id.cfmi")
            saved = json.loads(
                (self.path / "semantic_concept_id.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"concept-id"', dumped)
            (self.path / "semantic_concept_id.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_concept_id.cfmi",
                        "semantic-concept-id.cpp")
            self.write("ambiguous.cpp", "import semantic_concept_id;\n"
                       "int f() { return unrelated(1); }\n")
            self.diagnostic("E.overload.ambiguous", *flags, "-fsyntax-only",
                            "--module-file=semantic_concept_id.cfmi",
                            "ambiguous.cpp")
            self.write("restrictive.cpp", "import semantic_concept_id;\n"
                       "using Wrong = AcceptWide<VeryWideBox>;\n")
            self.diagnostic("E.template", *flags, "-fsyntax-only",
                            "--module-file=semantic_concept_id.cfmi",
                            "restrictive.cpp")
            self.fixture("semantic_concept_id.cppm")
            self.invoke("", "-c", "semantic_concept_id.cppm", "-o", "scid.o",
                        "--module-semantic-only",
                        "--module-output=scid.cfmi")
            (self.path / "semantic_concept_id.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scid.cfmi",
                        "semantic-concept-id.cpp", "scid.o", "-o", "scid-app")
            self.assertEqual(
                subprocess.run([self.path / "scid-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_concept_id;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "is_wide_v")
            t["variable"]["value"]["arguments"][0]["index"] = 5
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_if_return(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_if_return.cppm", "semantic-if-return.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_if_return.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_if_return.cfmi")
            saved = json.loads(
                (self.path / "semantic_if_return.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"kind": "if"', dumped)
            self.assertIn('"kind": "if-constexpr"', dumped)
            (self.path / "semantic_if_return.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_if_return.cfmi",
                        "semantic-if-return.cpp")
            self.fixture("semantic_if_return.cppm")
            self.invoke("", "-c", "semantic_if_return.cppm", "-o", "sir.o",
                        "--module-semantic-only", "--module-output=sir.cfmi")
            (self.path / "semantic_if_return.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sir.cfmi",
                        "semantic-if-return.cpp", "sir.o", "-o", "sir-app")
            self.assertEqual(
                subprocess.run([self.path / "sir-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_if_return;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "clamp_min")
            cond = t["function"]["return_expr"]["condition"]
            t["function"]["return_expr"]["condition"] = {
                "kind": "if",
                "location": cond["location"],
                "condition": cond,
                "then": cond,
                "else": cond,
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_postfix_calls(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_postfix_calls.cppm",
                         "semantic-postfix-calls.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_postfix_calls.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_postfix_calls.cfmi")
            saved = json.loads(
                (self.path / "semantic_postfix_calls.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"dot-call"', dumped)
            self.assertIn('"arrow-call"', dumped)
            self.assertIn('"operator": "*"', dumped)
            self.assertIn('"operator": "&"', dumped)
            (self.path / "semantic_postfix_calls.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_postfix_calls.cfmi",
                        "semantic-postfix-calls.cpp")
            self.fixture("semantic_postfix_calls.cppm")
            self.invoke("", "-c", "semantic_postfix_calls.cppm", "-o",
                        "spc.o", "--module-semantic-only",
                        "--module-output=spc.cfmi")
            (self.path / "semantic_postfix_calls.cppm").unlink()
            self.invoke("", "-O2", "--module-file=spc.cfmi",
                        "semantic-postfix-calls.cpp", "spc.o", "-o", "spc-app")
            self.assertEqual(
                subprocess.run([self.path / "spc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_postfix_calls;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "combine")
            t["function"]["return_expr"]["left"]["callee"] = "bad::name"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_type_member(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_type_member.cppm",
                         "semantic-type-member.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_type_member.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_type_member.cfmi")
            saved = json.loads(
                (self.path / "semantic_type_member.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"type-member"', dumped)
            (self.path / "semantic_type_member.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_type_member.cfmi",
                        "semantic-type-member.cpp")
            self.fixture("semantic_type_member.cppm")
            self.invoke("", "-c", "semantic_type_member.cppm", "-o",
                        "stm.o", "--module-semantic-only",
                        "--module-output=stm.cfmi")
            (self.path / "semantic_type_member.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stm.cfmi",
                        "semantic-type-member.cpp", "stm.o", "-o", "stm-app")
            self.assertEqual(
                subprocess.run([self.path / "stm-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_type_member;")
            def bad_index(d):
                t = next(x for x in d["templates"]
                         if x["name"] == "doubled_value")
                t["variable"]["value"]["left"]["index"] = 9
            def bad_name(d):
                t = next(x for x in d["templates"]
                         if x["name"] == "doubled_value")
                t["variable"]["value"]["left"]["name"] = "a::b"
            for corrupt in (bad_index, bad_name):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_class_bindings(self):
            for suffix in ("interleaved", "nested-typedef", "static-declarators",
                           "hidden-constant", "bound-alignment", "bit-alias",
                           "prior", "own", "hide-member", "later-name", "qualified-name",
                           "later-cast", "qualified-call", "constructor-pair",
                           "method-combined", "method-pack", "free-array", "free-empty"):
                case = "semantic-class-binding-" + suffix
                with self.subTest(case=case):
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

        def test_semantic_parameter_default_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            for signature in ("int f(T x, int y = x)", "int f(T x, int y = (x))",
                              "int f(T x, int y = y)", "int f(T x, int y = x + 1)"):
                with self.subTest(signature=signature):
                    self.write("api.cppm", f"""export module api;
export template<class T> struct X {{
  static constexpr int x = 42;
  {signature} {{ return y; }}
}};""")
                    for extra in ((), ("--module-semantic-only",)):
                        error = self.diagnostic("E.param.default", *flags, *extra,
                                                "--precompile", "api.cppm", "-o", "api.cfmi")
                        self.assertEqual(error["location"]["line"], 4)

        def test_semantic_class_bound_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            for init, member, code in (
                ("-1", "using A = T[n];", "E.type.array"),
                ("-1", "T a[X::n];", "E.type.array"),
                ("3", "alignas(n) char a;", "E.attr.alignas"),
                ("sizeof(T) - 1", "unsigned a : n;", "E.bitfield.width"),
            ):
                with self.subTest(member=member):
                    self.write("api.cppm", f"""export module api;
export template<class T> struct X {{
  static constexpr int n = {init};
  {member}
}};""")
                    self.write("use.cpp", "import api; int n = sizeof(X<char>);")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "api.cppm", "-o", "api.cfmi")
                    (self.path / "api.cppm").unlink()
                    error = self.diagnostic(code, *flags, "-fsyntax-only",
                                            "--module-file=api.cfmi", "use.cpp")
                    self.assertEqual(Path(error["location"]["file"]).name, "api.cppm")
                    self.assertEqual(error["location"]["line"], 4)

        def test_semantic_class_binding_image(self):
            self.write("api.cppm", """export module api;
template<class T> struct Hidden {
  using U = T;
  static constexpr int n = sizeof(U);
  using A = U[n];
  static constexpr int k = sizeof(A);
  using B = U[k];
  A a;
  int f(T x, int y = sizeof(x), int z = sizeof(y)) const { return y + z; }
  template<class... V> int g(V... v, int n = sizeof...(v)) { return n; }
};
export int ok() { return 42; }""")
            self.write("use.cpp", "import api;")
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            image = json.loads((self.path / "api.cfmi").read_text())
            self.assertNotIn("tokens", image["units"][0])
            (self.path / "api.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")

            def record(data):
                templates = data["units"][0]["declarations"]["templates"]
                return next(x["record"] for x in templates if x["name"] == "Hidden")

            def bound(pattern):
                return pattern["layers"][0]["bound"]

            def default(r):
                return r["methods"][0]["parameters"][1]["default"]

            def evaluated(r):
                r["methods"][0]["parameters"][1]["default"] = default(r)["operand"]

            self.assertEqual([a.get("after_statics", 0) for a in record(image)["aliases"]],
                             [0, 1, 2])
            self.assertEqual(default(record(image))["operand"]["kind"], "method-parameter")
            # Check declaration order and scope even if the importer never uses Hidden.
            for change in (
                lambda r: r["aliases"][0].update(after_statics=-1),
                lambda r: r["aliases"][0].update(after_statics=2),
                lambda r: r["aliases"][2].update(after_statics=3),
                lambda r: r["aliases"][1].pop("after_statics"),
                lambda r: bound(r["aliases"][1]["type"]).update(name="k"),
                lambda r: bound(r["aliases"][2]["type"]).update(name="a"),
                lambda r: bound(r["statics"][1]["value"]["type"]["pattern"]).update(name="k"),
                lambda r: bound(r["fields"][0]["type"]).update(name="a"),
                lambda r: default(r)["operand"].update(index=2),
                lambda r: r["member_templates"][0]["parameters"][1]["default"].update(index=1),
                evaluated,
            ):
                with self.subTest(line=change.__code__.co_firstlineno):
                    changed = copy.deepcopy(image)
                    change(record(changed))
                    self.write("bad.cfmi", json.dumps(changed))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_completion_depth(self):
            self.write("api.cppm", """export module api;
export template<class T> struct F {
  using X = T;
  typename F<T*>::X f(typename F<T*>::X a) { return a; }
};
export template<int N> struct Chain {
  using X = typename Chain<N + 1>::X;
};""")
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            (self.path / "api.cppm").unlink()
            self.write("use.cpp", """import api;
int main() { F<int>* p = nullptr; Chain<0>* q = nullptr; return p || q ? 1 : 42; }""")
            self.check_result(*flags, "--module-file=api.cfmi", "use.cpp")
            for typ, line in (("F<int>", 4), ("Chain<0>", 7)):
                with self.subTest(typ=typ):
                    self.write("use.cpp", f"import api;\nint n = sizeof({typ});")
                    error = self.diagnostic("E.template", *flags, "-fsyntax-only",
                                            "--module-file=api.cfmi", "use.cpp")
                    self.assertIn("instantiation depth exceeded", error["message"])
                    self.assertEqual(Path(error["location"]["file"]).name, "api.cppm")
                    self.assertEqual(error["location"]["line"], line)

        def test_semantic_class_scope(self):
            for suffix in ("alias-equivalent", "self-nested-ref", "pack-empty",
                           "static-capture", "field-chain", "nested-pointer",
                           "other-reversed", "other-partial", "other-forward-method",
                           "default-combined", "default-array", "explicit-alias",
                           "later-equality", "later-template", "later-this",
                           "parameter-friend", "parameter-pack", "parameter-qualified"):
                case = "semantic-class-scope-" + suffix
                with self.subTest(case=case):
                    self.check_semantic_program(case.replace("-", "_"), case, years=(20,))

        def test_semantic_class_scope_diagnostics(self):
            flags = ("--target=vm", "-std=c++20")
            root = self.sources.parent / "diagnostics"
            for suffix, code in (("alias-reordered", "E.overload.ambiguous"),
                                 ("default-origin", "E.overload.ambiguous"),
                                 ("static-different", "E.overload.ambiguous"),
                                 ("explicit-ctor-reject", "E.type.conversion"),
                                 ("default-qualified-false", "E.overload.none")):
                with self.subTest(case=suffix):
                    unit = "semantic_class_scope_" + suffix.replace("-", "_") + ".cppm"
                    body = (root / ("module-class-scope-" + suffix + ".cpp")).read_text()
                    line, = (i for i, s in enumerate(body.splitlines(), 1) if "// cf-fail" in s)
                    self.write("api.cppm", (root / "units" / unit).read_text())
                    self.write("use.cpp", body)
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "api.cppm", "-o", "api.cfmi")
                    (self.path / "api.cppm").unlink()
                    result = self.diagnostic(code, *flags, "-fsyntax-only",
                                             "--module-file=api.cfmi", "use.cpp")
                    self.assertEqual(result["location"]["line"], line)

        def test_semantic_class_scope_image(self):
            # Validate even unexported patterns before instantiating the importer.
            self.write("api.cppm", """export module api;
template<class T> struct Hidden {
  using Self = Hidden;
  using P = T;
  Hidden *next;
  Self *prior;
  static constexpr Self *p = nullptr;
  int rank(T n) const noexcept(sizeof(n) == sizeof(P)) { return 42; }
  int size() const noexcept(sizeof(*this) > 0) { return sizeof(Self); }
};
template<class U> using Other = U;
export int ok() { return 42; }""")
            self.write("use.cpp", "import api;")
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "api.cppm", "-o", "api.cfmi")
            image = json.loads((self.path / "api.cfmi").read_text())
            self.assertNotIn("tokens", image["units"][0])
            (self.path / "api.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")

            def misplaced_self(record, templates):
                templates["Other"]["target"] = record["aliases"][0]["type"]

            def bad_parameter(record, templates):
                operand = record["methods"][0]["noexcept_expr"]["left"]["operand"]
                self.assertEqual(operand["kind"], "method-parameter")
                operand["index"] = 1

            def static_this(record, templates):
                record["methods"][1].update(static=True, const=False)

            for change in (
                lambda r, _: r["fields"][0]["type"].update(layers=[]),
                lambda r, _: r["fields"][1]["type"].update(layers=[]),
                lambda r, _: r["fields"][0]["type"].update(index=0),
                lambda r, _: r["aliases"][0]["type"].update(index=0),
                lambda r, _: r["aliases"][0]["type"].update(name="Other"),
                lambda r, _: r["statics"][0]["type"].update(layers=[]),
                lambda r, _: r["methods"][1]["return_expr"]["type"]["pattern"].update(arguments=[]),
                misplaced_self, bad_parameter, static_this,
            ):
                with self.subTest(line=change.__code__.co_firstlineno):
                    changed = copy.deepcopy(image)
                    entries = changed["units"][0]["declarations"]["templates"]
                    templates = {entry["name"]: entry for entry in entries}
                    change(templates["Hidden"]["record"], templates)
                    self.write("bad.cfmi", json.dumps(changed))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_self(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_self.cppm",
                         "semantic-template-self.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_self.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_self.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_self.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"self"', dumped)
            self.assertIn('"base_index"', dumped)
            (self.path / "semantic_template_self.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_self.cfmi",
                        "semantic-template-self.cpp")
            self.fixture("semantic_template_self.cppm")
            self.invoke("", "-c", "semantic_template_self.cppm", "-o",
                        "stself.o", "--module-semantic-only",
                        "--module-output=stself.cfmi")
            (self.path / "semantic_template_self.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stself.cfmi",
                        "semantic-template-self.cpp", "stself.o", "-o",
                        "stself-app")
            self.assertEqual(
                subprocess.run([self.path / "stself-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_self;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Vec2")
            t["record"]["fields"][0]["type"] = {
                "kind": "self",
                "location": t["record"]["fields"][0]["type"]["location"],
                "const": False,
                "volatile": False,
                "layers": [],
            }
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_defaults(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_defaults.cppm",
                         "semantic-template-defaults.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_defaults.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_defaults.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_defaults.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"default"', dumped)
            (self.path / "semantic_template_defaults.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_defaults.cfmi",
                        "semantic-template-defaults.cpp")
            self.fixture("semantic_template_defaults.cppm")
            self.invoke("", "-c", "semantic_template_defaults.cppm", "-o",
                        "std_def.o", "--module-semantic-only",
                        "--module-output=std_def.cfmi")
            (self.path / "semantic_template_defaults.cppm").unlink()
            self.invoke("", "-O2", "--module-file=std_def.cfmi",
                        "semantic-template-defaults.cpp", "std_def.o", "-o",
                        "std-def-app")
            self.assertEqual(
                subprocess.run([self.path / "std-def-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_defaults;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Counter")
            m = next(x for x in t["record"]["methods"] if x["name"] == "plus")
            del m["parameters"][1]["default"]
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Convert")
            # A non-pack class parameter after a default still needs a default.
            self.assertTrue(t["parameters"][1].pop("pack"))
            self.write("gap.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=gap.cfmi", "use.cpp")

        def test_semantic_template_ops(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_ops.cppm",
                         "semantic-template-ops.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_ops.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_ops.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_ops.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"operator[]"', dumped)
            self.assertIn('"operator()"', dumped)
            self.assertIn('"conversion": true', dumped)
            (self.path / "semantic_template_ops.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_ops.cfmi",
                        "semantic-template-ops.cpp")
            self.write("bad_explicit_conv.cpp",
                       "import semantic_template_ops;\n"
                       "int f(FixedVec<int, 3> v) { return v; }\n")
            self.diagnostic("E.type.conversion", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_ops.cfmi",
                            "bad_explicit_conv.cpp")
            self.fixture("semantic_template_ops.cppm")
            self.invoke("", "-c", "semantic_template_ops.cppm", "-o",
                        "sto.o", "--module-semantic-only",
                        "--module-output=sto.cfmi")
            (self.path / "semantic_template_ops.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sto.cfmi",
                        "semantic-template-ops.cpp", "sto.o", "-o",
                        "sto-app")
            self.assertEqual(
                subprocess.run([self.path / "sto-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_ops;")
            def bad_static_op(d):
                t = next(x for x in d["templates"] if x["name"] == "Adder")
                m = next(x for x in t["record"]["methods"]
                         if x["name"] == "operator+")
                m["static"] = True
            def bad_conv_name(d):
                t = next(x for x in d["templates"] if x["name"] == "Adder")
                m = next(x for x in t["record"]["methods"]
                         if x.get("conversion"))
                m["name"] = "foo"
            for corrupt in (bad_static_op, bad_conv_name):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_static_assert(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_static_assert.cppm",
                         "semantic-static-assert.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_static_assert.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_static_assert.cfmi")
            saved = json.loads(
                (self.path / "semantic_static_assert.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"static_asserts"', dumped)
            (self.path / "semantic_static_assert.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_static_assert.cfmi",
                        "semantic-static-assert.cpp")
            self.write("bad_zero.cpp",
                       "import semantic_static_assert;\n"
                       "AlignedBuf<int, 0> b;\n")
            self.diagnostic("E.static_assert", *flags, "-fsyntax-only",
                            "--module-file=semantic_static_assert.cfmi",
                            "bad_zero.cpp")
            self.write("bad_ptr.cpp",
                       "import semantic_static_assert;\n"
                       "AlignedBuf<int *, 1> b;\n")
            self.diagnostic("E.static_assert", *flags, "-fsyntax-only",
                            "--module-file=semantic_static_assert.cfmi",
                            "bad_ptr.cpp")
            self.fixture("semantic_static_assert.cppm")
            self.invoke("", "-c", "semantic_static_assert.cppm", "-o",
                        "ssa.o", "--module-semantic-only",
                        "--module-output=ssa.cfmi")
            (self.path / "semantic_static_assert.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ssa.cfmi",
                        "semantic-static-assert.cpp", "ssa.o", "-o",
                        "ssa-app")
            self.assertEqual(
                subprocess.run([self.path / "ssa-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_static_assert;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "AlignedBuf" and not x.get("partial"))
            t["record"]["static_asserts"][0]["condition"]["left"]["index"] = 99
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_special(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_special.cppm",
                         "semantic-template-special.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_special.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_special.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_special.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"assignments"', dumped)
            self.assertIn('"destructors"', dumped)
            (self.path / "semantic_template_special.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_special.cfmi",
                        "semantic-template-special.cpp")
            self.write("bad_move_assign.cpp",
                       "import semantic_template_special;\n"
                       "int main() { Handle<int> a(1); a = Handle<int>(2); }\n")
            self.diagnostic("E.overload.deleted", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_special.cfmi",
                            "bad_move_assign.cpp")
            self.write("bad_dtor.cpp",
                       "import semantic_template_special;\n"
                       "int main() { Dead<int> d{1}; return d.v; }\n")
            self.diagnostic("E.dtor.deleted", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_special.cfmi",
                            "bad_dtor.cpp")
            self.fixture("semantic_template_special.cppm")
            self.invoke("", "-c", "semantic_template_special.cppm", "-o",
                        "sts.o", "--module-semantic-only",
                        "--module-output=sts.cfmi")
            (self.path / "semantic_template_special.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sts.cfmi",
                        "semantic-template-special.cpp", "sts.o", "-o",
                        "sts-app")
            self.assertEqual(
                subprocess.run([self.path / "sts-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_special;")
            def both_assign(d):
                t = next(x for x in d["templates"] if x["name"] == "Handle")
                t["record"]["assignments"][0]["deleted"] = True
            def both_dtor(d):
                t = next(x for x in d["templates"] if x["name"] == "Dead")
                t["record"]["destructors"][0]["defaulted"] = True
            for corrupt in (both_assign, both_dtor):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_var_partial(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_var_partial.cppm",
                         "semantic-var-partial.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_var_partial.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_var_partial.cfmi")
            saved = json.loads(
                (self.path / "semantic_var_partial.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"partial": true', dumped)
            self.assertIn('"partial_arguments"', dumped)
            (self.path / "semantic_var_partial.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_var_partial.cfmi",
                        "semantic-var-partial.cpp")
            self.fixture("semantic_var_partial.cppm")
            self.invoke("", "-c", "semantic_var_partial.cppm", "-o",
                        "svp.o", "--module-semantic-only",
                        "--module-output=svp.cfmi")
            (self.path / "semantic_var_partial.cppm").unlink()
            self.invoke("", "-O2", "--module-file=svp.cfmi",
                        "semantic-var-partial.cpp", "svp.o", "-o",
                        "svp-app")
            self.assertEqual(
                subprocess.run([self.path / "svp-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_var_partial;")
            def exported_partial(d):
                t = next(x for x in d["templates"] if x.get("partial"))
                t["exported"] = True
            def wrong_arg_kind(d):
                t = next(x for x in d["templates"]
                         if x["name"] == "rank_v" and x.get("partial"))
                t["partial_arguments"][0] = {
                    "kind": "value",
                    "expression": {"kind": "integer", "value": 1,
                                   "location": t["location"]}}
            def missing_primary(d):
                d["templates"] = [
                    x for x in d["templates"]
                    if not (x["name"] == "rank_v" and not x.get("partial"))]
            for corrupt in (exported_partial, wrong_arg_kind, missing_primary):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_partial_spec(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_partial_spec.cppm",
                         "semantic-partial-spec.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_partial_spec.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_partial_spec.cfmi")
            saved = json.loads(
                (self.path / "semantic_partial_spec.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"partial": true', dumped)
            self.assertIn('"partial_arguments"', dumped)
            (self.path / "semantic_partial_spec.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_partial_spec.cfmi",
                        "semantic-partial-spec.cpp")
            self.fixture("semantic_partial_spec.cppm")
            self.invoke("", "-c", "semantic_partial_spec.cppm", "-o",
                        "sps.o", "--module-semantic-only",
                        "--module-output=sps.cfmi")
            (self.path / "semantic_partial_spec.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sps.cfmi",
                        "semantic-partial-spec.cpp", "sps.o", "-o",
                        "sps-app")
            self.assertEqual(
                subprocess.run([self.path / "sps-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_partial_spec;")
            def exported_partial(d):
                t = next(x for x in d["templates"] if x.get("partial"))
                t["exported"] = True
            def wrong_arg_kind(d):
                t = next(x for x in d["templates"]
                         if x["name"] == "Traits" and x.get("partial"))
                t["partial_arguments"][0] = {
                    "kind": "value",
                    "expression": {"kind": "integer", "value": 1,
                                   "location": t["location"]}}
            def missing_primary(d):
                d["templates"] = [
                    x for x in d["templates"]
                    if not (x["name"] == "Traits" and not x.get("partial"))]
            for corrupt in (exported_partial, wrong_arg_kind, missing_primary):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_member_access(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_member_access.cppm",
                         "semantic-member-access.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_member_access.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_member_access.cfmi")
            saved = json.loads(
                (self.path / "semantic_member_access.cfmi").read_text())
            dumped = json.dumps(saved["units"][0]["declarations"])
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"member"', dumped)
            self.assertIn('"arrow"', dumped)
            self.assertIn('"subscript"', dumped)
            (self.path / "semantic_member_access.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_member_access.cfmi",
                        "semantic-member-access.cpp")
            self.fixture("semantic_member_access.cppm")
            self.invoke("", "-c", "semantic_member_access.cppm", "-o",
                        "sma.o", "--module-semantic-only",
                        "--module-output=sma.cfmi")
            (self.path / "semantic_member_access.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sma.cfmi",
                        "semantic-member-access.cpp", "sma.o", "-o",
                        "sma-app")
            self.assertEqual(
                subprocess.run([self.path / "sma-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_member_access;")
            def bad_member_name(d):
                f = next(x for x in d["functions"] if x["name"] == "sum_pt")
                f["return_expr"]["left"]["name"] = "a::b"
            def bad_subscript_obj(d):
                f = next(x for x in d["functions"] if x["name"] == "at")
                f["return_expr"]["object"]["index"] = 99
            for corrupt in (bad_member_name, bad_subscript_obj):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_func_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_func_templates.cppm",
                         "semantic-func-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_func_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_func_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_func_templates.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"function"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_func_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_func_templates.cfmi",
                        "semantic-func-templates.cpp")
            self.write("bad_constraint.cpp",
                       "import semantic_func_templates;\n"
                       "int x = wide_id(char{1});\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_func_templates.cfmi",
                            "bad_constraint.cpp")
            self.fixture("semantic_func_templates.cppm")
            self.invoke("", "-c", "semantic_func_templates.cppm", "-o",
                        "sft.o", "--module-semantic-only",
                        "--module-output=sft.cfmi")
            (self.path / "semantic_func_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sft.cfmi",
                        "semantic-func-templates.cpp", "sft.o", "-o",
                        "sft-app")
            self.assertEqual(
                subprocess.run([self.path / "sft-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_func_templates;")
            def bad_both_specs(d):
                t = next(x for x in d["templates"] if x["name"] == "add")
                t["function"]["consteval"] = True
            def bad_param_index(d):
                t = next(x for x in d["templates"] if x["name"] == "add")
                t["function"]["return_expr"]["left"]["index"] = 99
            for corrupt in (bad_both_specs, bad_param_index):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_casts(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_casts.cppm", "semantic-casts.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_casts.cppm",
                        "--module-semantic-only", "-o", "semantic_casts.cfmi")
            saved = json.loads((self.path / "semantic_casts.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"cast"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_casts.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_casts.cfmi",
                        "semantic-casts.cpp")
            self.fixture("semantic_casts.cppm")
            self.invoke("", "-c", "semantic_casts.cppm", "-o", "sc.o",
                        "--module-semantic-only", "--module-output=sc.cfmi")
            (self.path / "semantic_casts.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sc.cfmi",
                        "semantic-casts.cpp", "sc.o", "-o", "sc-app")
            self.assertEqual(
                subprocess.run([self.path / "sc-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_casts;")
            def bad_cast_index(d):
                t = next(x for x in d["templates"] if x["name"] == "Caster")
                m = next(x for x in t["record"]["methods"]
                         if x["name"] == "from_n")
                m["return_expr"]["index"] = 99
            def bad_cast_type(d):
                t = next(x for x in d["templates"]
                         if x["name"] == "type_width_v")
                t["variable"]["value"]["type"] = "bogus_t"
            for corrupt in (bad_cast_index, bad_cast_type):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_ctors(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_ctors.cppm",
                         "semantic-template-ctors.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_ctors.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_ctors.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_ctors.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"constructors"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_ctors.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_ctors.cfmi",
                        "semantic-template-ctors.cpp")
            self.write("bad_explicit.cpp",
                       "import semantic_template_ctors;\n"
                       "void f(Box<int, 2>);\n"
                       "void g() { f(10); }\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_ctors.cfmi",
                            "bad_explicit.cpp")
            self.write("bad_copy.cpp",
                       "import semantic_template_ctors;\n"
                       "int main() { NonCopy<int> a(1); NonCopy<int> b(a); }\n")
            self.diagnostic("E.copy.deleted", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_ctors.cfmi",
                            "bad_copy.cpp")
            self.fixture("semantic_template_ctors.cppm")
            self.invoke("", "-c", "semantic_template_ctors.cppm", "-o",
                        "stc.o", "--module-semantic-only",
                        "--module-output=stc.cfmi")
            (self.path / "semantic_template_ctors.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stc.cfmi",
                        "semantic-template-ctors.cpp", "stc.o", "-o",
                        "stc-app")
            self.assertEqual(
                subprocess.run([self.path / "stc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_ctors;")
            def bad_base_index(d):
                t = next(x for x in d["templates"] if x["name"] == "Derived")
                t["record"]["constructors"][0]["initializers"][0]["base_index"] = 99
            def bad_default_params(d):
                t = next(x for x in d["templates"] if x["name"] == "Box")
                c = next(x for x in t["record"]["constructors"] if x["defaulted"])
                c["deleted"] = True
            for corrupt in (bad_base_index, bad_default_params):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_methods(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_methods.cppm",
                         "semantic-template-methods.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_methods.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_methods.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_methods.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"method-parameter"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_methods.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_methods.cfmi",
                        "semantic-template-methods.cpp")
            self.fixture("semantic_template_methods.cppm")
            self.invoke("", "-c", "semantic_template_methods.cppm", "-o",
                        "stm.o", "--module-semantic-only",
                        "--module-output=stm.cfmi")
            (self.path / "semantic_template_methods.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stm.cfmi",
                        "semantic-template-methods.cpp", "stm.o", "-o",
                        "stm-app")
            self.assertEqual(
                subprocess.run([self.path / "stm-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_methods;")
            def bad_method_param(d):
                t = next(x for x in d["templates"] if x["name"] == "Scaled")
                m = next(x for x in t["record"]["methods"]
                         if x["name"] == "apply")
                m["return_expr"]["right"]["index"] = 99
            def field_in_static(d):
                t = next(x for x in d["templates"] if x["name"] == "Scaled")
                m = next(x for x in t["record"]["methods"]
                         if x["name"] == "width")
                m["return_expr"] = {"kind": "field", "name": "v",
                                    "location": m["location"]}
            for corrupt in (bad_method_param, field_in_static):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_eq(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_eq.cppm",
                         "semantic-template-eq.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_eq.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_eq.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_eq.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"defaulted_eqs"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_eq.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_eq.cfmi",
                        "semantic-template-eq.cpp")
            self.fixture("semantic_template_eq.cppm")
            self.invoke("", "-c", "semantic_template_eq.cppm", "-o", "ste.o",
                        "--module-semantic-only", "--module-output=ste.cfmi")
            (self.path / "semantic_template_eq.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ste.cfmi",
                        "semantic-template-eq.cpp", "ste.o", "-o", "ste-app")
            self.assertEqual(
                subprocess.run([self.path / "ste-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_eq;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Box")
            t["record"]["defaulted_eqs"][0]["by_value"] = True
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_dependent_value_types(self):
            flags = ("--target=vm", "-std=c++20")
            for name in (
                "semantic_value_parameter",
                "semantic_value_default",
                "semantic_value_pointer",
                "semantic_value_reference",
                "semantic_value_member",
                "semantic_value_head",
                "semantic_value_inner",
                "semantic_value_deep",
                "semantic_value_pack",
                "semantic_value_earlier",
                "semantic_bound_argument",
                "semantic_bound_specialization",
                "semantic_bound_address",
                "semantic_value_application",
                "semantic_bound_member_pointer",
                "semantic_bound_variable",
                "semantic_bound_object",
                "semantic_bound_class",
                "semantic_bound_enum",
                "semantic_bound_reverse",
                "semantic_bound_level",
                "semantic_bound_dependent",
                "semantic_bound_reference",
                "semantic_bound_template",
                "semantic_bound_concept",
            ):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    table = image["units"][0]["declarations"]
                    self.assertIn('"parameter_type"', json.dumps(table["templates"]))
                    if name == "semantic_bound_argument":
                        argument = table["aliases"][0]["target"]["arguments"][1]
                        argument["type"] = "short"
                        self.write("bad.cfmi", json.dumps(image))
                        self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                        "--module-file=bad.cfmi", user)
                    if name not in ("semantic_value_deep", "semantic_value_inner",
                                    "semantic_value_pointer", "semantic_value_default"):
                        continue
                    head = table["templates"][0]["parameters"]
                    if name == "semantic_value_deep":
                        param, = head[-1]["parameters"]
                        self.assertTrue(param["outer_type"])
                        self.assertTrue(param["outer_default"])
                    elif name == "semantic_value_inner":
                        param = head[0]["parameters"][1]
                        self.assertNotIn("outer_type", param)
                    else:
                        param = head[1]
                    shape = param["parameter_type"]
                    self.assertEqual((shape["kind"], shape["index"]), ("parameter", 0))
                    if name == "semantic_value_pointer":
                        self.assertTrue(shape["const"])
                        self.assertEqual(shape["layers"][0]["kind"], "pointer")
                    for change in ({"value_type": "auto"}, {"outer_type": False},
                                   {"type_desc": {}}, {"kind": "template"},
                                   {"parameter_type": dict(shape, index=1)},
                                   {"parameter_type": dict(shape, index=-1)},
                                   {"parameter_type": dict(shape, kind="self")}):
                        with self.subTest(change=change):
                            before = param.copy()
                            param.update(change)
                            self.write("bad.cfmi", json.dumps(image))
                            param.clear()
                            param.update(before)
                            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                            "--module-file=bad.cfmi", user)

        def test_semantic_variable_identity(self):
            flags = ("--target=vm", "-std=c++20")
            for name in ("semantic_deduced_variable", "semantic_deduced_variables",
                         "semantic_variable_argument", "semantic_variable_reference"):
                with self.subTest(name=name):
                    unit, user = name + ".cppm", name.replace("_", "-") + ".cpp"
                    self.fixture(unit)
                    self.fixture(user)
                    self.invoke("", *flags, "--precompile", unit, "--module-semantic-only",
                                "-o", "api.cfmi")
                    (self.path / unit).unlink()
                    self.check_result(*flags, "--module-file=api.cfmi", user)
                    image = json.loads((self.path / "api.cfmi").read_text())
                    self.assertNotIn("tokens", image["units"][0])
                    rows = image["units"][0]["declarations"]["var_specializations"]
                    if name != "semantic_deduced_variables":
                        self.assertEqual(len(rows), 1)
                        continue
                    left, right = (row["arguments"][0] for row in rows)
                    self.assertNotEqual(left["type"], right["type"])
                    self.assertEqual(left["value"], right["value"])
                    left["type"] = right["type"]
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", user)

        def test_semantic_var_spec(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_var_spec.cppm", "semantic-var-spec.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_var_spec.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_var_spec.cfmi")
            saved = json.loads(
                (self.path / "semantic_var_spec.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn("var_specializations",
                          saved["units"][0]["declarations"])
            (self.path / "semantic_var_spec.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_var_spec.cfmi",
                        "semantic-var-spec.cpp")
            self.fixture("semantic_var_spec.cppm")
            self.invoke("", "-c", "semantic_var_spec.cppm", "-o", "svs.o",
                        "--module-semantic-only", "--module-output=svs.cfmi")
            (self.path / "semantic_var_spec.cppm").unlink()
            self.invoke("", "-O2", "--module-file=svs.cfmi",
                        "semantic-var-spec.cpp", "svs.o", "-o", "svs-app")
            self.assertEqual(
                subprocess.run([self.path / "svs-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_var_spec;")
            def unknown_primary(d):
                d["var_specializations"][0]["primary"] = "NoSuchVar"
            def duplicate_spec(d):
                d["var_specializations"].append(
                    copy.deepcopy(d["var_specializations"][0]))
            def ref_layer_var(d):
                t = next(x for x in d["templates"] if x["name"] == "kind_v")
                t["variable"]["type"]["layers"].append(
                    {"kind": "lvalue-reference", "const": False,
                     "volatile": False})
            for corrupt in (unknown_primary, duplicate_spec, ref_layer_var):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_conditional(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_conditional.cppm",
                         "semantic-conditional.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_conditional.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_conditional.cfmi")
            saved = json.loads(
                (self.path / "semantic_conditional.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"conditional"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_conditional.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_conditional.cfmi",
                        "semantic-conditional.cpp")
            self.fixture("semantic_conditional.cppm")
            self.invoke("", "-c", "semantic_conditional.cppm", "-o", "scond.o",
                        "--module-semantic-only", "--module-output=scond.cfmi")
            (self.path / "semantic_conditional.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scond.cfmi",
                        "semantic-conditional.cpp", "scond.o", "-o",
                        "scond-app")
            self.assertEqual(
                subprocess.run([self.path / "scond-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_conditional;")
            def missing_else(d):
                f = next(x for x in d["functions"] if x["name"] == "abs_val")
                del f["return_expr"]["else"]
            def bad_cond_index(d):
                f = next(x for x in d["functions"] if x["name"] == "abs_val")
                f["return_expr"]["condition"]["left"]["index"] = 99
            for corrupt in (missing_else, bad_cond_index):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_constexpr_methods(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_constexpr_methods.cppm",
                         "semantic-constexpr-methods.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_constexpr_methods.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_constexpr_methods.cfmi")
            saved = json.loads(
                (self.path / "semantic_constexpr_methods.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"return_expr"',
                          json.dumps(saved["units"][0]["declarations"]))
            self.assertIn('"member-call"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_constexpr_methods.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_constexpr_methods.cfmi",
                        "semantic-constexpr-methods.cpp")
            self.fixture("semantic_constexpr_methods.cppm")
            self.invoke("", "-c", "semantic_constexpr_methods.cppm", "-o",
                        "scm.o", "--module-semantic-only",
                        "--module-output=scm.cfmi")
            (self.path / "semantic_constexpr_methods.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scm.cfmi",
                        "semantic-constexpr-methods.cpp", "scm.o", "-o",
                        "scm-app")
            self.assertEqual(
                subprocess.run([self.path / "scm-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_constexpr_methods;")
            def bad_field(d):
                rec = next(x for x in d["records"] if x["name"] == "Vec2")
                m = next(x for x in rec["methods"] if x["name"] == "sum")
                m["return_expr"]["left"]["name"] = "nope"
            def field_in_static(d):
                rec = next(x for x in d["records"] if x["name"] == "Vec2")
                m = next(x for x in rec["methods"] if x["name"] == "bias")
                m["return_expr"] = {"kind": "field", "name": "x",
                                    "location": m["location"]}
            def consteval_without_constexpr(d):
                rec = next(x for x in d["records"] if x["name"] == "Vec2")
                m = next(x for x in rec["methods"] if x["name"] == "tag")
                m["constexpr"] = False
            def unknown_member_call(d):
                rec = next(x for x in d["records"] if x["name"] == "Rect")
                m = next(x for x in rec["methods"] if x["name"] == "twice_area")
                m["return_expr"]["left"]["callee"] = "no_such_method"
            def static_calls_nonstatic(d):
                rec = next(x for x in d["records"] if x["name"] == "Rect")
                m = next(x for x in rec["methods"] if x["name"] == "double_bonus")
                m["return_expr"]["left"]["callee"] = "area"
                m["return_expr"]["left"]["arguments"] = []
            for corrupt in (bad_field, field_in_static,
                            consteval_without_constexpr, unknown_member_call,
                            static_calls_nonstatic):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_constexpr_funcs(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_constexpr_funcs.cppm",
                         "semantic-constexpr-funcs.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_constexpr_funcs.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_constexpr_funcs.cfmi")
            saved = json.loads(
                (self.path / "semantic_constexpr_funcs.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"return_expr"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_constexpr_funcs.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_constexpr_funcs.cfmi",
                        "semantic-constexpr-funcs.cpp")
            self.write("bad_consteval.cpp",
                       "import semantic_constexpr_funcs;\n"
                       "int f(int x) { return compile_only(x); }\n")
            self.diagnostic("E.constexpr", *flags, "-fsyntax-only",
                            "--module-file=semantic_constexpr_funcs.cfmi",
                            "bad_consteval.cpp")
            self.fixture("semantic_constexpr_funcs.cppm")
            self.invoke("", "-c", "semantic_constexpr_funcs.cppm", "-o",
                        "scf.o", "--module-semantic-only",
                        "--module-output=scf.cfmi")
            (self.path / "semantic_constexpr_funcs.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scf.cfmi",
                        "semantic-constexpr-funcs.cpp", "scf.o", "-o",
                        "scf-app")
            self.assertEqual(
                subprocess.run([self.path / "scf-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_constexpr_funcs;")
            def bad_param_index(d):
                f = next(x for x in d["functions"] if x["name"] == "add")
                f["return_expr"]["left"]["index"] = 99
            def constexpr_missing_expr(d):
                f = next(x for x in d["functions"] if x["name"] == "add")
                del f["return_expr"]
            def consteval_without_constexpr(d):
                f = next(x for x in d["functions"]
                         if x["name"] == "compile_only")
                f["constexpr"] = False
            def member_call_in_free_fn(d):
                f = next(x for x in d["functions"] if x["name"] == "add")
                f["return_expr"] = {"kind": "member-call", "callee": "foo",
                                    "arguments": [], "location": f["location"]}
            for corrupt in (bad_param_index, constexpr_missing_expr,
                            consteval_without_constexpr,
                            member_call_in_free_fn):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_concepts(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_concepts.cppm", "semantic-concepts.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_concepts.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_concepts.cfmi")
            saved = json.loads(
                (self.path / "semantic_concepts.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"concept": true',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_concepts.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_concepts.cfmi",
                        "semantic-concepts.cpp")
            self.write("bad_placeholder.cpp",
                       "import semantic_concepts;\n"
                       "int f() { Wide auto bad = 'a'; return bad; }\n")
            self.diagnostic("E.constraint.placeholder", *flags, "-fsyntax-only",
                            "--module-file=semantic_concepts.cfmi",
                            "bad_placeholder.cpp")
            self.write("bad_constraint.cpp",
                       "import semantic_concepts;\n"
                       "template <Wide T> int f(T x) { return x; }\n"
                       "int g() { return f('a'); }\n")
            self.diagnostic("E.overload.none", *flags, "-fsyntax-only",
                            "--module-file=semantic_concepts.cfmi",
                            "bad_constraint.cpp")
            self.fixture("semantic_concepts.cppm")
            self.invoke("", "-c", "semantic_concepts.cppm", "-o", "scon.o",
                        "--module-semantic-only", "--module-output=scon.cfmi")
            (self.path / "semantic_concepts.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scon.cfmi",
                        "semantic-concepts.cpp", "scon.o", "-o", "scon-app")
            self.assertEqual(
                subprocess.run([self.path / "scon-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_concepts;")
            def concept_missing_constraint(d):
                t = next(x for x in d["templates"] if x["name"] == "Wide")
                del t["constraint"]
            def concept_bad_param(d):
                t = next(x for x in d["templates"] if x["name"] == "Wide")
                t["constraint"]["left"]["index"] = 99
            for corrupt in (concept_missing_constraint, concept_bad_param):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_statics(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_statics.cppm",
                         "semantic-template-statics.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_statics.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_statics.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_statics.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"statics"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_statics.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_statics.cfmi",
                        "semantic-template-statics.cpp")
            self.write("bad_access.cpp",
                       "import semantic_template_statics;\n"
                       "int f() { return HiddenConst<int>::secret; }\n")
            self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_statics.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_template_statics.cppm")
            self.invoke("", "-c", "semantic_template_statics.cppm", "-o",
                        "sts.o", "--module-semantic-only",
                        "--module-output=sts.cfmi")
            (self.path / "semantic_template_statics.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sts.cfmi",
                        "semantic-template-statics.cpp", "sts.o", "-o",
                        "sts-app")
            self.assertEqual(
                subprocess.run([self.path / "sts-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_statics;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Traits")
            t["record"]["statics"][0]["value"]["index"] = 99
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_aliases(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_aliases.cppm",
                         "semantic-template-aliases.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_aliases.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_aliases.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_aliases.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"aliases"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_aliases.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_aliases.cfmi",
                        "semantic-template-aliases.cpp")
            self.write("bad_access.cpp",
                       "import semantic_template_aliases;\n"
                       "using X = SecretAlias<int>::hidden_t;\n")
            self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_aliases.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_template_aliases.cppm")
            self.invoke("", "-c", "semantic_template_aliases.cppm", "-o",
                        "sta.o", "--module-semantic-only",
                        "--module-output=sta.cfmi")
            (self.path / "semantic_template_aliases.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sta.cfmi",
                        "semantic-template-aliases.cpp", "sta.o", "-o",
                        "sta-app")
            self.assertEqual(
                subprocess.run([self.path / "sta-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_aliases;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "Box")
            t["record"]["aliases"][0]["name"] = "v"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_class_using_enum(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_class_using_enum.cppm",
                         "semantic-class-using-enum.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_class_using_enum.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_class_using_enum.cfmi")
            saved = json.loads(
                (self.path / "semantic_class_using_enum.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"using_enums"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_class_using_enum.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_class_using_enum.cfmi",
                        "semantic-class-using-enum.cpp")
            self.fixture("semantic_class_using_enum.cppm")
            self.invoke("", "-c", "semantic_class_using_enum.cppm", "-o",
                        "scue.o", "--module-semantic-only",
                        "--module-output=scue.cfmi")
            (self.path / "semantic_class_using_enum.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scue.cfmi",
                        "semantic-class-using-enum.cpp", "scue.o", "-o",
                        "scue-app")
            self.assertEqual(
                subprocess.run([self.path / "scue-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_class_using_enum;")
            image = copy.deepcopy(saved)
            rec = next(x for x in image["units"][0]["declarations"]["records"]
                       if x["name"] == "Holder")
            rec["using_enums"][0]["enum"] = "NoSuchEnum"
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_constrained_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_constrained_templates.cppm",
                         "semantic-constrained-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_constrained_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_constrained_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_constrained_templates.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"constraint"',
                          json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_constrained_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_constrained_templates.cfmi",
                        "semantic-constrained-templates.cpp")
            for bad_src in (
                "import semantic_constrained_templates;\nusing X = SmallBuf<0>;\n",
                "import semantic_constrained_templates;\nBigBox<char> x{1};\n",
                "import semantic_constrained_templates;\nusing Y = WideHead<int>;\n",
            ):
                with self.subTest(bad_src=bad_src.strip()):
                    self.write("bad_constraint.cpp", bad_src)
                    self.diagnostic(
                        "E.template", *flags, "-fsyntax-only",
                        "--module-file=semantic_constrained_templates.cfmi",
                        "bad_constraint.cpp")
            self.fixture("semantic_constrained_templates.cppm")
            self.invoke("", "-c", "semantic_constrained_templates.cppm", "-o",
                        "sct.o", "--module-semantic-only",
                        "--module-output=sct.cfmi")
            (self.path / "semantic_constrained_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sct.cfmi",
                        "semantic-constrained-templates.cpp", "sct.o", "-o",
                        "sct-app")
            self.assertEqual(
                subprocess.run([self.path / "sct-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_constrained_templates;")
            image = copy.deepcopy(saved)
            t = next(x for x in image["units"][0]["declarations"]["templates"]
                     if x["name"] == "SmallBuf")
            t["constraint"]["left"]["left"]["index"] = 99
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_bases(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_bases.cppm",
                         "semantic-template-bases.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_bases.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_bases.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_bases.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"bases"', json.dumps(saved["units"][0]["declarations"]))
            (self.path / "semantic_template_bases.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_bases.cfmi",
                        "semantic-template-bases.cpp")
            self.write("bad_access.cpp",
                       "import semantic_template_bases;\n"
                       "int f(SecretBase<int> s) { return s.b; }\n")
            self.diagnostic("E.class.conversion", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_bases.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_template_bases.cppm")
            self.invoke("", "-c", "semantic_template_bases.cppm", "-o",
                        "stb.o", "--module-semantic-only",
                        "--module-output=stb.cfmi")
            (self.path / "semantic_template_bases.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stb.cfmi",
                        "semantic-template-bases.cpp", "stb.o", "-o",
                        "stb-app")
            self.assertEqual(
                subprocess.run([self.path / "stb-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_bases;")
            def base_with_pointer(d):
                t = next(x for x in d["templates"] if x["name"] == "WithBase")
                t["record"]["bases"][0]["type"]["layers"].append(
                    {"kind": "pointer", "const": False, "volatile": False})
            def base_on_union(d):
                t = next(x for x in d["templates"] if x["name"] == "WithBase")
                t["record"]["key"] = "union"
            for corrupt in (base_with_pointer, base_on_union):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_builtin_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_builtin_templates.cppm",
                         "semantic-builtin-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_builtin_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_builtin_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_builtin_templates.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_builtin_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_builtin_templates.cfmi",
                        "semantic-builtin-templates.cpp")
            self.fixture("semantic_builtin_templates.cppm")
            self.invoke("", "-c", "semantic_builtin_templates.cppm", "-o",
                        "sbt.o", "--module-semantic-only",
                        "--module-output=sbt.cfmi")
            (self.path / "semantic_builtin_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sbt.cfmi",
                        "semantic-builtin-templates.cpp", "sbt.o", "-o",
                        "sbt-app")
            self.assertEqual(
                subprocess.run([self.path / "sbt-app"],
                               timeout=15).returncode, 42)

        def test_semantic_explicit_spec(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_explicit_spec.cppm",
                         "semantic-explicit-spec.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_explicit_spec.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_explicit_spec.cfmi")
            saved = json.loads(
                (self.path / "semantic_explicit_spec.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn("specializations", saved["units"][0]["declarations"])
            (self.path / "semantic_explicit_spec.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_explicit_spec.cfmi",
                        "semantic-explicit-spec.cpp")
            self.fixture("semantic_explicit_spec.cppm")
            self.invoke("", "-c", "semantic_explicit_spec.cppm", "-o",
                        "ses.o", "--module-semantic-only",
                        "--module-output=ses.cfmi")
            (self.path / "semantic_explicit_spec.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ses.cfmi",
                        "semantic-explicit-spec.cpp", "ses.o", "-o",
                        "ses-app")
            self.assertEqual(
                subprocess.run([self.path / "ses-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_explicit_spec;")
            def unknown_primary(d):
                d["specializations"][0]["primary"] = "NoSuchTemplate"
            def duplicate_spec(d):
                d["specializations"].append(
                    copy.deepcopy(d["specializations"][0]))
            for corrupt in (unknown_primary, duplicate_spec):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_pack_class(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_pack_class.cppm",
                         "semantic-pack-class.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_pack_class.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_pack_class.cfmi")
            saved = json.loads(
                (self.path / "semantic_pack_class.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_pack_class.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_pack_class.cfmi",
                        "semantic-pack-class.cpp")
            self.fixture("semantic_pack_class.cppm")
            self.invoke("", "-c", "semantic_pack_class.cppm", "-o",
                        "spc.o", "--module-semantic-only",
                        "--module-output=spc.cfmi")
            (self.path / "semantic_pack_class.cppm").unlink()
            self.invoke("", "-O2", "--module-file=spc.cfmi",
                        "semantic-pack-class.cpp", "spc.o", "-o", "spc-app")
            self.assertEqual(
                subprocess.run([self.path / "spc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_pack_class;")
            def non_trailing_pack(d):
                t = next(x for x in d["templates"] if x["name"] == "Split")
                t["parameters"][0]["pack"] = True
            image = copy.deepcopy(saved)
            non_trailing_pack(image["units"][0]["declarations"])
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_members(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_template_members.cppm",
                         "semantic-template-members.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_template_members.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_template_members.cfmi")
            saved = json.loads(
                (self.path / "semantic_template_members.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_template_members.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_template_members.cfmi",
                        "semantic-template-members.cpp")
            self.write("bad_access.cpp",
                       "import semantic_template_members;\n"
                       "int f(AccessBox<int> b) { return b.priv; }\n")
            self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                            "--module-file=semantic_template_members.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_template_members.cppm")
            self.invoke("", "-c", "semantic_template_members.cppm", "-o",
                        "stm.o", "--module-semantic-only",
                        "--module-output=stm.cfmi")
            (self.path / "semantic_template_members.cppm").unlink()
            self.invoke("", "-O2", "--module-file=stm.cfmi",
                        "semantic-template-members.cpp", "stm.o", "-o",
                        "stm-app")
            self.assertEqual(
                subprocess.run([self.path / "stm-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_template_members;")
            def bad_bitfield_nua(d):
                t = next(x for x in d["templates"] if x["name"] == "BitPack")
                t["record"]["fields"][0]["no_unique_address"] = True
            image = copy.deepcopy(saved)
            bad_bitfield_nua(image["units"][0]["declarations"])
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_defaulted_assign(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_defaulted_assign.cppm",
                         "semantic-defaulted-assign.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_defaulted_assign.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_defaulted_assign.cfmi")
            saved = json.loads(
                (self.path / "semantic_defaulted_assign.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_defaulted_assign.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_defaulted_assign.cfmi",
                        "semantic-defaulted-assign.cpp")
            self.fixture("semantic_defaulted_assign.cppm")
            self.invoke("", "-c", "semantic_defaulted_assign.cppm", "-o",
                        "sda.o", "--module-semantic-only",
                        "--module-output=sda.cfmi")
            (self.path / "semantic_defaulted_assign.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sda.cfmi",
                        "semantic-defaulted-assign.cpp", "sda.o", "-o",
                        "sda-app")
            self.assertEqual(
                subprocess.run([self.path / "sda-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_defaulted_assign;")
            def bad_nonref_param(d):
                r = next(x for x in d["records"] if x["name"] == "Base")
                m = next(x for x in r["methods"]
                         if x["name"] == "operator=" and x["defaulted"])
                m["parameters"][0]["type"]["layers"] = []
            def bad_op_name(d):
                r = next(x for x in d["records"] if x["name"] == "Base")
                m = next(x for x in r["methods"]
                         if x["name"] == "operator=" and x["defaulted"])
                m["name"] = "operator+"
            for corrupt in (bad_nonref_param, bad_op_name):
                image = copy.deepcopy(saved)
                corrupt(image["units"][0]["declarations"])
                self.write("bad.cfmi", json.dumps(image))
                self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_defaulted_eq(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_defaulted_eq.cppm",
                         "semantic-defaulted-eq.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_defaulted_eq.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_defaulted_eq.cfmi")
            saved = json.loads(
                (self.path / "semantic_defaulted_eq.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_defaulted_eq.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_defaulted_eq.cfmi",
                        "semantic-defaulted-eq.cpp")
            self.fixture("semantic_defaulted_eq.cppm")
            self.invoke("", "-c", "semantic_defaulted_eq.cppm", "-o",
                        "sde.o", "--module-semantic-only",
                        "--module-output=sde.cfmi")
            (self.path / "semantic_defaulted_eq.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sde.cfmi",
                        "semantic-defaulted-eq.cpp", "sde.o", "-o", "sde-app")
            self.assertEqual(
                subprocess.run([self.path / "sde-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_defaulted_eq;")
            def bad_defaulted_name(d):
                r = next(x for x in d["records"] if x["name"] == "BaseTag")
                m = next(x for x in r["methods"] if x["name"] == "operator==")
                m["name"] = "operator!="
            image = copy.deepcopy(saved)
            bad_defaulted_name(image["units"][0]["declarations"])
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_struct_fn_ptr_arg(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_struct_fn_ptr_arg.cppm",
                         "semantic-struct-fn-ptr-arg.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_struct_fn_ptr_arg.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_struct_fn_ptr_arg.cfmi")
            text = (self.path / "semantic_struct_fn_ptr_arg.cfmi").read_text()
            saved = json.loads(text)
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"function":"pick"', text)
            (self.path / "semantic_struct_fn_ptr_arg.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_struct_fn_ptr_arg.cfmi",
                        "semantic-struct-fn-ptr-arg.cpp")
            self.fixture("semantic_struct_fn_ptr_arg.cppm")
            self.invoke("", "-c", "semantic_struct_fn_ptr_arg.cppm", "-o",
                        "ssfpa.o", "--module-semantic-only",
                        "--module-output=ssfpa.cfmi")
            (self.path / "semantic_struct_fn_ptr_arg.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ssfpa.cfmi",
                        "semantic-struct-fn-ptr-arg.cpp", "ssfpa.o", "-o",
                        "ssfpa-app")
            self.assertEqual(
                subprocess.run([self.path / "ssfpa-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_struct_fn_ptr_arg;")
            def unknown_fn_addr(d):
                a = next(x for x in d["aliases"] if x["name"] == "Picked")
                a["target"]["arguments"][0]["addresses"][0]["function"] = "nope"
            def string_addr_rejected(d):
                a = next(x for x in d["aliases"] if x["name"] == "Picked")
                a["target"]["arguments"][0]["addresses"][0] = {
                    "slot": 0, "string": "6f6b00", "align": 1
                }
            for corrupt in (unknown_fn_addr, string_addr_rejected):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_fn_ptr_const(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_fn_ptr_const.cppm",
                         "semantic-fn-ptr-const.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_fn_ptr_const.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_fn_ptr_const.cfmi")
            saved = json.loads(
                (self.path / "semantic_fn_ptr_const.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_fn_ptr_const.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_fn_ptr_const.cfmi",
                        "semantic-fn-ptr-const.cpp")
            self.fixture("semantic_fn_ptr_const.cppm")
            self.invoke("", "-c", "semantic_fn_ptr_const.cppm", "-o",
                        "sfpc.o", "--module-semantic-only",
                        "--module-output=sfpc.cfmi")
            (self.path / "semantic_fn_ptr_const.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sfpc.cfmi",
                        "semantic-fn-ptr-const.cpp", "sfpc.o", "-o",
                        "sfpc-app")
            self.assertEqual(
                subprocess.run([self.path / "sfpc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_fn_ptr_const;")
            def unknown_fn(d):
                v = next(x for x in d["objects"] if x["name"] == "inc_ptr")
                v["addresses"][0]["function"] = "missing"
            def wrong_sig(d):
                v = next(x for x in d["objects"] if x["name"] == "inc_ptr")
                v["addresses"][0]["function"] = "add"
            def both_fn_and_name(d):
                v = next(x for x in d["objects"] if x["name"] == "inc_ptr")
                v["addresses"][0]["name"] = "inc_ptr"
            for corrupt in (unknown_fn, wrong_sig, both_fn_and_name):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_string_const(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_string_const.cppm",
                         "semantic-string-const.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_string_const.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_string_const.cfmi")
            saved = json.loads(
                (self.path / "semantic_string_const.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_string_const.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_string_const.cfmi",
                        "semantic-string-const.cpp")
            self.fixture("semantic_string_const.cppm")
            self.invoke("", "-c", "semantic_string_const.cppm", "-o",
                        "ssc.o", "--module-semantic-only",
                        "--module-output=ssc.cfmi")
            (self.path / "semantic_string_const.cppm").unlink()
            self.invoke("", "-O2", "--module-file=ssc.cfmi",
                        "semantic-string-const.cpp", "ssc.o", "-o", "ssc-app")
            self.assertEqual(
                subprocess.run([self.path / "ssc-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_string_const;")
            def no_nul(d):
                v = next(x for x in d["objects"] if x["name"] == "greeting")
                v["addresses"][0]["string"] = "616263"
                v["addresses"][0]["last"] = 3
            def bad_align(d):
                v = next(x for x in d["objects"] if x["name"] == "greeting")
                v["addresses"][0]["align"] = 3
            def both_name_and_string(d):
                v = next(x for x in d["objects"] if x["name"] == "greeting")
                v["addresses"][0]["name"] = "greeting"
            def wrong_align_for_char(d):
                v = next(x for x in d["objects"] if x["name"] == "greeting")
                v["addresses"][0]["align"] = 2
                v["addresses"][0]["string"] = "61000000"
                v["addresses"][0]["last"] = 4
            for corrupt in (no_nul, bad_align, both_name_and_string,
                            wrong_align_for_char):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_class_using(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_class_using.cppm",
                         "semantic-class-using.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_class_using.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_class_using.cfmi")
            saved = json.loads(
                (self.path / "semantic_class_using.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_class_using.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_class_using.cfmi",
                        "semantic-class-using.cpp")
            self.write("bad_access.cpp",
                       "import semantic_class_using;\n"
                       "int f(Derived &d){return d.secret;}")
            self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                            "--module-file=semantic_class_using.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_class_using.cppm")
            self.invoke("", "-c", "semantic_class_using.cppm", "-o",
                        "scu.o", "--module-semantic-only",
                        "--module-output=scu.cfmi")
            (self.path / "semantic_class_using.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scu.cfmi",
                        "semantic-class-using.cpp", "scu.o", "-o", "scu-app")
            self.assertEqual(
                subprocess.run([self.path / "scu-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_class_using;")
            def bad_inherited_base(d):
                r = next(x for x in d["records"] if x["name"] == "Derived")
                r["inherited_bases"] = ["Missing"]
            def bad_member_using(d):
                r = next(x for x in d["records"] if x["name"] == "Base")
                r["member_usings"] = [
                    {"name": "x", "declaring": "Derived", "access": "public"}
                ]
            for corrupt in (bad_inherited_base, bad_member_using):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_explicit_object(self):
            flags = ("--target=vm", "-std=c++23")
            for name in ("semantic_explicit_object.cppm",
                         "semantic-explicit-object.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_explicit_object.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_explicit_object.cfmi")
            saved = json.loads(
                (self.path / "semantic_explicit_object.cfmi").read_text())
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            (self.path / "semantic_explicit_object.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_explicit_object.cfmi",
                        "semantic-explicit-object.cpp")
            self.fixture("semantic_explicit_object.cppm")
            self.invoke("", "-std=c++23", "-c",
                        "semantic_explicit_object.cppm", "-o", "seo.o",
                        "--module-semantic-only", "--module-output=seo.cfmi")
            (self.path / "semantic_explicit_object.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2", "--module-file=seo.cfmi",
                        "semantic-explicit-object.cpp", "seo.o", "-o",
                        "seo-app")
            self.assertEqual(
                subprocess.run([self.path / "seo-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_explicit_object;")
            def second_param_object(d):
                r = next(x for x in d["records"] if x["name"] == "Counter")
                m = next(x for x in r["methods"] if x["name"] == "read")
                m["parameters"][1]["object"] = True
            def const_method_object(d):
                r = next(x for x in d["records"] if x["name"] == "Counter")
                m = next(x for x in r["methods"] if x["name"] == "read")
                m["const"] = True
            for corrupt in (second_param_object, const_method_object):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_virtual_base(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_virtual_base.cppm",
                         "semantic-virtual-base.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_virtual_base.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_virtual_base.cfmi")
            saved = json.loads(
                (self.path / "semantic_virtual_base.cfmi").read_text())
            (self.path / "semantic_virtual_base.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_virtual_base.cfmi",
                        "semantic-virtual-base.cpp")
            self.fixture("semantic_virtual_base.cppm")
            self.invoke("", "-c", "semantic_virtual_base.cppm", "-o",
                        "svb.o", "--module-semantic-only",
                        "--module-output=svb.cfmi")
            (self.path / "semantic_virtual_base.cppm").unlink()
            self.invoke("", "-O2", "--module-file=svb.cfmi",
                        "semantic-virtual-base.cpp", "svb.o", "-o", "svb-app")
            self.assertEqual(
                subprocess.run([self.path / "svb-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_virtual_base;")
            def bad_virtual_flag(d):
                r = next(x for x in d["records"] if x["name"] == "Left")
                r["bases"][0]["virtual"] = "yes"
            def dup_direct_base(d):
                r = next(x for x in d["records"] if x["name"] == "Left")
                r["bases"].append(copy.deepcopy(r["bases"][0]))
            for corrupt in (bad_virtual_flag, dup_direct_base):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_friend_defaulted_eq(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_friend_defaulted_eq.cppm",
                         "semantic-friend-defaulted-eq.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_friend_defaulted_eq.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_friend_defaulted_eq.cfmi")
            text = (self.path / "semantic_friend_defaulted_eq.cfmi").read_text()
            saved = json.loads(text)
            self.assertIn("declarations", saved["units"][0])
            self.assertNotIn("tokens", saved["units"][0])
            self.assertIn('"defaulted":true', text)
            self.assertIn('"hidden_in"', text)
            (self.path / "semantic_friend_defaulted_eq.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_friend_defaulted_eq.cfmi",
                        "semantic-friend-defaulted-eq.cpp")
            self.fixture("semantic_friend_defaulted_eq.cppm")
            self.invoke("", "-c", "semantic_friend_defaulted_eq.cppm", "-o",
                        "sfde.o", "--module-semantic-only",
                        "--module-output=sfde.cfmi")
            (self.path / "semantic_friend_defaulted_eq.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sfde.cfmi",
                        "semantic-friend-defaulted-eq.cpp", "sfde.o", "-o",
                        "sfde-app")
            self.assertEqual(
                subprocess.run([self.path / "sfde-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_friend_defaulted_eq;")
            def bad_defaulted_fn_name(d):
                f = next(x for x in d["functions"]
                         if x["name"] == "operator==" and x.get("defaulted"))
                f["name"] = "operator!="
            def bad_hidden_record(d):
                f = next(x for x in d["functions"]
                         if x["name"] == "operator==" and x.get("defaulted"))
                f["hidden_in"] = ["Missing"]
            for corrupt in (bad_defaulted_fn_name, bad_hidden_record):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_friends(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_friends.cppm", "semantic-friends.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_friends.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_friends.cfmi")
            saved = json.loads(
                (self.path / "semantic_friends.cfmi").read_text())
            (self.path / "semantic_friends.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_friends.cfmi",
                        "semantic-friends.cpp")
            self.write("bad_access.cpp",
                       "import semantic_friends;\n"
                       "int f(const Vault &v){return v.secret;}")
            self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                            "--module-file=semantic_friends.cfmi",
                            "bad_access.cpp")
            self.fixture("semantic_friends.cppm")
            self.invoke("", "-c", "semantic_friends.cppm", "-o", "sfr.o",
                        "--module-semantic-only", "--module-output=sfr.cfmi")
            (self.path / "semantic_friends.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sfr.cfmi",
                        "semantic-friends.cpp", "sfr.o", "-o", "sfr-app")
            self.assertEqual(
                subprocess.run([self.path / "sfr-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_friends;")
            def bad_friend_class(d):
                r = next(x for x in d["records"] if x["name"] == "Vault")
                r["friend_classes"] = ["Missing"]
            def bad_friend_fn(d):
                r = next(x for x in d["records"] if x["name"] == "Vault")
                r["friend_functions"][0]["name"] = "missing"
            for corrupt in (bad_friend_class, bad_friend_fn):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_conv_member_ptr(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_conv_member_ptr.cppm",
                         "semantic-conv-member-ptr.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_conv_member_ptr.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_conv_member_ptr.cfmi")
            saved = json.loads(
                (self.path / "semantic_conv_member_ptr.cfmi").read_text())
            (self.path / "semantic_conv_member_ptr.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_conv_member_ptr.cfmi",
                        "semantic-conv-member-ptr.cpp")
            self.write("bad_conv.cpp",
                       "import semantic_conv_member_ptr;\n"
                       "bool f(ExplicitOnly e){ bool b = e; return b; }")
            self.diagnostic("E.type.conversion", *flags, "-fsyntax-only",
                            "--module-file=semantic_conv_member_ptr.cfmi",
                            "bad_conv.cpp")
            self.fixture("semantic_conv_member_ptr.cppm")
            self.invoke("", "-c", "semantic_conv_member_ptr.cppm", "-o",
                        "scmp.o", "--module-semantic-only",
                        "--module-output=scmp.cfmi")
            (self.path / "semantic_conv_member_ptr.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scmp.cfmi",
                        "semantic-conv-member-ptr.cpp", "scmp.o", "-o",
                        "scmp-app")
            self.assertEqual(
                subprocess.run([self.path / "scmp-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_conv_member_ptr;")
            def missing_owner(d):
                a = next(x for x in d["aliases"] if x["name"] == "FieldPtr")
                del a["target"]["layers"][0]["owner"]
            def unknown_owner(d):
                a = next(x for x in d["aliases"] if x["name"] == "FieldPtr")
                a["target"]["layers"][0]["owner"] = "Missing"
            def conv_with_params(d):
                r = next(x for x in d["records"] if x["name"] == "Counter")
                m = next(x for x in r["methods"] if x.get("conversion"))
                m["parameters"] = [
                    {"name": "x", "location": m["location"],
                     "type": m["result"]}]
            for corrupt in (missing_owner, unknown_owner, conv_with_params):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_deleted(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_deleted.cppm", "semantic-deleted.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_deleted.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_deleted.cfmi")
            saved = json.loads(
                (self.path / "semantic_deleted.cfmi").read_text())
            (self.path / "semantic_deleted.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_deleted.cfmi",
                        "semantic-deleted.cpp")
            for stmt, code in (
                    ("int f(){return accept(1.5);}", "E.overload.deleted"),
                    ("MoveOnly f(const MoveOnly &a){return a;}",
                     "E.copy.deleted"),
                    ("void f(){forbidden();}", "E.overload.deleted")):
                with self.subTest(stmt=stmt):
                    self.write("bad_del.cpp",
                               "import semantic_deleted;\n" + stmt)
                    problem = self.diagnostic(
                        code, *flags, "-fsyntax-only",
                        "--module-file=semantic_deleted.cfmi", "bad_del.cpp")
                    if "forbidden" in stmt:
                        self.assertIn("do not call", problem["message"])
            self.fixture("semantic_deleted.cppm")
            self.invoke("", "-std=c++26", "-c", "semantic_deleted.cppm", "-o",
                        "sdel.o", "--module-semantic-only",
                        "--module-output=sdel.cfmi")
            (self.path / "semantic_deleted.cppm").unlink()
            self.invoke("", "-std=c++26", "-O2", "--module-file=sdel.cfmi",
                        "semantic-deleted.cpp", "sdel.o", "-o", "sdel-app")
            self.assertEqual(
                subprocess.run([self.path / "sdel-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_deleted;")
            def msg_not_deleted(d):
                f = next(x for x in d["functions"]
                         if x["name"] == "accept" and not x.get("deleted"))
                f["deletion_message"] = "nope"
            def deleted_not_defined(d):
                f = next(x for x in d["functions"]
                         if x["name"] == "forbidden")
                f["defined"] = False
            for corrupt in (msg_not_deleted, deleted_not_defined):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")
            self.diagnostic("E.module.dialect", "--target=vm", "-std=c++23",
                            "-fsyntax-only",
                            "--module-file=semantic_deleted.cfmi", "use.cpp")

        def test_semantic_nested_types(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_nested_types.cppm",
                         "semantic-nested-types.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_nested_types.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_nested_types.cfmi")
            saved = json.loads(
                (self.path / "semantic_nested_types.cfmi").read_text())
            (self.path / "semantic_nested_types.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_nested_types.cfmi",
                        "semantic-nested-types.cpp")
            for expr in (
                    "Outer::PrivInner x;",
                    "Outer::PrivMode m = Outer::PrivMode::Hidden;",
                    "Outer::ProtInner p;"):
                with self.subTest(expr=expr):
                    self.write("bad_nest.cpp",
                               "import semantic_nested_types;\n"
                               "void f(){" + expr + "}")
                    self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                                    "--module-file=semantic_nested_types.cfmi",
                                    "bad_nest.cpp")
            self.fixture("semantic_nested_types.cppm")
            self.invoke("", "-c", "semantic_nested_types.cppm", "-o",
                        "snt.o", "--module-semantic-only",
                        "--module-output=snt.cfmi")
            (self.path / "semantic_nested_types.cppm").unlink()
            self.invoke("", "-O2", "--module-file=snt.cfmi",
                        "semantic-nested-types.cpp", "snt.o", "-o", "snt-app")
            self.assertEqual(
                subprocess.run([self.path / "snt-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_nested_types;")
            def bad_enclosing(d):
                r = next(x for x in d["records"] if x["name"] == "Outer::Inner")
                r["enclosing"] = "Missing"
            def bad_access(d):
                r = next(x for x in d["records"] if x["name"] == "Outer::Inner")
                r["access"] = "friend"
            def access_without_enclosing(d):
                r = next(x for x in d["records"] if x["name"] == "Outer")
                r["access"] = "private"
            for corrupt in (bad_enclosing, bad_access,
                            access_without_enclosing):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_runtime_members(self):
            for file in ("semantic_special_members.cppm", "semantic_special_members.cppu",
                         "semantic-special-members.cpp"):
                self.fixture(file)
            self.invoke("", "-c", "semantic_special_members.cppm", "-o", "api.o",
                        "--module-semantic-only", "--module-output=api.cfmi")
            (self.path / "semantic_special_members.cppm").unlink()
            saved = json.loads((self.path / "api.cfmi").read_text())
            self.invoke("", "--module-file=api.cfmi", "-c", "semantic_special_members.cppu",
                        "-o", "impl.o")
            (self.path / "semantic_special_members.cppu").unlink()
            self.invoke("", "-O2", "--module-file=api.cfmi", "semantic-special-members.cpp",
                        "api.o", "impl.o", "-o", "members-app")
            self.assertEqual(
                subprocess.run([self.path / "members-app"], timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_special_members;")
            for kind, field, value in (
                ("ctor", "static", True), ("ctor", "inline", True),
                ("ctor", "ref", "rvalue"), ("ctor", "dtor", True),
                ("ctor", "initializers", []), ("dtor", "const", True),
                ("dtor", "variadic", True), ("dtor", "explicit", True),
                ("dtor", "constexpr", True), ("dtor", "inline", True),
            ):
                with self.subTest(kind=kind, field=field):
                    bad = copy.deepcopy(saved)
                    records = bad["units"][0]["declarations"]["records"]
                    record = next(r for r in records if r["name"] == "Token")
                    method = next(m for m in record["methods"]
                                  if m[kind] and not m.get("deleted"))
                    method[field] = value
                    self.write("bad.cfmi", json.dumps(bad))
                    self.diagnostic("E.module.image", "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_named_operators(self):
            for unit in ("semantic_storage", "semantic_array_storage",
                         "semantic_placement", "semantic_await_op"):
                with self.subTest(unit=unit):
                    provider = unit + ".cppm"
                    client = unit.replace("_", "-") + ".cpp"
                    self.fixture(provider)
                    self.fixture(client)
                    self.invoke("", "-c", provider, "-o", "api.o",
                                "--module-semantic-only", "--module-output=api.cfmi")
                    (self.path / provider).unlink()
                    self.invoke("", "-O2", "--module-file=api.cfmi", client,
                                "api.o", "-o", "ops-app")
                    result = subprocess.run([self.path / "ops-app"], timeout=15)
                    self.assertEqual(result.returncode, 42)

        def test_semantic_storage_validation(self):
            self.fixture("semantic_storage.cppm")
            flags = ("--target=vm", "-std=c++20")
            self.invoke("", *flags, "--precompile", "semantic_storage.cppm",
                        "--module-semantic-only", "-o", "api.cfmi")
            (self.path / "semantic_storage.cppm").unlink()
            self.write("use.cpp", "import semantic_storage;")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")
            saved = json.loads((self.path / "api.cfmi").read_text())
            for name, change in (
                ("operator new", {"static": False}),
                ("operator new", {"parameters": []}),
                ("operator new", {"name": "operator new []"}),
                ("operator delete", {"noexcept": False}),
                ("operator delete", {"conversion": True}),
                ("operator delete", {"name": "operator new[]"}),
            ):
                with self.subTest(name=name, change=change):
                    image = copy.deepcopy(saved)
                    records = image["units"][0]["declarations"]["records"]
                    record = next(r for r in records if r["name"] == "Item")
                    method = next(m for m in record["methods"] if m["name"] == name)
                    method.update(change)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_virtual_slots(self):
            for file in ("semantic_virtual_slots.cppm", "semantic-virtual-slots.cpp"):
                self.fixture(file)
            self.invoke("", "-c", "semantic_virtual_slots.cppm", "-o", "api.o",
                        "--module-semantic-only", "--module-output=api.cfmi")
            (self.path / "semantic_virtual_slots.cppm").unlink()
            self.invoke("", "-O2", "--module-file=api.cfmi", "semantic-virtual-slots.cpp",
                        "api.o", "-o", "slots-app")
            self.assertEqual(
                subprocess.run([self.path / "slots-app"], timeout=15).returncode, 42)

        def test_semantic_virtual(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_virtual.cppm", "semantic-virtual.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_virtual.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_virtual.cfmi")
            saved = json.loads(
                (self.path / "semantic_virtual.cfmi").read_text())
            (self.path / "semantic_virtual.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_virtual.cfmi",
                        "semantic-virtual.cpp")
            self.write("abstract.cpp", "import semantic_virtual;\nShape s;")
            self.diagnostic("E.class.abstract", *flags, "-fsyntax-only",
                            "--module-file=semantic_virtual.cfmi",
                            "abstract.cpp")
            self.write("final_ov.cpp",
                       "import semantic_virtual;\n"
                       "struct Bad : Rect { int kind() const override { return 0; } };")
            self.diagnostic("E.virtual.final", *flags, "-fsyntax-only",
                            "--module-file=semantic_virtual.cfmi",
                            "final_ov.cpp")
            self.fixture("semantic_virtual.cppm")
            self.invoke("", "-c", "semantic_virtual.cppm", "-o", "sv.o",
                        "--module-semantic-only", "--module-output=sv.cfmi")
            (self.path / "semantic_virtual.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sv.cfmi",
                        "semantic-virtual.cpp", "sv.o", "-o", "sv-app")
            self.assertEqual(
                subprocess.run([self.path / "sv-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_virtual;")
            def bad_override(d):
                r = next(x for x in d["records"] if x["name"] == "Shape")
                m = next(x for x in r["methods"] if x["name"] == "kind")
                m["override"] = True
            def pure_not_virtual(d):
                r = next(x for x in d["records"] if x["name"] == "Shape")
                m = next(x for x in r["methods"] if x["name"] == "area")
                m["virtual"] = False
            def static_virtual(d):
                r = next(x for x in d["records"] if x["name"] == "Shape")
                m = next(x for x in r["methods"] if x["name"] == "kind")
                m["static"] = True
            for corrupt in (bad_override, pure_not_virtual, static_virtual):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_fn_ptr_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_fn_ptr_templates.cppm",
                         "semantic-fn-ptr-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_fn_ptr_templates.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_fn_ptr_templates.cfmi")
            saved = json.loads(
                (self.path / "semantic_fn_ptr_templates.cfmi").read_text())
            (self.path / "semantic_fn_ptr_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_fn_ptr_templates.cfmi",
                        "semantic-fn-ptr-templates.cpp")
            self.fixture("semantic_fn_ptr_templates.cppm")
            self.invoke("", "-c", "semantic_fn_ptr_templates.cppm", "-o",
                        "sfpt.o", "--module-semantic-only",
                        "--module-output=sfpt.cfmi")
            (self.path / "semantic_fn_ptr_templates.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sfpt.cfmi",
                        "semantic-fn-ptr-templates.cpp", "sfpt.o", "-o",
                        "sfpt-app")
            self.assertEqual(
                subprocess.run([self.path / "sfpt-app"],
                               timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_fn_ptr_templates;")
            def bad_target(d):
                a = next(x for x in d["aliases"] if x["name"] == "TwiceCaller")
                a["target"]["arguments"][0]["target"] = "missing"
            def empty_target(d):
                a = next(x for x in d["aliases"] if x["name"] == "TwiceCaller")
                a["target"]["arguments"][0]["target"] = ""
            for corrupt in (bad_target, empty_target):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_udl(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_udl.cppm", "semantic-udl.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_udl.cppm",
                        "--module-semantic-only", "-o", "semantic_udl.cfmi")
            saved = json.loads((self.path / "semantic_udl.cfmi").read_text())
            (self.path / "semantic_udl.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_udl.cfmi", "semantic-udl.cpp")
            self.fixture("semantic_udl.cppm")
            self.invoke("", "-c", "semantic_udl.cppm", "-o", "sudl.o",
                        "--module-semantic-only", "--module-output=sudl.cfmi")
            (self.path / "semantic_udl.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sudl.cfmi",
                        "semantic-udl.cpp", "sudl.o", "-o", "sudl-app")
            self.assertEqual(
                subprocess.run([self.path / "sudl-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_udl;")
            def empty_suffix(d):
                f = next(x for x in d["functions"]
                         if x["name"] == 'operator""_scale')
                f["name"] = 'operator""'
            def bad_suffix(d):
                f = next(x for x in d["functions"]
                         if x["name"] == 'operator""_scale')
                f["name"] = 'operator""123'
            def c_link_udl(d):
                f = next(x for x in d["functions"]
                         if x["name"] == 'operator""_scale')
                f["c_link"] = True
            for corrupt in (empty_suffix, bad_suffix, c_link_udl):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_class_members(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_class_members.cppm",
                         "semantic-class-members.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_class_members.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_class_members.cfmi")
            saved = json.loads(
                (self.path / "semantic_class_members.cfmi").read_text())
            (self.path / "semantic_class_members.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_class_members.cfmi",
                        "semantic-class-members.cpp")
            for expr in (
                    "using X = Box::Secret;",
                    "int f(){return Box::hidden;}"):
                with self.subTest(expr=expr):
                    self.write("bad_member.cpp",
                               "import semantic_class_members;\n" + expr)
                    self.diagnostic("E.member.access", *flags, "-fsyntax-only",
                                    "--module-file=semantic_class_members.cfmi",
                                    "bad_member.cpp")
            self.fixture("semantic_class_members.cppm")
            self.invoke("", "-c", "semantic_class_members.cppm", "-o",
                        "scm.o", "--module-semantic-only",
                        "--module-output=scm.cfmi")
            (self.path / "semantic_class_members.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scm.cfmi",
                        "semantic-class-members.cpp", "scm.o", "-o", "scm-app")
            self.assertEqual(
                subprocess.run([self.path / "scm-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_class_members;")
            def bad_alias_access(d):
                r = next(x for x in d["records"] if x["name"] == "Box")
                r["aliases"][0]["access"] = "friend"
            def bad_static_symbol(d):
                r = next(x for x in d["records"] if x["name"] == "Box")
                r["static_fields"][0]["symbol"] = "spoof"
            def dup_static_name(d):
                r = next(x for x in d["records"] if x["name"] == "Box")
                r["static_fields"].append(copy.deepcopy(r["static_fields"][0]))
            for corrupt in (bad_alias_access, bad_static_symbol,
                            dup_static_name):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_access_control(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_access_control.cppm",
                         "semantic-access-control.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_access_control.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_access_control.cfmi")
            saved = json.loads(
                (self.path / "semantic_access_control.cfmi").read_text())
            (self.path / "semantic_access_control.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_access_control.cfmi",
                        "semantic-access-control.cpp")
            for expr, code in (
                    ("int f(Account &a){return a.secret;}", "E.member.access"),
                    ("int f(Account &a){return a.bonus;}", "E.member.access"),
                    ("int f(Account &a){return a.secret_add(1);}",
                     "E.member.access"),
                    ("int f(PrivateDerived &d){return d.val;}",
                     "E.class.conversion")):
                with self.subTest(expr=expr):
                    self.write("bad_access.cpp",
                               "import semantic_access_control;\n" + expr)
                    self.diagnostic(code, *flags, "-fsyntax-only",
                                    "--module-file=semantic_access_control.cfmi",
                                    "bad_access.cpp")
            self.fixture("semantic_access_control.cppm")
            self.invoke("", "-c", "semantic_access_control.cppm", "-o",
                        "sac.o", "--module-semantic-only",
                        "--module-output=sac.cfmi")
            (self.path / "semantic_access_control.cppm").unlink()
            self.invoke("", "-O2", "--module-file=sac.cfmi",
                        "semantic-access-control.cpp", "sac.o", "-o", "sac-app")
            self.assertEqual(
                subprocess.run([self.path / "sac-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_access_control;")
            def bad_field_access(d):
                r = next(x for x in d["records"] if x["name"] == "Account")
                r["fields"][0]["access"] = "friend"
            def bad_base_access(d):
                r = next(x for x in d["records"]
                         if x["name"] == "PrivateDerived")
                r["bases"][0]["access"] = "friend"
            def bad_method_access(d):
                r = next(x for x in d["records"] if x["name"] == "Account")
                r["methods"][0]["access"] = "friend"
            for corrupt in (bad_field_access, bad_base_access,
                            bad_method_access):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_vectorcall(self):
            self.write("use.cpp", """import api;
static_assert(__is_same(Callback, decltype(&twice)));
static_assert(!__is_same(Callback, int (*)(int)));
int use(Box const &object, Callback f) {
  return twice(10) + object.add(11) + f(1);
}
""")
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                flags = ("--target=" + target, "-std=c++20")
                self.write("api.cppm", """export module api;
export using Callback = int (__vectorcall *)(int);
export extern "C" int __vectorcall twice(int);
export struct Box { int __vectorcall add(int) const; };
""")
                self.invoke("", *flags, "--precompile", "api.cppm",
                            "--module-semantic-only", "-o", "api.cfmi")
                (self.path / "api.cppm").unlink()
                self.invoke("", *flags, "--emit-ir", "--module-file=api.cfmi",
                            "use.cpp", "-o", "use.cfir")
                module = json.loads((self.path / "use.cfir").read_text())
                calls = [op for f in module["functions"] for op in f["code"]
                         if op.get("vectorcall")]
                self.assertCountEqual([op["op"] for op in calls], ["call", "call", "indirect"])
                self.assertIn("twice@@8", {op.get("symbol") for op in calls})
                saved = json.loads((self.path / "api.cfmi").read_text())
                unit = saved["units"][0]
                self.assertNotIn("tokens", unit)
                self.assertTrue(unit["declarations"]["aliases"][0]["target"]["vectorcall"])
                for update in ({"variadic": True}, {"vectorcall": "yes"}):
                    image = copy.deepcopy(saved)
                    decl = image["units"][0]["declarations"]["functions"][0]
                    self.assertTrue(decl["vectorcall"])
                    decl.update(update)
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_dll(self):
            self.write("use.cpp", """
import api;
int read() { Box b{7}; return b.add(total) + Box::shared + twice(2); }
""")
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                flags = ("--target=" + target, "-std=c++20")
                self.write("api.cppm", """
export module api;
export extern "C" __declspec(dllimport) int total;
export extern "C" __declspec(dllimport) int twice(int);
export struct Box {
  int n;
  __declspec(dllimport) int add(int) const;
  static __declspec(dllimport) int shared;
};
""")
                self.invoke("", *flags, "--precompile", "api.cppm",
                            "--module-semantic-only", "-o", "api.cfmi")
                (self.path / "api.cppm").unlink()
                self.invoke("", *flags, "--emit-ir", "--module-file=api.cfmi",
                            "use.cpp", "-o", "use.cfir")
                module = json.loads((self.path / "use.cfir").read_text())
                imports = module["dll_imports"]
                self.assertEqual(len(imports), 4)
                self.assertIn("total", imports)
                self.assertIn("twice", imports)
                uses = [op["op"] for f in module["functions"] for op in f["code"]
                        if op.get("symbol") in imports]
                self.assertCountEqual(uses, ["addr", "addr", "call", "call"])
                for kind in ("functions", "objects"):
                    image = json.loads((self.path / "api.cfmi").read_text())
                    declaration = image["units"][0]["declarations"][kind][0]
                    self.assertTrue(declaration["dllimport"])
                    declaration["dllimport"] = "yes"
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_inline_dll(self):
            flags = ("--target=x86_64-windows-msvc", "-std=c++23")
            self.write("runtime.cppm", """
export module runtime;
export __declspec(dllimport) constexpr int plus(int x) { return x + 1; }
export struct __declspec(dllimport) Counter {
  static constexpr int factor = 7;
  static inline int count = 6;
  constexpr int scale(int x) const { return x * 7; }
};
""")
            self.write("use.cpp", """
import runtime;
static_assert(plus(41) == 42);
static_assert(Counter{}.scale(6) == 42);
static_assert(Counter::factor == 7);
const int *p = &Counter::factor;
int read() { return plus(Counter{}.scale(Counter::count)); }
""")
            self.invoke("", *flags, "--precompile", "runtime.cppm",
                        "--module-semantic-only", "-o", "runtime.cfmi")
            (self.path / "runtime.cppm").unlink()
            self.invoke("", *flags, "--emit-ir", "--module-file=runtime.cfmi",
                        "use.cpp", "-o", "use.cfir")
            ir = json.loads((self.path / "use.cfir").read_text())
            imports = ir["dll_imports"]
            self.assertEqual(len(imports), 4)
            for name in ("plus", "scale", "factor", "count"):
                self.assertTrue(any(name in symbol for symbol in imports), name)
            self.assertFalse(any(v["name"] in imports for k in ("data", "functions")
                                 for v in ir.get(k, [])))

        def test_semantic_c_link(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_c_link.cppm", "semantic-c-link.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_c_link.cppm",
                        "--module-semantic-only", "-o", "semantic_c_link.cfmi")
            saved = json.loads(
                (self.path / "semantic_c_link.cfmi").read_text())
            fns = {f["name"]: f for f in saved["units"][0]["declarations"]["functions"]}
            self.assertTrue(fns["c_add"].get("c_link"))
            self.assertTrue(fns["c_mul"].get("c_link"))
            objects = saved["units"][0]["declarations"]["objects"]
            self.assertTrue(next(v["c_link"] for v in objects if v["name"] == "c_count"))
            (self.path / "semantic_c_link.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_c_link.cfmi",
                        "semantic-c-link.cpp")
            self.fixture("semantic_c_link.cppm")
            self.invoke("", "-c", "semantic_c_link.cppm", "-o", "scl.o",
                        "--module-semantic-only", "--module-output=scl.cfmi")
            (self.path / "semantic_c_link.cppm").unlink()
            self.invoke("", "-O2", "--module-file=scl.cfmi",
                        "semantic-c-link.cpp", "scl.o", "-o", "scl-app")
            self.assertEqual(
                subprocess.run([self.path / "scl-app"], timeout=15).returncode,
                42)
            self.write("use.cpp", "import semantic_c_link;")
            def bad_flag(d):
                d["functions"][0]["c_link"] = "yes"
            def c_link_operator(d):
                d["functions"][0]["name"] = "operator+"
            def bad_object(d):
                d["objects"][0]["c_link"] = "yes"
            for corrupt in (bad_flag, c_link_operator, bad_object):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_fn_types(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_fn_types.cppm", "semantic-fn-types.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_fn_types.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_fn_types.cfmi")
            saved = json.loads(
                (self.path / "semantic_fn_types.cfmi").read_text())
            (self.path / "semantic_fn_types.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_fn_types.cfmi",
                        "semantic-fn-types.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("semantic_fn_types.cppm")
                self.invoke("", std_flag, "-c", "semantic_fn_types.cppm",
                            "-o", f"sfn_{tag}.o", "--module-semantic-only",
                            f"--module-output=sfn_{tag}.cfmi")
                (self.path / "semantic_fn_types.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=sfn_{tag}.cfmi",
                            "semantic-fn-types.cpp", f"sfn_{tag}.o", "-o",
                            f"sfn_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"sfn_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_fn_types;")
            def bad_ref(d):
                a = next(x for x in d["aliases"] if x["name"] == "BinOp")
                a["target"]["fn_ref"] = "bogus"
            def missing_result(d):
                a = next(x for x in d["aliases"] if x["name"] == "BinOp")
                del a["target"]["result"]
            def array_of_fn(d):
                a = next(x for x in d["aliases"] if x["name"] == "BinOp")
                a["target"]["layers"] = [
                    {"kind": "array", "const": False, "volatile": False,
                     "count": 2}
                ]
            for corrupt in (bad_ref, missing_result, array_of_fn):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_using(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_using.cppm", "semantic-using.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_using.cppm",
                        "--module-semantic-only", "-o", "semantic_using.cfmi")
            saved = json.loads(
                (self.path / "semantic_using.cfmi").read_text())
            (self.path / "semantic_using.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_using.cfmi",
                        "semantic-using.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("semantic_using.cppm")
                self.invoke("", std_flag, "-c", "semantic_using.cppm",
                            "-o", f"suse_{tag}.o", "--module-semantic-only",
                            f"--module-output=suse_{tag}.cfmi")
                (self.path / "semantic_using.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=suse_{tag}.cfmi",
                            "semantic-using.cpp", f"suse_{tag}.o", "-o",
                            f"suse_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"suse_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_using;")
            def bad_target(d):
                d["using_declarations"][0]["target"] = "detail::missing"
            def bad_kind(d):
                d["using_declarations"][0]["kind"] = "bogus"
            def bad_enum(d):
                d["using_enums"][0]["enum"] = "detail::missing"
            def bad_dir(d):
                d["using_directives"][0]["target"] = "missing"
            for corrupt in (bad_target, bad_kind, bad_enum, bad_dir):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_independent_field_reflections(self):
            flags = ("--target=vm", "-std=c++26")
            self.fixture("independent_data.cppm")
            self.fixture("reflect-independent-import.cpp")
            for file, options in (("replay.cfmi", ()),
                                  ("semantic.cfmi", ("--module-semantic-only",))):
                self.invoke("", *flags, "--precompile", *options,
                            "independent_data.cppm", "-o", file)
            (self.path / "independent_data.cppm").unlink()
            for file in ("replay.cfmi", "semantic.cfmi"):
                with self.subTest(image=file):
                    self.check_result(*flags, "--module-file=" + file,
                                      "reflect-independent-import.cpp")

        def test_reflect_semantic_special_members(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("reflect_special_members.cppm",
                         "reflect-semantic-special-members.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "reflect_special_members.cppm",
                        "--module-semantic-only", "-o",
                        "reflect_special_members.cfmi")
            (self.path / "reflect_special_members.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=reflect_special_members.cfmi",
                        "reflect-semantic-special-members.cpp")

        def test_semantic_template_aggregate_init(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("template_aggregate_init.cppm",
                         "semantic-template-aggregate-init.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "template_aggregate_init.cppm",
                        "--module-semantic-only", "-o",
                        "template_aggregate_init.cfmi")
            saved = json.loads(
                (self.path / "template_aggregate_init.cfmi").read_text())
            (self.path / "template_aggregate_init.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=template_aggregate_init.cfmi",
                        "semantic-template-aggregate-init.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("template_aggregate_init.cppm")
                self.invoke("", std_flag, "-c", "template_aggregate_init.cppm",
                            "-o", f"tai_{tag}.o", "--module-semantic-only",
                            f"--module-output=tai_{tag}.cfmi")
                (self.path / "template_aggregate_init.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=tai_{tag}.cfmi",
                            "semantic-template-aggregate-init.cpp",
                            f"tai_{tag}.o", "-o", f"tai_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"tai_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import template_aggregate_init;")
            def break_union(d):
                tpl = next(t for t in d["templates"] if t["name"] == "Pack")
                tpl["record"]["key"] = "union"
                tpl["record"]["fields"] = [
                    f for f in tpl["record"]["fields"] if f["name"] == "arr"
                ]
            def break_callee(d):
                tpl = next(t for t in d["templates"] if t["name"] == "Pack")
                arr = next(f for f in tpl["record"]["fields"]
                           if f["name"] == "arr")
                arr["initializer"]["expression"]["elements"][2]["callee"] = "missing"
            for corrupt in (break_union, break_callee):
                with self.subTest(fn=corrupt.__name__):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def check_template_imports(self, suffix):
            name = "semantic_template_" + suffix
            provider = name + ".cppm"
            client = "semantic-template-" + suffix + ".cpp"
            self.fixture(client)
            self.write("bridge.cppm", "export module bridge;\n"
                       f"export import {name};")
            self.write("through.cpp", (self.path / client).read_text().replace(
                f"import {name};", "import bridge;"))
            for std in ("-std=c++20", "-std=c++23", "-std=c++26"):
                with self.subTest(std=std):
                    self.fixture(provider)
                    self.invoke("", std, "--target=vm", "--precompile", provider,
                                "--module-semantic-only", "-o", "provider.cfmi")
                    (self.path / provider).unlink()
                    image = json.loads((self.path / "provider.cfmi").read_text())
                    self.check_result(std, "--target=vm",
                                      "--module-file=provider.cfmi", client)
                    if suffix == "lists" and std == "-std=c++26":
                        self.fixture("reflect-template-members.cpp")
                        self.check_result(std, "--target=vm", "--module-file=provider.cfmi",
                                          "reflect-template-members.cpp")
                    self.invoke("", std, "--target=vm", "--precompile",
                                "bridge.cppm", "--module-semantic-only",
                                "--module-file=provider.cfmi", "-o", "bridge.cfmi")
                    (self.path / "provider.cfmi").unlink()
                    self.check_result(std, "--target=vm",
                                      "--module-file=bridge.cfmi", "through.cpp")

                    self.fixture(provider)
                    self.invoke("", std, "-c", provider, "-o", "provider.o",
                                "--module-semantic-only", "--module-output=provider.cfmi")
                    (self.path / provider).unlink()
                    self.invoke("", std, "-O2", "--module-file=provider.cfmi",
                                client, "provider.o", "-o", "app")
                    self.assertEqual(subprocess.run(
                        [self.path / "app"], timeout=15).returncode, 42)

            return image

        def test_semantic_template_lists(self):
            self.check_template_imports("lists")

        def test_semantic_template_expansions(self):
            image = self.check_template_imports("expansions")
            unit = image["units"][0]
            self.assertNotIn("tokens", unit)
            functions = {t["name"]: t["function"]
                         for t in unit["declarations"]["templates"] if "function" in t}
            pair = functions["fields"]["parameters"][0]
            tag = functions["tags"]["parameters"][0]
            fold = functions["dot"]["return_expr"]["right"]
            spread = functions["products"]["return_expr"]["arguments"][1]
            mixed = functions["typed"]["return_expr"]["arguments"][0]
            self.assertEqual([a["index"] for a in pair["type"]["arguments"]], [0, 1])
            self.assertEqual(spread["kind"], "pack-expansion")
            self.assertEqual(fold["packs"], spread["packs"])
            self.assertEqual([p["pack"] for p in fold["packs"]], [0, 2])
            self.assertEqual(mixed["packs"], [{"method_pack": True, "pack": 0},
                                              {"pack": 1}])
            flags = ("--target=vm", "-std=c++26", "-fsyntax-only", "--module-file=exp.cfmi")
            self.write("exp.cfmi", json.dumps(image))
            for call in ("dot(1, 2)", "dot<int>(1, 2)",
                         "products(1, 2)", "products<int>(1, 2)"):
                with self.subTest(call=call):
                    self.write("import.cpp", "import semantic_template_expansions;\n"
                               f"int main() {{ return {call}; }}")
                    problem = self.diagnostic("E.template.pack", *flags, "import.cpp")
                    self.assertTrue(problem["location"]["file"].endswith(
                        "semantic_template_expansions.cppm"))
                    self.assertEqual(problem["notes"][0]["location"]["line"], 2)

            self.write("import.cpp", "import semantic_template_expansions;")
            for item, key, value in (
                (pair, "pack", False),
                (tag, "pack", False),
                (fold["packs"][0], "pack", 2),
                (fold["packs"][1], "method_pack", False),
                (spread, "packs", spread["packs"][:1]),
                (spread["pattern"]["right"], "index", 1),
                (mixed, "packs", list(reversed(mixed["packs"]))),
                (functions["products"], "return_expr", spread),
            ):
                with self.subTest(key=key, value=value):
                    old = item[key]
                    item[key] = value
                    self.write("exp.cfmi", json.dumps(image))
                    item[key] = old
                    self.diagnostic("E.module.image", *flags, "import.cpp")

        def test_semantic_template_packs(self):
            image = self.check_template_imports("packs")
            unit = image["units"][0]
            self.assertNotIn("tokens", unit)
            templates = {t["name"]: t for t in unit["declarations"]["templates"]}
            combine = templates["combine"]["function"]
            self.assertEqual([p.get("pack", False) for p in combine["parameters"]],
                             [True, False, True])
            result = combine["return_expr"]
            self.assertEqual(result["left"]["left"]["pack"], 0)
            self.assertEqual(result["right"]["pack"], 2)
            last = templates["endpoints"]["function"]["return_expr"]["right"]
            parameters = templates["with_weight"]["parameters"]
            self.write("import.cpp", "import semantic_template_packs;")
            for item, key, value in (
                (templates["Accumulator"]["parameters"][0], "pack", True),
                (parameters[0], "default_type", parameters[1]["default_type"]),
                (combine["parameters"][0], "pack", False),
                (result["right"]["pattern"], "index", 0),
                (result["left"]["right"], "index", 2),
                (last, "pack", 1),
                (last["index"]["left"], "index", 1),
            ):
                with self.subTest(key=key, value=value):
                    previous = item.get(key)
                    item[key] = value
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "--target=vm", "-std=c++26",
                                    "-fsyntax-only", "--module-file=bad.cfmi",
                                    "import.cpp")
                    if previous is None:
                        del item[key]
                    else:
                        item[key] = previous

        def test_semantic_template_lambdas(self):
            image = self.check_template_imports("lambdas")
            declarations = image["units"][0]["declarations"]
            cls = next(t["record"] for t in declarations["templates"]
                       if t["name"] == "Calculations")
            values = {m["name"]: m["value"] for m in cls["statics"]}
            generic = values["generic"]
            self.assertEqual(generic["kind"], "lambda")
            self.assertEqual(generic["parameters"][0]["type"]["index"], 1)
            self.assertTrue(values["direct"]["static"])
            self.assertEqual(values["sum"]["kind"], "invoke")
            self.write("import.cpp", "import semantic_template_lambdas;")
            for row, key, value in (
                (generic, "template_parameters", []),
                (generic["parameters"][0]["type"], "index", 2),
                (values["captured"], "static", True),
                (values["captured"]["captures"][0], "initialized", False),
                (values["direct"], "mutable", True),
                (values["fixed"], "host", "pointer"),
                (values["fixed"], "deduced_result", "auto"),
                (values["sum"], "target", {}),
            ):
                with self.subTest(key=key, value=value):
                    previous = row.get(key)
                    row[key] = value
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "--target=vm", "-std=c++26",
                                    "-fsyntax-only", "--module-file=bad.cfmi", "import.cpp")
                    if previous is None:
                        del row[key]
                    else:
                        row[key] = previous

        def test_semantic_template_list_image(self):
            flags = ("--target=vm", "-std=c++23")
            self.fixture("semantic_template_lists.cppm")
            self.invoke("", *flags, "--precompile", "semantic_template_lists.cppm",
                        "--module-semantic-only", "-o", "lists.cfmi")
            (self.path / "semantic_template_lists.cppm").unlink()
            original = json.loads((self.path / "lists.cfmi").read_text())
            self.write("use.cpp", "import semantic_template_lists;")

            def initializer(image, name):
                declarations = image["units"][0]["declarations"]
                batch = next(t for t in declarations["templates"]
                             if t["name"] == "Batch")
                field = next(f for f in batch["record"]["fields"]
                             if f["name"] == name)
                return field["initializer"]["expression"]

            point = initializer(original, "point")
            self.assertEqual(point["kind"], "designated-init")
            self.assertEqual(point["elements"][0]["name"], "y")
            image = copy.deepcopy(original)
            templates = image["units"][0]["declarations"]["templates"]
            derived = next(t for t in templates if t["name"] == "Extended")
            self.assertTrue(derived["record"]["member_usings"][0].pop("constructor"))
            self.write("bad.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")
            for desc, corrupt in (
                    ("empty", lambda e: e.clear()),
                    ("missing name", lambda e: e[0].pop("name")),
                    ("qualified name", lambda e: e[0].update(name="Point::y")),
                    ("keyword", lambda e: e[0].update(name="return")),
                    ("missing location", lambda e: e[0].pop("location")),
                    ("bad binding", lambda e: e[0]["value"].update(name="missing")),
                    ("direct scalar", lambda e: e[0]["value"].update(direct=True)),
                    ("missing value", lambda e: e[0].pop("value")),
                    ("direct positional", lambda e: e[0].update(direct=True))):
                with self.subTest(desc=desc):
                    image = copy.deepcopy(original)
                    name = "rows" if desc == "direct positional" else "point"
                    corrupt(initializer(image, name)["elements"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_placeholders(self):
            image = self.check_template_imports("placeholders")
            client = "semantic-template-placeholders.cpp"
            flags = ("--target=vm", "-std=c++26")
            templates = {row["name"]: row
                         for row in image["units"][0]["declarations"]["templates"]}
            members = {m["name"]: m for m in templates["Pointers"]["record"]["statics"]}
            self.assertTrue(members["value"]["shared_auto"])
            self.assertTrue(members["first"]["type"]["const"])
            self.assertTrue(members["last"]["type"]["layers"][0]["const"])
            self.assertEqual(members["alias"]["type"]["kind"], "decltype(auto)")
            self.assertTrue(members["size"]["deduced"])
            pointer = templates["ptr"]["variable"]["type"]
            for item, key, value in (
                (members["first"], "deduced", True),
                (members["value"]["type"], "const", False),
                (members["alias"]["type"], "layers", pointer["layers"]),
                (pointer["layers"][0], "kind", "array"),
                (pointer, "members", ["bad"]),
            ):
                with self.subTest(key=key, value=value):
                    previous = item.get(key)
                    item[key] = value
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", client)
                    if previous is None:
                        del item[key]
                    else:
                        item[key] = previous

        def test_semantic_shared_auto(self):
            flags = ("--target=vm", "-std=c++23")
            declaration = """template<class T, int N> struct Group {
  static constexpr auto a = T(N), b{N + 2};
  static constexpr auto c = 1L;
};"""
            self.write("group.cppm", "export module group;\nexport " + declaration)
            self.invoke("", *flags, "--precompile", "group.cppm",
                        "--module-semantic-only", "-o", "group.cfmi")
            (self.path / "group.cppm").unlink()
            for prefix, options in ((declaration, ()),
                                    ("import group;", ("--module-file=group.cfmi",))):
                with self.subTest(imported=bool(options)):
                    self.write("use.cpp", prefix + "\nint main() { return Group<int, 40>::b; }")
                    self.check_result(*flags, *options, "use.cpp")
                    self.write("use.cpp", prefix + "\nint n = Group<long, 40>::a;")
                    self.diagnostic("E.deduction.declaration", *flags, *options,
                                    "-fsyntax-only", "use.cpp")

            image = json.loads((self.path / "group.cfmi").read_text())
            group = image["units"][0]["declarations"]["templates"][0]
            a, b, c = group["record"]["statics"]
            self.assertTrue(b["shared_auto"])
            self.assertNotIn("shared_auto", c)
            a["shared_auto"] = True
            self.write("bad.cfmi", json.dumps(image))
            self.write("use.cpp", "import group;")
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_template_list_diagnostics(self):
            flags = ("--target=vm", "-std=c++23")
            self.write("lists.cppm", """export module lists;
export struct Tiny { unsigned char x; int y; };
export template<int N> constexpr Tiny value = {.x=N};
export template<int N> constexpr Tiny create() { return {.x=N}; }
export template<int N> constexpr int read(Tiny t={.x=N}) { return t.x; }
export template<int N> struct Field { Tiny t{.x=N}; };
export template<int N> struct Ctor { Tiny t; constexpr Ctor():t{.x=N} {} constexpr Ctor(int):t{.x=42} {} };
export template<class T> constexpr int local(int n) { T t{.x=n}; return t.x; }
export template<class T> constexpr T unknown() { return {.z=0}; }
export template<class T> constexpr T repeated() { return {.y=2, .y=3}; }
export template<class T> constexpr T order() { return {.y=2, .x=1}; }
export template<int N> struct Deferred {
  static constexpr Tiny table[1] = {{.x=N}};
  Tiny get(Tiny t = {.x=N}) { return t; }
};
export struct Number { int n; constexpr explicit Number(int v): n(v) {} };
export struct Named { Number number; };
export template<int N> constexpr Named direct() { return {.number{N}}; }
export template<int N> constexpr Named copied() { return {.number = {N}}; }
export template<int N> struct Explicit { Number x = {N}; };
export template<int N> constexpr Number wrapped() { return {N}; }
""")
            self.invoke("", *flags, "--precompile", "lists.cppm",
                        "--module-semantic-only", "-o", "lists.cfmi")
            (self.path / "lists.cppm").unlink()
            imported = (*flags, "--module-file=lists.cfmi", "use.cpp")

            def use(expr):
                self.write("use.cpp", "import lists; int main() { return " + expr + "; }")

            for expr in ("read<300>(Tiny{42,0})", "Ctor<300>{0}.t.x", "direct<42>().number.n",
                         "Field<300>{.t={.x=42}}.t.x", "Deferred<300>{}.get(Tiny{42,0}).x"):
                with self.subTest(expr=expr):
                    use(expr)
                    self.check_result(*imported)
            for expr in ("value<300>.x", "create<300>().x", "read<300>()",
                         "Deferred<300>::table[0].x", "Deferred<300>{}.get().x",
                         "Field<300>{}.t.x", "Ctor<300>{}.t.x", "local<Tiny>(42)"):
                with self.subTest(expr=expr):
                    use(expr)
                    self.diagnostic("E.init.narrowing", "-fsyntax-only", *imported)
            for expr in ("copied<42>().number.n", "Explicit<42>{}.x.n", "wrapped<42>().n"):
                with self.subTest(expr=expr):
                    use(expr)
                    self.diagnostic("E.init.explicit", "-fsyntax-only", *imported)
            for name, line in (("unknown", 9), ("repeated", 10), ("order", 11)):
                with self.subTest(name=name):
                    use(f"{name}<Tiny>().y")
                    error = self.diagnostic("E.init.designator", "-fsyntax-only", *imported)
                    self.assertEqual(error["location"]["file"], "lists.cppm")
                    self.assertEqual(error["location"]["line"], line)

        def test_semantic_default_args(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_default_args.cppm",
                         "semantic-default-args.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "semantic_default_args.cppm", "--module-semantic-only",
                        "-o", "semantic_default_args.cfmi")
            saved = json.loads(
                (self.path / "semantic_default_args.cfmi").read_text())
            (self.path / "semantic_default_args.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_default_args.cfmi",
                        "semantic-default-args.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("semantic_default_args.cppm")
                self.invoke("", std_flag, "-c", "semantic_default_args.cppm",
                            "-o", f"defargs_{tag}.o", "--module-semantic-only",
                            f"--module-output=defargs_{tag}.cfmi")
                (self.path / "semantic_default_args.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=defargs_{tag}.cfmi",
                            "semantic-default-args.cpp", f"defargs_{tag}.o",
                            "-o", f"defargs_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"defargs_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_default_args;")
            for corrupt in (
                    lambda d: next(
                        f for f in d["functions"]
                        if f["name"] == "add_defaults")["parameters"][2].pop(
                            "default_expression"),
                    lambda d: next(
                        f for f in d["functions"]
                        if f["name"] == "add_defaults")["parameters"][3][
                            "default_expression"].update(callee="missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_namespaces(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("semantic_namespaces.cppm", "semantic-namespaces.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "semantic_namespaces.cppm",
                        "--module-semantic-only", "-o",
                        "semantic_namespaces.cfmi")
            saved = json.loads(
                (self.path / "semantic_namespaces.cfmi").read_text())
            (self.path / "semantic_namespaces.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=semantic_namespaces.cfmi",
                        "semantic-namespaces.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("semantic_namespaces.cppm")
                self.invoke("", std_flag, "-c", "semantic_namespaces.cppm",
                            "-o", f"ns_{tag}.o", "--module-semantic-only",
                            f"--module-output=ns_{tag}.cfmi")
                (self.path / "semantic_namespaces.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=ns_{tag}.cfmi",
                            "semantic-namespaces.cpp", f"ns_{tag}.o", "-o",
                            f"ns_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"ns_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import semantic_namespaces;")
            for corrupt in (
                    lambda d: d["namespace_aliases"][0].update(
                        target="missing"),
                    lambda d: d["namespace_aliases"][0].update(name="api")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_structural_nonagg(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("structural_nonagg_templates.cppm",
                         "semantic-structural-nonagg.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "structural_nonagg_templates.cppm",
                        "--module-semantic-only", "-o",
                        "structural_nonagg_templates.cfmi")
            saved = json.loads(
                (self.path / "structural_nonagg_templates.cfmi").read_text())
            (self.path / "structural_nonagg_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=structural_nonagg_templates.cfmi",
                        "semantic-structural-nonagg.cpp")
            for std_flag in ("-std=c++20", "-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("structural_nonagg_templates.cppm")
                self.invoke("", std_flag, "-c",
                            "structural_nonagg_templates.cppm", "-o",
                            f"nonagg_{tag}.o", "--module-semantic-only",
                            f"--module-output=nonagg_{tag}.cfmi")
                (self.path / "structural_nonagg_templates.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=nonagg_{tag}.cfmi",
                            "semantic-structural-nonagg.cpp",
                            f"nonagg_{tag}.o", "-o", f"nonagg_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"nonagg_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import structural_nonagg_templates;")
            for corrupt in (
                    lambda d: next(
                        r for r in d["records"]
                        if r["name"] == "NonAgg")["bases"][0]["type"].update(
                            base="Missing"),
                    lambda d: next(
                        m for m in next(
                            r for r in d["records"]
                            if r["name"] == "NonAgg")["methods"]
                        if m["name"] == "NonAgg")["initializers"][0].update(
                            target="missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_structural_union_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("structural_union_templates.cppm",
                         "semantic-structural-union-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile",
                        "structural_union_templates.cppm",
                        "--module-semantic-only", "-o",
                        "structural_union_templates.cfmi")
            saved = json.loads(
                (self.path / "structural_union_templates.cfmi").read_text())
            (self.path / "structural_union_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=structural_union_templates.cfmi",
                        "semantic-structural-union-templates.cpp")
            for std_flag in ("-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("structural_union_templates.cppm")
                self.invoke("", std_flag, "-c",
                            "structural_union_templates.cppm", "-o",
                            f"union_{tag}.o", "--module-semantic-only",
                            f"--module-output=union_{tag}.cfmi")
                (self.path / "structural_union_templates.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=union_{tag}.cfmi",
                            "semantic-structural-union-templates.cpp",
                            f"union_{tag}.o", "-o", f"union_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"union_{tag}-app"],
                                   timeout=15).returncode, 42)
            self.write("use.cpp", "import structural_union_templates;")
            for corrupt in (
                    lambda d: next(
                        a for a in d["aliases"] if a["name"] == "IntTag")[
                            "target"]["arguments"][0]["active"][0].update(
                                index=99),
                    lambda d: next(
                        a for a in d["aliases"] if a["name"] == "ZeroDblTag")[
                            "target"]["arguments"][0]["active"][0].update(
                                type="Missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_structural_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("structural_templates.cppm",
                         "semantic-structural-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "structural_templates.cppm",
                        "--module-semantic-only", "-o",
                        "structural_templates.cfmi")
            saved = json.loads(
                (self.path / "structural_templates.cfmi").read_text())
            (self.path / "structural_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=structural_templates.cfmi",
                        "semantic-structural-templates.cpp")
            for std_flag in ("-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("structural_templates.cppm")
                self.invoke("", std_flag, "-c", "structural_templates.cppm",
                            "-o", f"structural_{tag}.o",
                            "--module-semantic-only",
                            f"--module-output=structural_{tag}.cfmi")
                (self.path / "structural_templates.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=structural_{tag}.cfmi",
                            "semantic-structural-templates.cpp",
                            f"structural_{tag}.o", "-o",
                            f"structural_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"structural_{tag}-app"],
                                   timeout=15).returncode, 42)
            # Reject corrupted bytes and unknown address target in JSON.
            self.write("use.cpp", "import structural_templates;")
            for corrupt in (
                    lambda d: next(
                        a for a in d["aliases"] if a["name"] == "BoundBox")[
                            "target"]["arguments"][0].update(bytes="00"),
                    lambda d: next(
                        a for a in d["aliases"] if a["name"] == "BoundPtrBox")[
                            "target"]["arguments"][0]["addresses"][0].update(
                                name="missing")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_ptr_ref_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("ptr_ref_templates.cppm", "semantic-ptr-ref-templates.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "ptr_ref_templates.cppm",
                        "--module-semantic-only", "-o", "ptr_ref_templates.cfmi")
            saved = json.loads((self.path / "ptr_ref_templates.cfmi").read_text())
            (self.path / "ptr_ref_templates.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=ptr_ref_templates.cfmi",
                        "semantic-ptr-ref-templates.cpp")
            # Native C++23 and C++26 build & execute with sources deleted.
            for std_flag in ("-std=c++23", "-std=c++26"):
                tag = std_flag.replace("-std=", "")
                self.fixture("ptr_ref_templates.cppm")
                self.invoke("", std_flag, "-c", "ptr_ref_templates.cppm", "-o",
                            f"ptr_ref_{tag}.o", "--module-semantic-only",
                            f"--module-output=ptr_ref_{tag}.cfmi")
                (self.path / "ptr_ref_templates.cppm").unlink()
                self.invoke("", std_flag, "-O2",
                            f"--module-file=ptr_ref_{tag}.cfmi",
                            "semantic-ptr-ref-templates.cpp", f"ptr_ref_{tag}.o",
                            "-o", f"ptr_ref_{tag}-app")
                self.assertEqual(
                    subprocess.run([self.path / f"ptr_ref_{tag}-app"], timeout=15).returncode,
                    42)
            # Reject corrupted target object and null offset in JSON.
            self.write("use.cpp", "import ptr_ref_templates;")
            for corrupt in (
                    lambda d: next(a for a in d["aliases"] if a["name"] == "BoundPtr")[
                        "target"]["arguments"][0].update(target="missing"),
                    lambda d: next(a for a in d["aliases"] if a["name"] == "BoundRef")[
                        "target"]["arguments"][0].update(offset=999)):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_self_defaults(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("self_defaults.cppm", "semantic-self-defaults.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "self_defaults.cppm",
                        "--module-semantic-only", "-o", "self_defaults.cfmi")
            saved = json.loads((self.path / "self_defaults.cfmi").read_text())
            (self.path / "self_defaults.cppm").unlink()
            self.check_result(*flags, "--module-file=self_defaults.cfmi",
                              "semantic-self-defaults.cpp")
            # Native build & execute with sources deleted.
            self.fixture("self_defaults.cppm")
            self.invoke("", "-std=c++23", "-c", "self_defaults.cppm", "-o",
                        "self_defaults.o", "--module-semantic-only",
                        "--module-output=self_defaults-nat.cfmi")
            (self.path / "self_defaults.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2",
                        "--module-file=self_defaults-nat.cfmi",
                        "semantic-self-defaults.cpp", "self_defaults.o",
                        "-o", "self_defaults-app")
            self.assertEqual(subprocess.run([self.path / "self_defaults-app"], timeout=15).returncode, 42)
            # Corrupt forward-field reference in Seq and TSeq.
            self.write("use.cpp", "import self_defaults;")
            for corrupt in (
                    lambda d: next(r for r in d["records"] if r["name"] == "Seq")[
                        "fields"][1]["expression"]["left"].update(name="c"),
                    lambda d: next(t for t in d["templates"] if t["name"] == "TSeq")[
                        "record"]["fields"][1]["initializer"]["expression"]["left"].update(name="z")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_nonintegral_templates(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("nonintegral.cppm", "class-template-nonintegral.cpp",
                         "reflect-nonintegral-template.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "nonintegral.cppm",
                        "--module-semantic-only", "-o", "nonintegral.cfmi")
            saved = json.loads((self.path / "nonintegral.cfmi").read_text())
            (self.path / "nonintegral.cppm").unlink()
            self.check_result(*flags, "--module-file=nonintegral.cfmi",
                              "class-template-nonintegral.cpp")
            self.check_result(*flags, "--module-file=nonintegral.cfmi",
                              "reflect-nonintegral-template.cpp")
            # Native build & execute with sources deleted.
            self.fixture("nonintegral.cppm")
            self.invoke("", "-std=c++23", "-c", "nonintegral.cppm", "-o",
                        "nonintegral.o", "--module-semantic-only",
                        "--module-output=nonintegral-nat.cfmi")
            (self.path / "nonintegral.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2",
                        "--module-file=nonintegral-nat.cfmi",
                        "class-template-nonintegral.cpp", "nonintegral.o",
                        "-o", "nonintegral-app")
            self.assertEqual(subprocess.run([self.path / "nonintegral-app"], timeout=15).returncode, 42)
            # Corrupt non-integral argument cases.
            self.write("use.cpp", "import nonintegral;")
            for corrupt in (
                    lambda d: next(a for a in d["aliases"] if a["name"] == "PosZero")[
                        "target"]["arguments"][0].update(bits="zz"),
                    lambda d: next(a for a in d["aliases"] if a["name"] == "DefaultNull")[
                        "target"]["arguments"][0].update(value="1"),
                    lambda d: next(t for t in d["templates"] if t["name"] == "Badge")[
                        "parameters"][0].update(value_type="MissingEnum")):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_enums(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("enums.cppm", "semantic-enums.cpp",
                         "reflect-semantic-enums.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "enums.cppm",
                        "--module-semantic-only", "-o", "enums.cfmi")
            saved = json.loads((self.path / "enums.cfmi").read_text())
            (self.path / "enums.cppm").unlink()
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=enums.cfmi", "semantic-enums.cpp")
            self.invoke("", *flags, "-fsyntax-only",
                        "--module-file=enums.cfmi",
                        "reflect-semantic-enums.cpp")
            # Native build & execute with sources deleted.
            self.fixture("enums.cppm")
            self.invoke("", "-std=c++23", "-c", "enums.cppm", "-o", "enums.o",
                        "--module-semantic-only",
                        "--module-output=enums-nat.cfmi")
            (self.path / "enums.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2",
                        "--module-file=enums-nat.cfmi", "semantic-enums.cpp",
                        "enums.o", "-o", "enums-app")
            self.assertEqual(subprocess.run([self.path / "enums-app"], timeout=15).returncode, 42)
            # C++26 native build & execute with reflection assertions & sources deleted.
            self.fixture("enums.cppm")
            self.invoke("", "-std=c++26", "-c", "enums.cppm", "-o", "enums26.o",
                        "--module-semantic-only",
                        "--module-output=enums26-nat.cfmi")
            (self.path / "enums.cppm").unlink()
            self.invoke("", "-std=c++26", "-O2",
                        "--module-file=enums26-nat.cfmi",
                        "reflect-semantic-enums.cpp", "enums26.o", "-o",
                        "enums26-app")
            self.assertEqual(subprocess.run([self.path / "enums26-app"], timeout=15).returncode, 42)
            # Corrupt enum JSON cases.
            self.write("use.cpp", "import enums;")
            for corrupt in (
                    lambda d: next(e for e in d["enums"] if e["name"] == "Code").update(
                        fixed_base=False),
                    lambda d: next(e for e in d["enums"] if e["name"] == "Color")[
                        "enumerators"][0].update(value="999"),
                    lambda d: next(e for e in d["enums"] if e["name"] == "Mode")[
                        "enumerators"].append({"name": "Fast", "location": {"file": "enums.cppm", "line": 4, "column": 1}, "value": "1"})):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_member_defaults(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("defaults.cppm", "member-defaults.cpp",
                         "reflect-member-defaults.cpp"):
                self.fixture(name)
            self.invoke("", *flags, "--precompile", "defaults.cppm",
                        "--module-semantic-only", "-o", "defaults.cfmi")
            saved = json.loads((self.path / "defaults.cfmi").read_text())
            (self.path / "defaults.cppm").unlink()
            self.check_result(*flags, "--module-file=defaults.cfmi",
                              "member-defaults.cpp")
            self.check_result(*flags, "--module-file=defaults.cfmi",
                              "reflect-member-defaults.cpp")
            # Native build & execute with sources deleted.
            self.fixture("defaults.cppm")
            self.invoke("", "-std=c++23", "-c", "defaults.cppm", "-o",
                        "defaults.o", "--module-semantic-only",
                        "--module-output=defaults-nat.cfmi")
            (self.path / "defaults.cppm").unlink()
            self.invoke("", "-std=c++23", "-O2",
                        "--module-file=defaults-nat.cfmi",
                        "member-defaults.cpp", "defaults.o", "-o", "defaults-app")
            self.assertEqual(subprocess.run([self.path / "defaults-app"], timeout=15).returncode, 42)
            # Corrupt initializer cases.
            self.write("use.cpp", "import defaults;")
            for corrupt in (
                    lambda d: next(r for r in d["records"] if r["name"] == "cfg::Choice")[
                        "fields"][1].update(initializer="0000000000000000"),
                    lambda d: next(r for r in d["records"] if r["name"] == "cfg::Config")[
                        "fields"][0].update(initializer="01"),
                    lambda d: next(t for t in d["templates"] if t["name"] == "cfg::Slot")[
                        "record"]["fields"][0].update(
                            initializer={"location": {"file": "defaults.cppm", "line": 28, "column": 3},
                                         "brace": True, "value_init": True}),
                    lambda d: next(t for t in d["templates"] if t["name"] == "cfg::Cell")[
                        "record"]["fields"][1]["initializer"]["expression"]["left"].update(
                            index=5)):
                with self.subTest(line=corrupt.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    corrupt(image["units"][0]["declarations"])
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_arrays(self):
            self.write("layout.cppm", """export module layout;
export struct ZItem { int n; };
export using Table = const ZItem[2][3];
export struct ABox {
  ZItem cells[2][3];
  ABox *neighbors[2];
};
export using Unknown = const ZItem[];
export int get(Table &t) {return t[1][2].n;}
export int sum(const int values[][2]) {return values[0][0]+values[1][1];}""")
            self.write("use.cpp", """import layout;
static_assert(sizeof(Table)==6*sizeof(ZItem));
static_assert(sizeof(ABox)==6*sizeof(ZItem)+2*sizeof(ABox*));
int main() {
  ABox b{};
  b.neighbors[0] = &b;
  b.neighbors[0]->cells[1][2].n = 30;
  int values[2][2] = {{4, 0}, {0, 8}};
  return get(b.cells) + sum(values);
}""")
            for year in (20, 23, 26):
                flags = (f"-std=c++{year}",)
                self.invoke("", *flags, "-c", "layout.cppm", "-o", "layout.o",
                            "--module-semantic-only", "--module-output=layout.cfmi")
                self.invoke("", *flags, "use.cpp", "layout.o", "--module-file=layout.cfmi",
                            "-o", "app")
                self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            (self.path / "layout.cppm").unlink()
            self.write("bad.cpp", "import layout;\nvoid set(Table &t){t[0][0].n = 3;}")
            self.invoke("", *flags, "-fsyntax-only", "bad.cpp", "--module-file=layout.cfmi", ok=False)
            self.write("bad.cpp", "import layout;\nint n = sizeof(Unknown);")
            self.invoke("", *flags, "-fsyntax-only", "bad.cpp", "--module-file=layout.cfmi", ok=False)
            saved = json.loads((self.path / "layout.cfmi").read_text())
            declarations = saved["units"][0]["declarations"]
            record = next(r for r in declarations["records"] if r["name"] == "ABox")
            cells, links = (f["type"] for f in record["fields"])
            self.assertEqual([l["count"] for l in cells["layers"]], [3, 2])
            self.assertEqual([l["kind"] for l in links["layers"]], ["pointer", "array"])
            for change in ({"count": -1}, {"count": 0}, {"count": 2147483647},
                           {"count": 4}, {"const": True}, {"kind": "pointer"}):
                with self.subTest(change=change):
                    layer = cells["layers"][0]
                    old = layer.copy()
                    layer.update(change)
                    self.write("bad.cfmi", json.dumps(saved))
                    cells["layers"][0] = old
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_records(self):
            self.write("shape.cppm", """export module shape;
export struct ZRow;
export struct Link { ZRow *row; Link *next; };
export struct alignas(16) ZRow {
  unsigned tag : 4;
  unsigned : 0;
  int n;
};
export struct ABox { Link head; ZRow item; };
export union Word { int lo; long hi; };
export class View { public: const ABox &box; };
export using Alias = ZRow;
export int operator+(ZRow a, ZRow b){return a.n + b.tag;}
export int total(View view) {
  return view.box.head.row->n + view.box.item.tag;
}
""")
            self.write("use.cpp", """import shape;
static_assert(alignof(Alias) == 16 && sizeof(ZRow) == 16);
static_assert(sizeof(ABox) == 32 && sizeof(Word) == sizeof(long));
int main(){
  Alias row{1, 40};
  ABox b{{&row, nullptr}, {2, 21}};
  View v{b};
  return total(v) == row + b.item ? total(v) : 0;
}""")
            for year in (20, 23, 26):
                flags = (f"-std=c++{year}",)
                self.invoke("", *flags, "-c", "shape.cppm", "-o", "shape.o",
                            "--module-output=shape.cfmi", "--module-semantic-only")
                saved = json.loads((self.path / "shape.cfmi").read_text())
                unit, = saved["units"]
                self.assertNotIn("tokens", unit)
                records = {r["name"]: r for r in unit["declarations"]["records"]}
                self.assertEqual(records["Word"]["key"], "union")
                self.assertEqual(records["View"]["key"], "class")
                tag, empty, data = records["ZRow"]["fields"]
                self.assertEqual([tag["width"], empty["width"], data["width"]], [4, 0, -1])
                self.invoke("", *flags, "use.cpp", "--module-file=shape.cfmi", "shape.o",
                            "-o", "app")
                self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            (self.path / "shape.cppm").unlink()
            for change in (
                    lambda r: r["Link"]["fields"][0]["type"].update(base="Missing"),
                    lambda r: r["ABox"]["fields"][0]["type"].update(base="ABox"),
                    lambda r: r["Link"]["fields"][1]["type"].update(layers=[]),
                    lambda r: r["View"].update(key="union"),
                    lambda r: r["ZRow"]["fields"][2].update(name="tag"),
                    lambda r: r["ZRow"]["fields"][2].update(alignment=1),
                    lambda r: r["ZRow"]["fields"][1].update(width=-1),
                    lambda r: r["ZRow"].update(alignment=3),
                    lambda r: r["ZRow"].update(alignment=2),
                    lambda r: r["ZRow"].update(final=True),
                    lambda r: r["ZRow"]["fields"][2].update(mutable=True),
                    lambda r: r["ZRow"].update(complete=False),
                    lambda r: r["ZRow"]["fields"][0].update(width=2)):
                with self.subTest(line=change.__code__.co_firstlineno):
                    image = copy.deepcopy(saved)
                    change({r["name"]: r for r in image["units"][0]["declarations"]["records"]})
                    self.write("bad.cfmi", json.dumps(image))
                    self.diagnostic("E.module.image", "-std=c++26", "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")

        def test_semantic_injected_specialization(self):
            self.check_semantic_program("injected_slot", "reflect-injected-specialization",
                                        (26,), bridge="injected_slot_bridge")
            saved = json.loads((self.path / "bridge.cfmi").read_text())
            provider = next(u for u in saved["units"] if u["name"] == "injected_slot")
            spec, = provider["declarations"]["specializations"]
            self.assertEqual(spec["primary"], "Slot")
            self.assertEqual([f["name"] for f in spec["body"]["fields"]], ["key", "value"])
            for item in [spec, *spec["body"]["fields"]]:
                self.assertEqual(Path(item["location"]["file"]).name, "injected_slot.cppm")

        def test_semantic_generated_record(self):
            flags = ("-std=c++26",)
            self.write("make.cppm", """module;
#include <meta>
export module generated_row;
export struct Row;
consteval {
  std::meta::define_aggregate(^^Row, {
    std::meta::data_member_spec(^^int, {.name = "key"}),
    std::meta::data_member_spec(^^int, {.name = "value"})
  });
}
export template<class T = Row> using RowPtr = T *;
export template<class T, int N> using Rows = T[N];
export int delta(Row r) {return r.key - r.value;}
""")
            self.write("box.cppm", """export module box;
export import generated_row;
export struct Box { Row row; };
export template<class T, class U = RowPtr<T>> using Path = U;
export template<class T = Row, int N = 1> using Pairs = Rows<T, N * 2>;
export int read(const Box &b){return delta(b.row);}""")
            self.write("bridge.cppm", """export module bridge;
export import box;
export template<class T> constexpr int sum(T x){return x.key + x.value;}""")
            self.write("use.cpp", """#include <meta>
import bridge;
using namespace std::meta;
constexpr auto members = std::define_static_array(
    nonstatic_data_members_of(^^Row, access_context::current()));
static_assert(members.size() == 2);
static_assert(identifier_of(members[0]) == "key");
static_assert(parent_of(members[1]) == ^^Row);
static_assert(sum(Row{1, 41}) == 42);
constexpr auto path = substitute(^^Path, {^^Row});
static_assert(template_of(path) == ^^Path);
static_assert(template_arguments_of(path)[1] == ^^Row *);
static_assert(dealias(path) == dealias(^^RowPtr<>));
static_assert(!can_substitute(^^Pairs, {^^Row, reflect_constant(0)}));
constexpr auto pair_type = substitute(^^Pairs, {});
static_assert(template_arguments_of(pair_type)[0] == ^^Row);
static_assert(template_arguments_of(pair_type)[1] == reflect_constant(1));
static_assert(sizeof(typename [:pair_type:]) == 2*sizeof(Row));
int main(){
  Box b{{21, 19}};
  return read(b) + sum(b.row);
}""")
            for name, source in (("generated_row", "make"), ("box", "box")):
                self.invoke("", *flags, "-c", source + ".cppm", "-o", source + ".o",
                            "--module-path=.", "--module-output=" + name + ".cfmi",
                            "--module-semantic-only")
                (self.path / (source + ".cppm")).unlink()
            saved = (self.path / "box.cfmi").read_text()
            self.assertNotIn("define_aggregate", saved)
            self.assertNotIn('"tokens"', saved)
            self.assertNotIn('"files"', saved)
            (self.path / "generated_row.cfmi").unlink()
            self.invoke("", *flags, "--precompile", "--module-path=.", "--module-import-only",
                        "bridge.cppm", "-o", "bridge.cfmi")
            (self.path / "box.cfmi").unlink()
            (self.path / "bridge.cppm").unlink()
            self.invoke("", *flags, "-O2", "use.cpp", "--module-file=bridge.cfmi", "box.o",
                        "make.o", "-o", "app")
            self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)

        def test_semantic_target_layout(self):
            self.write("shape.cppm", """export module shape;
export struct Opaque;
export namespace wire {
  struct Word final { mutable long first; long last; };
  struct Message { Word data; Opaque *hidden; };
}""")
            self.write("use.cpp", """import shape;
static_assert(sizeof(wire::Word) == 2 * sizeof(long));
static_assert(alignof(wire::Word) == alignof(long));
static_assert(sizeof(wire::Message) == 2 * sizeof(long) + sizeof(void*));
int set(const wire::Message &m) {return m.data.first = 42;}""")
            self.write("bad.cpp", "import shape;\nint n = sizeof(Opaque);")
            for target in self.invoke("", "--list-targets").splitlines():
                with self.subTest(target=target):
                    flags = ("--target=" + target, "-std=c++23")
                    self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                "shape.cppm", "-o", "shape.cfmi")
                    read = (*flags, "--module-file=shape.cfmi", "-fsyntax-only")
                    self.invoke("", *read, "use.cpp")
                    self.invoke("", *read, "bad.cpp", ok=False)

        def test_semantic_interface(self):
            source = """export module api.math;
int helper(int x){return x*2;}
export namespace calc::math {
  int twice(int n) noexcept {return helper(n);}
  long twice(long n){return n;}
  int &answer(int &x){return x;}
  int extra(const int *volatile *p, int &&delta);
}
"""
            self.write("calc.cppm", source)
            flags = ("--module-semantic-only",)
            saved = self.invoke("", "--precompile", *flags, "calc.cppm")
            image = json.loads(saved)
            self.assertEqual(image["format"], "cfcpp.semantic/1")
            unit, = image["units"]
            self.assertNotIn("tokens", unit)
            self.assertNotIn("files", unit)
            api = unit["declarations"]
            self.assertEqual(api["format"], "cfcpp.declarations/1")
            names = [f["name"] for f in api["functions"]]
            self.assertEqual(names.count("calc::math::twice"), 2)
            self.assertIn("helper", names)
            self.assertNotIn("helper", [e["name"] for e in image["exports"]])
            self.write("calc.cppm", source.replace("x*2", "x+x"))
            self.invoke("", "-c", *flags, "calc.cppm", "--module-output=api.math.cfmi",
                        "-o", "calc.o")
            self.assertEqual((self.path / "api.math.cfmi").read_text(), saved)
            (self.path / "calc.cppm").unlink()
            self.write("extra.cppu", """module api.math;
int calc::math::extra(const int *volatile *p, int &&delta){
  return helper(**p) + delta;
}""")
            self.write("use.cpp", """import api.math;
using namespace calc::math;
static_assert(noexcept(twice(1)));
static_assert(!noexcept(twice(1L)));
int main(){
  int x = 8;
  const int *p = &x;
  answer(x) += twice(1L);
  return twice(x) + extra(&p, 6);
}""")
            for path in ("extra.cppu", "use.cpp"):
                self.invoke("", "-O2", "-c", path, "--module-path=.", "-o", path + ".o")
            self.invoke("", "calc.o", "use.cpp.o", "extra.cppu.o", "-o", "test")
            p = subprocess.run([self.path / "test"], capture_output=True, timeout=15)
            self.assertEqual((p.returncode, p.stdout, p.stderr), (42, b"", b""))
            self.write("use.cpp", "import api.math;\nint f(){return helper(9);}")
            self.diagnostic("E.lookup.name", "-fsyntax-only", "use.cpp", "--module-path=.")
            self.diagnostic("E.module.import_only", "-fsyntax-only", "api.math.cfmi")

        def test_semantic_reexport(self):
            flags = ("--target=vm", "-std=c++26")
            self.write("leaf.cppm", """export module leaf;
export int inc(int number);
module :private;
int inc(int number){return number+1;}
""")
            self.write("wrapper.cppm", """export module wrapper;
export import leaf;
export template<class T> int next(T n){return inc(n);}
""")
            self.write("use.cpp", """import wrapper;
#include <meta>
using namespace std::meta;
static_assert(return_type_of(^^inc) == ^^int);
static_assert(identifier_of(parameters_of(^^inc)[0]) == "number");
int f(){return next(41);}""")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "leaf.cppm", "-o", "leaf.cfmi")
            (self.path / "leaf.cppm").unlink()
            for option in ((), ("--module-import-only",)):
                self.invoke("", *flags, "--precompile", *option, "--module-file=leaf.cfmi",
                            "wrapper.cppm", "-o", "wrapper.cfmi")
                leaf, wrapper = json.loads((self.path / "wrapper.cfmi").read_text())["units"]
                self.assertIn("declarations", leaf)
                self.assertNotIn("tokens", leaf)
                self.assertIn("tokens", wrapper)
                self.invoke("", *flags, "-fsyntax-only", "--module-file=wrapper.cfmi", "use.cpp")
                self.invoke("", *flags, "-fsyntax-only", "--module-file=leaf.cfmi",
                            "--module-file=wrapper.cfmi", "use.cpp")

        def test_imported_local_bindings(self):
            for name, unit in (("local_source", "local_impl"),
                               ("local_templates", "local_template_impl")):
                with self.subTest(name=name):
                    self.fixture(name + ".cppm")
                    self.fixture(unit + ".cppu")
                    self.write("main.cpp", f"import {name};\nint main(){{return inspect();}}")
                    self.invoke("", "-c", "-O2", name + ".cppm", "--module-import-only",
                                "--module-output", name + ".cfmi", "-o", "api.o")
                    (self.path / (name + ".cppm")).unlink()
                    self.invoke("", "-O2", "-c", unit + ".cppu", "--module-path=.", "-o", "part.o")
                    self.invoke("", "main.cpp", "--module-path=.", "api.o", "part.o", "-o", "app")
                    self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
                    expr = "read()" if name == "local_source" else "probe(42)"
                    self.write("bad.cpp", f"module {name};\nint inspect(){{return {expr};}}")
                    self.diagnostic("E.lookup.name", "-fsyntax-only", "--module-path=.", "bad.cpp")

        def test_template_local_constants(self):
            self.fixture("exposure_bindings.cppm")
            self.fixture("module-exposure-bindings.cpp")
            self.invoke("", "-std=c++20", "-c", "exposure_bindings.cppm",
                        "--module-import-only", "--module-output=api.cfmi", "-o", "api.o")
            (self.path / "exposure_bindings.cppm").unlink()
            self.invoke("", "-std=c++20", "-O2", "--module-file=api.cfmi",
                        "module-exposure-bindings.cpp", "api.o", "-o", "app")
            self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            self.write("bad.cpp", "module exposure_bindings; int other() { return mask; }")
            self.diagnostic("E.lookup.name", "-std=c++20", "-fsyntax-only",
                            "--module-file=api.cfmi", "bad.cpp")

        def test_namespace_members_in_images(self):
            flags = ("--target=vm", "-std=c++26")
            for name in ("ledger", "ledger_extension", "ledger_peer"):
                self.fixture(name + ".cppm")
                self.invoke("", *flags, "--precompile", "--module-import-only", "--module-path=.",
                            name + ".cppm", "-o", name + ".cfmi")
                (self.path / (name + ".cppm")).unlink()
            self.fixture("reflect-namespace-diamond.cpp")
            (self.path / "ledger.cfmi").unlink()
            self.invoke("", *flags, "-fsyntax-only", "--module-path=.", "reflect-namespace-diamond.cpp")
            self.write("small.cppm", """export module small;
namespace values {
  export using Index = int;
  using Secret = long;
  export int f(Index n);
  int hidden();
}""")
            self.invoke("", *flags, "--precompile", "--module-semantic-only",
                        "small.cppm", "-o", "small.cfmi")
            (self.path / "small.cppm").unlink()
            self.write("small.cpp", """#include <meta>
import small;
using namespace std::meta;
static_assert(members_of(^^values, access_context::unchecked()).size() == 2);
static_assert(parent_of(^^values::f) == ^^values);
static_assert(parent_of(^^values::Index) == ^^values);
""")
            self.invoke("", *flags, "-fsyntax-only", "--module-path=.", "small.cpp")

        def test_semantic_diamond(self):
            sources = {
                "origin": """export module origin;
namespace api {
  using Hidden = int;
  export using Scalar = int;
  export using Ptr = const Scalar *;
  export Scalar read(Ptr p){return *p + 1;}
}""",
                "left": """export module left;
export import origin;
export namespace api {
  using Count = long;
  Count first(Scalar value){return read(&value) + 1;}
}""",
                "right": """export module right;
import origin;
export namespace api {
  int second(Scalar value){return read(&value) + 1;}
}""",
                "top": """export module top;
export import left;
export import right;"""}
            for name, text in sources.items():
                self.write(f"{name}.cppm", text)
            self.write("use.cpp", """import top;
int main(){
  api::Scalar value = 19;
  api::Count result = api::first(value) + api::second(value);
  return result;
}""")
            # Compile each module with only its direct dependencies.
            for year in (20, 23, 26):
                flags = (f"-std=c++{year}", "--module-semantic-only", "--module-path=.")
                for name in sources:
                    self.invoke("", *flags, "-c", f"{name}.cppm", "-o", f"{name}.o",
                                f"--module-output={name}.cfmi")
                saved = json.loads((self.path / "top.cfmi").read_text())
                self.assertEqual([u["name"] for u in saved["units"]], list(sources))
                for unit in saved["units"]:
                    self.assertNotIn("tokens", unit)
                    self.assertIn("declarations", unit)
                self.invoke("", flags[0], "-O2", "-c", "use.cpp", "-o", "use.o",
                            "--module-file=top.cfmi")
                self.invoke("", "use.o", *(f"{n}.o" for n in sources), "-o", "app")
                self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
                self.write("hidden.cpp", "import right;\nint f(){return api::read(nullptr);}")
                self.diagnostic("E.lookup.name", flags[0], "-fsyntax-only", "--module-path=.",
                                "hidden.cpp")
            self.write("reflect.cpp", """#include <meta>
import top;
using namespace std::meta;
static_assert(is_type_alias(^^api::Scalar));
static_assert(is_type_alias(^^api::Ptr));
static_assert(dealias(^^api::Ptr) == ^^const int *);
static_assert(identifier_of(^^api::Count) == "Count");
static_assert(return_type_of(^^api::read) == dealias(^^api::Scalar));
""")
            for name in sources:
                (self.path / f"{name}.cppm").unlink()
            for deps in (["top"], sources, reversed(sources)):
                self.invoke("", "-std=c++26", "-fsyntax-only", "reflect.cpp",
                            *("--module-file=" + n + ".cfmi" for n in deps))

        def test_semantic_dependency_checks(self):
            flags = ("--target=vm", "-std=c++23")
            emit = (*flags, "--precompile", "--module-semantic-only")
            self.write("base.cppm", """export module base;
export namespace lib {using N = long; N value();}""")
            self.write("mid.cppm", "export module mid;\nexport import base;")
            self.write("use.cpp", "import mid;\nlib::N f(){return lib::value();}")
            self.invoke("", *flags, "--precompile", "base.cppm", "-o", "base.cfmi")
            self.diagnostic("E.module.semantic", *emit, "--module-path=.", "mid.cppm")
            # A private import is needed during compilation, but is not
            # an edge in the importable interface.
            self.write("private.cppm", """export module app;
export long call();
module :private;
import base;
long call(){return lib::value();}""")
            private = json.loads(self.invoke("", *emit, "--module-path=.", "private.cppm"))
            app, = private["units"]
            self.assertEqual((app["imports"], app["declarations"]["imports"]), ([], []))
            self.invoke("", *emit, "base.cppm", "-o", "base.cfmi")
            saved = self.invoke("", *emit, "--module-path=.", "mid.cppm")
            self.write("mid.cfmi", saved)
            self.invoke("", *flags, "-fsyntax-only", "--module-file=mid.cfmi", "use.cpp")
            for change in (
                    lambda a, b: a["aliases"].append(a["aliases"][0]),
                    lambda a, b: a["aliases"][0].update(exported=False),
                    lambda a, b: a["aliases"][0]["target"].update(base="int"),
                    lambda a, b: b["namespaces"][0].update(imported=False),
                    lambda a, b: b["namespaces"][0]["location"].update(line=99),
                    lambda a, b: b["imports"][0].update(name="another"),
                    lambda a, b: b["imports"][0].update(reexport=False),
                    lambda a, b: b.update(imports=[])):
                with self.subTest(line=change.__code__.co_firstlineno):
                    data = json.loads(saved)
                    base, mid = data["units"]
                    change(base["declarations"], mid["declarations"])
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", *flags, "-fsyntax-only", "use.cpp",
                                    "--module-file=bad.cfmi")
            data = json.loads(saved)
            data["units"][0]["declarations"]["aliases"][0]["location"]["line"] += 1
            self.write("other.cfmi", json.dumps(data))
            self.diagnostic("E.module.duplicate", *flags, "-fsyntax-only", "use.cpp",
                            "--module-file=base.cfmi", "--module-file=other.cfmi")

        def test_semantic_validation(self):
            self.write("api.cppm", """export module api;
export namespace math {int f(int &x) noexcept;}
int detail(int x);
""")
            self.write("use.cpp", "import api;\nint f(int x){return math::f(x);}")
            flags = ("--target=vm", "--precompile", "--module-semantic-only")
            saved = self.invoke("", *flags, "api.cppm")
            for change in (
                    lambda u, a, f, p: u.update(tokens=[]),
                    lambda u, a, f, p: u.update(files=[]),
                    lambda u, a, f, p: u.update(header=True),
                    lambda u, a, f, p: u.update(imports=[{"name": "api"}]),
                    lambda u, a, f, p: a.update(format="cfcpp.declarations/2"),
                    lambda u, a, f, p: a["functions"].append(f),
                    lambda u, a, f, p: a.update(namespaces=[]),
                    lambda u, a, f, p: f.update(name="other::f"),
                    lambda u, a, f, p: f.update(name="math::f();"),
                    lambda u, a, f, p: f.update(exported=False),
                    lambda u, a, f, p: f.update(explicit_noexcept=False),
                    lambda u, a, f, p: f["location"].update(column=-1),
                    lambda u, a, f, p: f["result"].update(base="fictitious"),
                    lambda u, a, f, p: p.update(base="void"),
                    lambda u, a, f, p: p["layers"][0].update(kind="array"),
                    lambda u, a, f, p: p["layers"][0].update(const=True),
                    lambda u, a, f, p: p["layers"].append(p["layers"][0])):
                with self.subTest(line=change.__code__.co_firstlineno):
                    data = json.loads(saved)
                    unit, = data["units"]
                    api = unit["declarations"]
                    first = api["functions"][0]
                    change(unit, api, first, first["parameters"][0]["type"])
                    self.write("bad.cfmi", json.dumps(data))
                    self.diagnostic("E.module.image", "--target=vm", "-fsyntax-only",
                                    "--module-file=bad.cfmi", "use.cpp")
            self.diagnostic("E.driver", *flags, "--module-import-only", "api.cppm")
            self.diagnostic("E.driver", "-fsyntax-only", "--module-semantic-only", "api.cppm")
            self.write("api.cfmi", saved)
            self.diagnostic("E.module.dialect", "--target=vm", "-std=c++20", "-fsyntax-only",
                            "--module-file=api.cfmi", "use.cpp")
            self.diagnostic("E.module.target", "-fsyntax-only", "--module-file=api.cfmi", "use.cpp")

        def test_semantic_forward_signature(self):
            # Preserve the original declaration that required token replay.
            self.write("api.cppm", "export module api;\nexport template<class T> T f(T x);")
            self.invoke("", "--precompile", "api.cppm")
            image = json.loads(self.invoke("", "--precompile", "--module-semantic-only",
                                           "api.cppm"))
            self.assertEqual(image["format"], "cfcpp.semantic/1")
            self.assertNotIn("tokens", image["units"][0])
            pattern = image["exports"][0]["patterns"][0]
            self.assertTrue(pattern["forward"])
            self.assertTrue(pattern["function"]["declaration_only"])
            self.assertNotIn("return_expr", pattern["function"])
            self.write("api.cfmi", json.dumps(image))
            (self.path / "api.cppm").unlink()
            flags = ("--module-file=api.cfmi",)
            self.write("use.cpp", """import api;
static_assert(sizeof(f(0)) == sizeof(int));
static_assert(sizeof(f(0L)) == sizeof(long));
int main() {return 42;}""")
            self.invoke("", *flags, "use.cpp", "-o", "app")
            self.assertEqual(subprocess.run([self.path / "app"], timeout=15).returncode, 42)
            self.write("use.cpp", "import api; template<class U> U f(U x){return x;}")
            self.diagnostic("E.module.redeclaration", *flags, "-fsyntax-only", "use.cpp")

        def test_class_template_definition_lookup(self):
            # Reject invalid non-dependent names in the provider, even if
            # no consumer ever instantiates the exported class template.
            for code, member in (
                    ("E.template.incomplete", "using R = typename X<int>::P;"),
                    ("E.template.incomplete", "static constexpr int v = X<int>::q;"),
                    ("E.template.incomplete", "void f() requires requires { typename X<int>::P; };"),
                    ("E.template.incomplete", "using A = X<int>; A data;"),
                    ("E.template.argument", "using R = typename N::X::P;"),
                    ("E.template.argument", "int f() { return ::N::X::q; }")):
                self.write("api.cppm", """export module api;
export namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  %s
};
}""" % member)
                for options in ((), ("--module-semantic-only",)):
                    with self.subTest(member=member, options=options):
                        problem = self.diagnostic(code, "--precompile", "--target=vm",
                                                  "-std=c++20", *options, "api.cppm")
                        self.assertEqual(problem["location"]["line"], 6)

        def test_semantic_unsupported(self):
            for decl in ("static int x;", "int f(); inline int x = f();",
                         "int f(); const int &ref = f();",
                         "static int ext(); struct X{int a = ext();};",
                         "export template<class T> T f(T x, ...);",
                         "export template<class T> struct A { T f(); };",
                         "struct S { int x; constexpr S(int v) : x(v) {} private: int p = 0; }; export template<S V> using A = int;",
                         "export constexpr int g(int n){int s=0; for(int i=0;i<n;++i) s+=i; return s;}",
                         "inline int g(int n){while(n>0) --n; return n;}",
                         "export struct S { constexpr int f(int n) const { int s = 0; for (int i = 0; i < n; ++i) s += i; return s; } };"):
                with self.subTest(decl=decl):
                    self.write("api.cppm", "export module api;\n" + decl)
                    self.diagnostic("E.module.semantic", "--precompile", "--module-semantic-only",
                                    "api.cppm")
                    self.invoke("", "--precompile", "api.cppm")

        def test_import_only_interface(self):
            self.write("secret.cppm", "export module secret;\nexport int detail(){return 40;}")
            flags = ("--target=vm",)
            compact = (*flags, "--precompile", "--module-import-only")
            self.invoke("", *flags, "--precompile", "secret.cppm", "-o", "secret.cfmi")
            public = "export module answer;\nexport int value();\nmodule :private;\n"
            self.write("answer.cppm", public + "import secret;\nint value(){return detail()+2;}")
            self.write("bridge.cppm", "export module bridge;\nexport import answer;")
            self.write("use.cpp", "import bridge;\nint main(){return value();}")
            saved = self.invoke("", *compact, "--module-path=.", "answer.cppm")
            image = json.loads(saved)
            self.assertEqual(image["format"], "cfcpp.import/1")
            unit, = image["units"]
            self.assertEqual(unit["imports"], [])
            self.assertTrue(unit["private_omitted"])
            self.assertNotIn("secret", saved)
            self.assertNotIn("detail", saved)
            self.write("answer.cfmi", saved)
            self.diagnostic("E.module.import_only", *flags, "-fsyntax-only", "answer.cfmi")
            self.write("answer.cppm", public + "int value(){return 42;}")
            self.assertEqual(self.invoke("", *compact, "answer.cppm"), saved)
            self.invoke("", *flags, "--precompile", "--module-file=answer.cfmi",
                        "bridge.cppm", "-o", "bridge.cfmi")
            # Merge a complete definition and an import-only dependency in
            # both registration orders, keeping the root's private code.
            self.check_result("use.cpp", "answer.cppm", "bridge.cfmi")
            self.check_result("use.cpp", "bridge.cfmi", "answer.cppm")
            self.write("answer.cppm", public.replace("int value", "long value"))
            self.diagnostic("E.module.duplicate", *flags, "-fsyntax-only",
                            "use.cpp", "answer.cppm", "bridge.cfmi")
            for path in ("answer.cppm", "secret.cppm", "secret.cfmi", "answer.cfmi", "bridge.cppm"):
                (self.path / path).unlink()
            self.invoke("", *flags, "-fsyntax-only", "use.cpp", "--module-file=bridge.cfmi")
            for change in ("body", "missing-marker", "missing-index", "full-root"):
                broken = json.loads(saved)
                if change == "body":
                    broken["units"][0]["tokens"].append(unit["tokens"][-1])
                if change == "missing-marker":
                    del broken["units"][0]["private_omitted"]
                if change == "missing-index":
                    del broken["export_format"]
                if change == "full-root":
                    broken["format"] = "cfcpp.bmi/1"
                self.write("bad.cfmi", json.dumps(broken))
                self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                "use.cpp", "--module-file=bad.cfmi")

        def test_export_index(self):
            self.write("hidden.cppm", """export module hidden;
export struct Token;
export int answer() noexcept;
export template<class T, int N = 2> constexpr int size(T) {return N;}
module :private;
struct Token {int value;};
int answer() noexcept {return 42;}
""")
            flags = ("--target=vm",)
            data = self.invoke("", *flags, "--precompile", "hidden.cppm")
            self.assertEqual(data, self.invoke("", *flags, "--precompile", "hidden.cppm"))
            image = json.loads(data)
            entries = {e["name"]: e for e in image["exports"]}
            self.assertFalse(entries["Token"]["record"]["complete"])
            self.assertTrue(entries["answer"]["signatures"][0]["noexcept"])
            pattern = entries["size"]["patterns"][0]
            self.assertEqual((pattern["kind"], pattern["owner"]), ("function", "hidden"))
            self.assertEqual([p["kind"] for p in pattern["parameters"]], ["type", "value"])
            self.assertEqual(pattern["parameters"][1]["default"], ["2"])
            self.write("hidden.cfmi", data)
            self.write("use.cpp", "import hidden; Token *t; static_assert(size(0)==2);"
                       "int main(){return answer();}")
            (self.path / "hidden.cppm").unlink()
            self.check_result("use.cpp", "hidden.cfmi")
            pattern["parameters"][1]["default"] = ["4"]
            self.write("changed.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=changed.cfmi", "use.cpp")

        def test_generated_template_rebuild(self):
            for path in ("generated.cppm", "generated_bridge.cppm"):
                self.fixture(path)
            flags = ("-std=c++26", "--target=vm")
            self.write("row.cpp", "import generated_bridge;\n"
                       "int main(){return total(Row{20,21});}")
            source = self.path / "generated.cppm"
            original = source.read_text()
            generated = self.path / "generated.cfmi"
            generated_bridge = self.path / "generated_bridge.cfmi"
            for delta in (1, 2):
                # Keep the consumer unchanged. Rebuild only the edited
                # provider and its re-export, then compare a clean compile.
                source.write_text(original.replace("n + 1", f"n + {delta}"))
                self.check_result(*flags, "row.cpp", "generated_bridge.cppm", "generated.cppm",
                                  expected=41 + delta)
                self.invoke("", *flags, "--precompile", "generated.cppm", "-o", generated)
                if delta == 2:
                    entries = {e["name"]: e for e in json.loads(generated.read_text())["exports"]}
                    fields = entries["Row"]["record"]["fields"]
                    self.assertEqual([(f["name"], f["offset"]) for f in fields],
                                     [("key", 0), ("value", 4)])
                    self.diagnostic("E.module.duplicate", *flags, "-fsyntax-only",
                                    "row.cpp", generated_bridge, generated)
                self.invoke("", *flags, "--precompile", "--module-path=.",
                            "generated_bridge.cppm", "-o", generated_bridge)
                surface = json.loads(generated_bridge.read_text())["exports"]
                self.assertEqual(surface, json.loads(generated.read_text())["exports"])
                source.unlink()
                self.check_result(*flags, "row.cpp", generated_bridge, generated,
                                  expected=41 + delta)
                self.invoke("", *flags, "-fsyntax-only", "--module-path=.", "row.cpp")
            # A field rename changes the public aggregate definition. Both
            # replay and source translation must reject the stale member use.
            self.write("member.cpp", "import generated;\n"
                       "int main(){return Row{20,21}.value;}")
            self.check_result(*flags, "member.cpp", generated, expected=21)
            source.write_text(original.replace('"value"', '"cost"'))
            self.invoke("", *flags, "--precompile", "generated.cppm", "-o", generated)
            direct = self.diagnostic("E.lookup.member", *flags, "-fsyntax-only",
                                     "member.cpp", "generated.cppm")
            source.unlink()
            replay = self.diagnostic(direct["code"], *flags, "-fsyntax-only",
                                     "--module-path=.", "member.cpp")
            self.assertEqual(direct["location"], replay["location"])

        def test_unaligned_alias_image(self):
            unit = """export module kind;
export using Bytes = int const __unaligned *;
export using Nest = int * __unaligned *;
export using Array = int __unaligned (&)[3];
export using Reference = int __unaligned &;
export template<class T> using Wire = __unaligned T *;
export template<class T> using Table = T * __unaligned *;
export template<class T> struct Slot { __unaligned T *p; };
export int select(int *);
export int select(__unaligned int *);"""
            client = """import kind;
#include <type_traits>
static_assert(std::is_same_v<Bytes, const __unaligned int *>);
static_assert(std::is_same_v<Nest, int * __unaligned *>);
static_assert(std::is_same_v<Array, __unaligned int (&)[3]>);
static_assert(std::is_same_v<Reference, int __unaligned &>);
static_assert(std::is_same_v<Wire<const int>, Bytes>);
static_assert(std::is_same_v<Table<int>, Nest>);
static_assert(std::is_same_v<decltype(Slot<int>::p), Wire<int>>);
int (*f)(int *) = &select;
int (*g)(__unaligned int *) = &select;
"""
            self.write("use.cpp", client)
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                for year in (20, 23, 26):
                    with self.subTest(target=target, year=year):
                        self.write("kind.cppm", unit)
                        flags = ("--target=" + target, f"-std=c++{year}")
                        self.invoke("", *flags, "--precompile", "--module-semantic-only",
                                    "kind.cppm", "-o", "kind.cfmi")
                        (self.path / "kind.cppm").unlink()
                        self.invoke("", *flags, "-fsyntax-only", "--module-file=kind.cfmi", "use.cpp")
                        image = json.loads((self.path / "kind.cfmi").read_text())
                        row = image["units"][0]
                        self.assertNotIn("tokens", row)
                        types = {a["name"]: a["target"] for a in row["declarations"]["aliases"]}
                        self.assertTrue(types["Bytes"]["unaligned"])
                        self.assertTrue(types["Nest"]["layers"][0]["unaligned"])
                        self.assertTrue(types["Array"]["unaligned"])
                        entries = {e["name"]: e for e in image["exports"]}
                        self.assertTrue(entries["Wire"]["patterns"][0]["target"]["unaligned"])
                        table = entries["Table"]["patterns"][0]["target"]
                        self.assertTrue(table["layers"][0]["unaligned"])
                        # A reference layer cannot carry a qualifier.
                        types["Reference"]["layers"][0]["unaligned"] = True
                        self.write("bad.cfmi", json.dumps(image))
                        self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                                        "--module-file=bad.cfmi", "use.cpp")

        def test_typed_alias_image(self):
            for source in ("generated.cppm", "typed_bridge.cppm", "reflect-substitute-binding.cpp"):
                self.fixture(source)
            flags = ("-std=c++26", "--target=vm")
            consumer = "reflect-substitute-binding.cpp"
            self.check_result(*flags, consumer, "typed_bridge.cppm", "generated.cppm")
            self.invoke("", *flags, "--precompile", "generated.cppm", "-o", "generated.cfmi")
            self.invoke("", *flags, "--precompile", "--module-file=generated.cfmi",
                        "typed_bridge.cppm", "-o", "typed_bridge.cfmi")
            image = json.loads((self.path / "typed_bridge.cfmi").read_text())
            entries = {e["name"]: e for e in image["exports"]}
            packet = entries["Packet"]["patterns"][0]["target"]
            self.assertEqual((packet["kind"], packet["owner"], packet["name"]),
                             ("class", "typed_bridge", "Envelope"))
            self.assertEqual(packet["arguments"][0]["index"], 0)
            default = entries["Transfer"]["patterns"][0]["parameters"][1]["default_type"]
            self.assertEqual((default["kind"], default["owner"], default["name"]),
                             ("alias", "typed_bridge", "Packet"))
            self.assertEqual(default["arguments"][0]["index"], 0)
            use = entries["Defaulted"]["patterns"][0]["target"]
            self.assertEqual((use["name"], use["defaults"], len(use["arguments"])),
                             ("Transfer", 1, 1))
            slot = entries["Slot"]["patterns"][0]["target"]
            self.assertEqual((slot["kind"], slot["owner"], slot["name"]),
                             ("alias", "typed_bridge", "Packet"))
            self.assertTrue(slot["arguments"][0]["const"])
            self.assertEqual([(layer["kind"], layer["const"]) for layer in slot["layers"]],
                             [("pointer", True), ("lvalue-reference", False)])
            for source in ("generated.cppm", "typed_bridge.cppm"):
                (self.path / source).unlink()
            self.check_result(*flags, consumer, "typed_bridge.cfmi", "generated.cfmi")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=typed_bridge.cfmi", consumer)
            # Corrupt the argument position without changing the replay tokens.
            default["arguments"][0]["index"] = 1
            self.write("stale.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=stale.cfmi", consumer)
            default["arguments"][0]["index"] = 0
            packet["arguments"][0]["index"] = 1
            self.write("changed.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=changed.cfmi", consumer)

        def test_reflected_function_image(self):
            flags = ("-std=c++26", "--target=vm")
            consumer = "reflect-bound-import.cpp"
            for source in ("generated.cppm", "bound_bridge.cppm", consumer):
                self.fixture(source)
            self.invoke("", *flags, "--precompile", "generated.cppm", "-o", "generated.cfmi")
            self.invoke("", *flags, "--precompile", "--module-file=generated.cfmi",
                        "bound_bridge.cppm", "-o", "bound_bridge.cfmi")
            image = json.loads((self.path / "bound_bridge.cfmi").read_text())
            entries = {e["name"]: e for e in image["exports"]}
            first, second = entries["read"]["patterns"]
            self.assertEqual([p["kind"] for p in (first, second)], ["function", "function"])
            self.assertIn(">", first["constraint"])
            self.assertNotIn("constraint", second)
            self.assertIn("reader", entries)
            for source in ("generated.cppm", "bound_bridge.cppm"):
                (self.path / source).unlink()
            self.check_result(*flags, consumer, "bound_bridge.cfmi", "generated.cfmi")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=bound_bridge.cfmi", consumer)
            entries["read"]["patterns"].reverse()
            self.write("reordered.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=reordered.cfmi", consumer)

        def test_mixed_template_image(self):
            consumer = "reflect-mixed-import.cpp"
            flags = ("-std=c++26", "--target=vm")
            for source in ("generated.cppm", "mixed_bridge.cppm", consumer):
                self.fixture(source)
            self.check_result(*flags, consumer, "mixed_bridge.cppm", "generated.cppm")
            self.invoke("", *flags, "--precompile", "generated.cppm", "-o", "generated.cfmi")
            self.invoke("", *flags, "--precompile", "--module-file=generated.cfmi",
                        "mixed_bridge.cppm", "-o", "mixed_bridge.cfmi")
            image = json.loads((self.path / "mixed_bridge.cfmi").read_text())
            entries = {e["name"]: e for e in image["exports"]}
            packet = entries["Packet"]["patterns"][0]
            self.assertEqual(packet["owner"], "mixed_bridge")
            self.assertEqual([p["kind"] for p in packet["parameters"]], ["type", "value", "value"])
            self.assertEqual(packet["parameters"][2]["default"], ["N", "+", "1"])
            default = packet["parameters"][2]["default_value"]
            self.assertEqual((default["kind"], default["operator"]), ("binary", "+"))
            self.assertEqual((default["left"]["kind"], default["left"]["index"]),
                             ("value-parameter", 1))
            self.assertEqual((default["right"]["kind"], default["right"]["value"]),
                             ("integer", 1))
            target = packet["target"]
            self.assertEqual((target["kind"], target["name"]), ("class", "Block"))
            self.assertEqual([(arg["kind"], arg["index"]) for arg in target["arguments"]],
                             [("parameter", 0), ("value-parameter", 2)])
            self.assertIn(">", packet["constraint"])
            self.assertEqual(entries["width"]["patterns"][0]["kind"], "variable")
            for source in ("generated.cppm", "mixed_bridge.cppm"):
                (self.path / source).unlink()
            self.check_result(*flags, consumer, "mixed_bridge.cfmi", "generated.cfmi")
            self.invoke("", *flags, "-fsyntax-only", "--module-file=mixed_bridge.cfmi", consumer)
            # Corrupt only the semantic expression, leaving the spelling intact.
            default["operator"] = "-"
            self.write("stale-expression.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=stale-expression.cfmi", consumer)
            default["operator"] = "+"
            # Even a stale default with matching source tokens must fail validation.
            packet["parameters"][2]["default"][-1] = "2"
            self.write("stale.cfmi", json.dumps(image))
            self.diagnostic("E.module.image", *flags, "-fsyntax-only",
                            "--module-file=stale.cfmi", consumer)

        def test_incompatible_interfaces(self):
            self.fixture("entities.cppm")
            self.write("input.cpp", "import entities;")
            self.invoke("", "--precompile", "entities.cppm", "-o", "entities.cfmi")
            for flag, code in (("--target=vm", "target"), ("-ffreestanding", "dialect"),
                               ("-std=c++26", "dialect"), ("-std=future", "dialect")):
                with self.subTest(flag=flag):
                    self.diagnostic("E.module." + code, flag, "-fsyntax-only",
                                    "--module-file", "entities.cfmi", "input.cpp")
            self.diagnostic("E.module.name", "-fsyntax-only", "--module-file=x=entities.cfmi",
                            "input.cpp")
            self.write("ordinary.cpp", "int main(){}")
            self.diagnostic("E.module.interface", "--precompile", "ordinary.cpp")

        def test_deleted_header_unit(self):
            self.write("choices.hpp", 'int pick(double) = delete("use " "whole numbers");\n'
                       'inline int pick(int n) { return n; }')
            self.write("use.cpp", 'import "choices.hpp";\nint main(){return pick(42);}')
            self.check_result("-std=c++26", "use.cpp")
            self.write("bad.cpp", 'import "choices.hpp";\nint main(){return pick(3.5);}')
            error = self.diagnostic("E.overload.deleted", "-std=c++26", "-fsyntax-only", "bad.cpp")
            self.assertIn("use whole numbers", error["message"])
            self.assertEqual(error["location"]["line"], 2)

        def test_dependency_diagnostics(self):
            self.write("a.cppm", "export module A;\nimport B;")
            self.write("b.cppm", "export module B;\nimport A;")
            self.write("dup.cppm", "export module B;")
            self.diagnostic("E.module.cycle", "-fsyntax-only", "a.cppm", "b.cppm")
            self.diagnostic("E.module.duplicate", "-fsyntax-only", "b.cppm", "dup.cppm")
            self.diagnostic("E.module.missing", "-fsyntax-only", "a.cppm")
            self.write("cyclic.hpp", 'import "cyclic.hpp";')
            self.write("loop.cpp", 'import "cyclic.hpp";')
            self.diagnostic("E.module.cycle", "-fsyntax-only", "loop.cpp")
            self.write("bad.hpp", "int strong(){return 1;}")
            self.write("bad.cpp", 'import "bad.hpp";')
            self.diagnostic("E.module.header.definition", "-fsyntax-only", "bad.cpp")

        def test_matrix_resolves_its_inputs(self):
            self.fixture("entities.cppm")
            self.fixture("adl-private.cpp")
            self.write("ok.cpp", "import entities;\nint get(){return api::delta;}")
            self.write("missing.cpp", "import unavailable;")
            self.write("broken.cpp", "#error failed unit")
            report = json.loads(self.invoke("check", "--matrix", "missing.cpp", "ok.cpp",
                                            "adl-private.cpp", "entities.cppm", "broken.cpp"))
            for unit, expected in zip(report["sources"],
                                      ["E.module.missing", "", "E.lookup.name", "", "E.cpp"],
                                      strict=True):
                self.assertEqual(len(unit["modes"]), 3)
                for entry in unit["modes"]:
                    self.assertEqual(entry.get("diagnostic", {}).get("code", ""), expected)
                    self.assertEqual(entry["status"], "rejected" if expected else "accepted")

        def test_header_imports_and_macros(self):
            self.write("a.hpp", "#define A 1\n#undef A\n#define Y 45\n#define Z a\n"
                       "#ifdef LOCAL\n#error independent environment required\n#endif\n"
                       "inline int offset(){ return 3; }")
            self.write("c.hpp", "#define Y 45\n#define Z c")
            self.write("d.hpp", 'import "c.hpp";')
            self.write("input.cpp", '#define LOCAL 1\n#define HEADER "a.hpp"\n'
                       'import HEADER;\nimport "d.hpp";\n'
                       '#if defined(A) || Y!=45\n#error import failed\n#endif\n'
                       '#undef Z\nint main(){return Y-offset();}')
            self.check_result("input.cpp")
            self.write("ambiguous.cpp", 'import "a.hpp";\nimport "d.hpp";\nint x=Z;')
            problem = self.diagnostic("E.cpp.macro", "-E", "ambiguous.cpp")
            self.assertEqual(problem["location"]["line"], 3)
            self.write("again.cpp", 'import "a.hpp";\n#undef Y\nimport "a.hpp";\n'
                       '#ifdef Y\n#error repeated definition\n#endif\n'
                       'int main(){return 45-offset();}')
            self.check_result("again.cpp")
            self.write("b.hpp", 'import "a.hpp";\n#undef Y')
            for index, order in enumerate((("a", "b"), ("b", "a"))):
                self.write("diamond.cpp", "".join(f'import "{x}.hpp";\n' for x in order) +
                           '#ifdef Y\n#error imported undefinition\n#endif\n'
                           'int main(){return 45-offset();}')
                with self.subTest(order=index):
                    self.check_result("diamond.cpp")
            self.write("bridge.cppm", 'export module Bridge;\nexport import "a.hpp";\n'
                       'export int initial(){return Y;}')
            self.write("client.cpp", 'import Bridge;\n#ifdef Y\n#error macro escaped\n#endif\n'
                       'int main(){return initial()-offset();}')
            self.check_result("client.cpp", "bridge.cppm")

        def test_header_macro_stack(self):
            self.write("first.hpp", "#define VALUE 42")
            self.write("reset.hpp", 'import "first.hpp";\n#undef VALUE')
            self.write("second.hpp", "#define VALUE 2")
            self.write("saved.hpp", 'import "first.hpp";\n#pragma push_macro("VALUE")\n'
                       '#undef VALUE\n#define VALUE 1\n#pragma pop_macro("VALUE")')
            # Restore the imported definition itself so a later import can
            # see the effect of #undef on the other arm of the diamond.
            for order in (("saved", "reset"), ("reset", "saved")):
                self.write("input.cpp", "".join(f'import "{x}.hpp";\n' for x in order) +
                           '#ifdef VALUE\n#error definition escaped\n#endif\n'
                           'int main(){return 42;}')
                self.check_result("input.cpp")
            self.write("again.cpp", 'import "saved.hpp";\nimport "first.hpp";\n'
                       'int main(){return VALUE;}')
            self.check_result("again.cpp")
            self.write("conflict.cpp", 'import "first.hpp";\nimport "second.hpp";\n'
                       '#pragma push_macro("VALUE")\n#undef VALUE\n#define VALUE 3\n'
                       'static_assert(VALUE == 3);\n#pragma pop_macro("VALUE")\nint n = VALUE;')
            problem = self.diagnostic("E.cpp.macro", "-E", "conflict.cpp")
            self.assertEqual(problem["location"]["line"], 8)

        def test_standard_header_unit(self):
            self.write("headers.cpp", "import <array>;\nimport <version>;\n"
                       "#if __cpp_modules != 201907L || __cpp_lib_modules != 202207L\n"
                       "#error incorrect module version\n#endif\n"
                       "int main(){std::array<int,2> xs{40,2};return xs[0]+xs[1];}")
            self.check_result("headers.cpp")
            self.write("std.cpp", "import std;\nint main(){return ::puts(\"hidden\");}")
            self.diagnostic("E.module.standard", "-std=c++20", "-fsyntax-only", "std.cpp")
            self.diagnostic("E.lookup.name", "-std=c++23", "-fsyntax-only", "std.cpp")
            self.write("std.hpp", "#include <version>\n#ifdef __cpp_lib_modules\n#error C++20\n#endif")
            self.invoke("", "-std=c++20", "-E", "std.hpp")

        def test_modular_outputs_per_target(self):
            self.fixture("foreign.cppm")
            self.write("use.cpp", "import interop;\nint main(){return scale(21);}")
            for target in self.invoke("", "--list-targets").splitlines():
                flags = ["--target=" + target]
                with self.subTest(target=target):
                    self.invoke("", *flags, "--precompile", "foreign.cppm", "-o", "interop.cfmi")
                    meta = json.loads((self.path / "interop.cfmi").read_text())
                    self.assertEqual(meta["target"], target)
                    self.assertEqual(meta["exports"][0]["functions"], ["scale"])
                    ir = self.invoke("fe", *flags, "use.cpp", "interop.cfmi")
                    self.assertEqual(json.loads(ir)["target"], target)
                    self.assertTrue(json.loads(self.invoke("opt", "--verify", "-", input=ir))["valid"])

    return Modules
