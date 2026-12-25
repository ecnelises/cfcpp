"""The opt-in experiment is distinct from each language edition in every tool."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest


MODE = "-std=future"
ISSUE = "CWG3189-20260519"
RESOLUTION = "--resolution=" + ISSUE
META = {"standard": "future", "base_standard": "c++26", "base_draft": "n5050",
        "proposals": []}
SOURCE = """#if !defined(__CFCPP_FUTURE__) || __cplusplus != 202603L
#error incorrect experimental configuration
#endif
int main() { return 42; }
"""


def make_future(tool):
    class Future(unittest.TestCase):
        def meta(self, data):
            self.assertEqual({k: data[k] for k in META}, META)

        def test_registry(self):
            catalog = json.loads(tool("", "--list-proposals"))
            papers = catalog.pop("proposals")
            issue, = catalog.pop("resolutions")
            self.assertEqual(issue["id"], ISSUE)
            self.assertTrue(issue["scope"] and Path(issue["evidence"]).is_file())
            self.assertEqual(catalog, {"format": "cfcpp.proposals/1",
                                       **{k: META[k] for k in META if k != "proposals"}})
            ids = [paper["paper"] for paper in papers]
            self.assertEqual(ids, ["P1280R0", "P1280R1", "P1280R2"])
            for paper in papers:
                self.assertEqual(paper["dependencies"], [])
                self.assertEqual(paper["conflicts"], [p for p in ids if p != paper["paper"]])
                self.assertTrue(paper["scope"])
                self.assertTrue(Path(paper["evidence"]).is_file())
            for args in (("--proposal=P9999R0",), ("--proposal", "p9999r0", MODE),
                         (MODE, "--proposal=P9999R0", "-std=c++26"), (MODE, "--proposal=")):
                with self.subTest(args=args):
                    err = json.loads(tool("", "--json", *args, "-", input="", ok=False))
                    self.assertEqual(err["code"], "E.driver.proposal")
                    self.assertIn("unavailable" if args[-1] == MODE or args[-1] == "--proposal="
                                  else "require", err["message"])

        def test_resolution(self):
            src = Path("examples/union-destructor.cpp").read_text()
            args = (RESOLUTION.lower(), MODE, "--resolution", ISSUE)
            for options in (("-std=c++26",), (MODE,)):
                error = json.loads(tool("", *options, "--json", "--run", "-", input=src, ok=False))
                self.assertEqual(error["code"], "E.dtor.deleted")
            matrix = json.loads(tool("check", "--matrix", *args, "-", input=src))
            rows = matrix["sources"][0]["modes"]
            self.assertEqual([r["status"] for r in rows], ["accepted"] * 2 + ["rejected", "accepted"])
            for row in rows[:3]:
                self.assertNotIn("resolutions", row)
            self.assertEqual(rows[3]["resolutions"], [ISSUE])
            extra = """#ifndef __CFCPP_RESOLUTION_CWG3189_20260519__
#error missing resolution
#endif
#include <type_traits>
struct Busy { ~Busy() {} };
struct Deleted { ~Deleted() = delete; };
struct Private { private: ~Private() = default; };
struct Key {};
union Plain { int a; Busy b; };
union Extra { int a; Busy b; Extra() = default; Extra(Key); };
union Nested { int a; Busy b[2][3]; Nested(int); };
union Initialized { int a; Busy b{}; };
union Empty { int a; Deleted b; };
union Used { int a; Deleted b; Used(int); };
union Hidden { int a; Private b; Hidden(int); };
union Explicit { int a; Busy b; Explicit(int); ~Explicit() {} };
union NoDefault { int a; NoDefault() = delete; };
union Overloads { int a; Overloads(int = 2); Overloads(double = 3.0); };
union Template { int a; Busy b; template<class T> Template(T); };
union Removed { int a; Busy b; template<class T> Removed(T) = delete; };
struct Holder { union { int a; Busy b; }; Holder(int); };
struct Defaulted { union { int a; Busy b; }; Defaulted() = default; };
struct Ordinary { Deleted object; };
static_assert(std::is_trivially_destructible_v<Plain>);
static_assert(!std::is_destructible_v<Extra>);
static_assert(!std::is_destructible_v<Nested>);
static_assert(!std::is_destructible_v<Initialized>);
static_assert(std::is_trivially_destructible_v<Empty>);
static_assert(!std::is_destructible_v<Used>);
static_assert(!std::is_destructible_v<Hidden>);
static_assert(std::is_destructible_v<Explicit>);
static_assert(std::is_trivially_destructible_v<NoDefault>);
static_assert(std::is_trivially_destructible_v<Overloads>);
static_assert(!std::is_destructible_v<Template>);
static_assert(std::is_destructible_v<Removed>);
static_assert(!std::is_destructible_v<Holder>);
static_assert(std::is_trivially_destructible_v<Defaulted>);
static_assert(!std::is_destructible_v<Ordinary>);
"""
            result = json.loads(tool("", *args, "--run", "--json", "-", input=extra + src))
            self.assertEqual((result["result"], result["resolutions"]), (42, [ISSUE]))
            for bad in ((RESOLUTION,), (MODE, "--resolution=CWG3189"),
                        (MODE, "--resolution=CWG3189-20260520"), (MODE, "--resolution="),
                        (MODE, RESOLUTION, "-std=c++26")):
                result = json.loads(tool("", "--json", *bad, "-", input="", ok=False))
                self.assertEqual(result["code"], "E.driver.resolution")

        def test_resolution_roundtrip(self):
            src = Path("examples/union-destructor.cpp").read_text()
            flags = (MODE, RESOLUTION, "--proposal=P1280R2")
            ir = tool("fe", *flags, "--target=vm", "-", input=src)
            module = json.loads(ir)
            self.assertEqual((module["resolutions"], module["proposals"]), ([ISSUE], ["P1280R2"]))
            image = tool("codegen", "--link", "-o", "-", "-", input=tool("opt", "-O2", input=ir))
            result = json.loads(tool("vm", *flags, input=image))
            self.assertEqual((result["resolutions"], result["result"]), ([ISSUE], 42))
            error = tool("vm", MODE, "--proposal=P1280R2", "--json", input=image, ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.dialect")
            for damaged in ([], [ISSUE, ISSUE], [ISSUE.lower()], ["CWG3189-20260520"], None, ISSUE):
                data = json.dumps(dict(module, resolutions=damaged))
                error = tool("opt", "--verify", "--json", input=data, ok=False)
                self.assertEqual(json.loads(error)["code"], "E.ir.dialect")
            plain = json.loads(tool("fe", "-std=c++26", "--target=vm", "-", input="int n;"))
            error = tool("opt", "--verify", "--json", input=json.dumps(dict(plain, resolutions=[ISSUE])),
                         ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.dialect")

        def test_integer_literals(self):
            for revision in range(3):
                paper = f"P1280R{revision}"
                flags = (f"--proposal={paper.lower()}", MODE, "--proposal", paper)
                version = 201906 if revision == 2 else 201810
                source = f"""#include <version>
#if !defined(__CFCPP_PROPOSAL_{paper}__) || __cpp_lib_integer_literals != {version}L
#error proposal metadata missing
#endif
#include <cstdint>
#include <type_traits>
using namespace std::literals::integer_literals;
"""
                for width in (8, 16, 32, 64):
                    for sign, prefix, bits in (("i", "", width - 1), ("u", "u", width)):
                        least = "_least" if revision else ""
                        ty = f"std::{prefix}int{least}{width}_t"
                        suffix = f"{sign}{width}"
                        top = (1 << bits) - 1
                        source += f"static_assert(std::is_same_v<decltype(0{suffix}), {ty}>);\n"
                        source += f"static_assert({top}{suffix} == {top}ULL);\n"
                        if bits == 64:
                            continue
                        failure = ("#include <cstdint>\nusing namespace std::integer_literals;\n"
                                   f"using T = decltype({top + 1}{suffix});\n")
                        error = json.loads(tool("", *flags, "--json", "--run", "-",
                                                input=failure, ok=False))
                        self.assertEqual(error["code"], "E.literal.range")
                        self.assertEqual(error["location"]["line"], 3)
                source += "int main(){ return 0b1'010u8 + 0x10i16 + 020u32; }\n"
                with self.subTest(revision=revision):
                    result = json.loads(tool("", *flags, "--json", "--run", "-", input=source))
                    self.assertEqual(result["proposals"], [paper])
                    self.assertEqual(result["result"], 42)
                    explicit = """#include <cstdint>
using namespace std::literals;
int f(int n){ return operator""i8(n); }
int main(){ return f(42); }
"""
                    result = json.loads(tool("", *flags, "--json", "--run", "-",
                                             input=explicit, ok=revision != 2))
                    if revision == 2:
                        self.assertEqual(result["code"], "E.constexpr")
                    else:
                        self.assertEqual(result["result"], 42)

        def test_proposal_isolation(self):
            flags = (MODE, "--proposal=P1280R2")
            source = """#include <cstdint>
#if !defined(__cpp_lib_integer_literals)
#error missing feature
#endif
using namespace std;
int main() { return 42i8; }
"""
            rows = json.loads(tool("check", "--matrix", *flags, "-", input=source))["sources"][0]["modes"]
            self.assertEqual([r["status"] for r in rows], ["rejected"] * 3 + ["accepted"])
            self.assertEqual(rows[-1]["proposals"], ["P1280R2"])
            no_using = '#include <cstdint>\nint main(){return 1u8;}'
            result = json.loads(tool("", *flags, "--run", "--json", "-", input=no_using, ok=False))
            self.assertEqual(result["code"], "E.literal.suffix")
            for mode in ("-std=c++20", "-std=c++23", "-std=c++26", MODE):
                result = json.loads(tool("", mode, "--run", "--json", "-",
                                         input=no_using.replace("int main", "using namespace std; int main"),
                                         ok=False))
                self.assertEqual(result["code"], "E.literal.suffix")
            for macro in ("__CFCPP_PROPOSAL_P1280R0__", "__CFCPP_FUTURE__",
                          "__CFCPP_RESOLUTION_CWG3189_20260519__"):
                for opt, code in ((["-D" + macro], ""), (["-U" + macro], ""),
                                  ([], f"#define {macro} 1\n"), ([], f"#undef {macro}\n")):
                    result = json.loads(tool("", *flags, "--run", "--json", *opt, "-",
                                             input=code + source, ok=False))
                    self.assertEqual(result["code"], "E.cpp.macro")
            for extra, message in (("--proposal=P1280R1", "conflicts"),
                                   ("--proposal=P1280R3", "unavailable")):
                error = json.loads(tool("", *flags, extra, "--json", "-", input="", ok=False))
                self.assertIn(message, error["message"])
            ir = tool("fe", *flags, "--target=vm", "-", input=source)
            image = tool("codegen", "--link", "-o", "-", "-", input=tool("opt", "-O2", input=ir))
            result = json.loads(tool("vm", *flags, input=image))
            self.assertEqual((result["proposals"], result["result"]), (["P1280R2"], 42))
            error = tool("vm", MODE, "--proposal=P1280R1", "--json", input=image, ok=False)
            self.assertEqual(json.loads(error)["code"], "E.ir.dialect")

        def test_modes(self):
            modes = json.loads(tool("check", "--matrix", MODE, "-", input=SOURCE))["sources"][0]
            self.assertEqual([m["standard"] for m in modes["modes"]],
                             ["c++20", "c++23", "c++26", "future"])
            self.assertEqual([m["status"] for m in modes["modes"]],
                             ["rejected"] * 3 + ["accepted"])
            self.meta(modes["modes"][-1])
            probe = "#ifdef __CFCPP_FUTURE__\n#error unexpected opt-in\n#endif\n"
            ordinary = json.loads(tool("check", "--matrix", "-", input=probe))["sources"][0]
            self.assertEqual(len(ordinary["modes"]), 3)
            for mode in ordinary["modes"]:
                self.assertEqual(mode["status"], "accepted")
                self.assertNotIn("proposals", mode)
            self.meta(json.loads(tool("check", "--headers", MODE)))
            self.meta(json.loads(tool("check", MODE, "-", input=SOURCE)))
            self.meta(json.loads(tool("", MODE, "--emit-ast", "-", input=SOURCE)))
            scan = json.loads(tool("scan-deps", "--format=full", MODE, "-", input=SOURCE))
            self.meta(scan["rules"][0])

        def test_specializations(self):
            source = """template<class T> struct Choice {};
template<class T> struct Choice<T*> {};
#if __cplusplus >= 202302L
template<> struct Choice<int*> {};
#endif
Choice<int*> selected;
Choice<int> fallback;
"""
            ambiguous = """template<class T, class U> struct X {};
template<class T, class U> struct X<T*, U> {};
template<class T, class U> struct X<T, U*> {};
X<int*, int*> object;
"""
            with TemporaryDirectory() as tmp:
                bad = Path(tmp) / "ambiguous.cpp"
                bad.write_text(ambiguous)
                args = ("--matrix", MODE, bad, "-")
                plain = json.loads(tool("check", *args, input=source))
                output = json.loads(tool("check", "--trace-specializations", *args, input=source))
            for row in output["sources"][0]["modes"]:
                self.assertEqual(row["diagnostic"]["code"], "E.template.ambiguous")
                trace = row.pop("specializations")
                self.assertEqual(trace["events"][-1]["outcome"], "ambiguous")
            for row in output["sources"][1]["modes"]:
                trace = row.pop("specializations")
                if row["standard"] == "future":
                    self.meta(trace)
                self.assertEqual(trace["standard"], row["standard"])
                self.assertEqual(trace["draft"], row["draft"])
                self.assertFalse(trace["truncated"])
                events = trace["events"]
                self.assertEqual(events[0]["id"], 1)
                self.assertEqual(events[0]["instance"], "Choice<int*>")
                selection = "partial" if row["standard"] == "c++20" else "explicit"
                self.assertEqual([e["outcome"] for e in events if e["kind"] == "specialization.end"],
                                 [selection, "primary"])
                self.assertEqual(events[-2]["outcome"], "pattern-mismatch")
            self.assertEqual(plain, output)
            err = tool("check", "--trace-specializations", "-", input="", ok=False)
            self.assertIn("requires --matrix", err)

        def test_semantic_matrix(self):
            source = ("template<class T> struct Cell; Cell<int> *p;\n"
                      "template<class U> struct Cell { U n; }; Cell<int> v;\n")
            plain = json.loads(tool("check", "--matrix", MODE, "-", input=source))
            result = json.loads(tool("check", "--matrix", MODE, "--trace-semantics",
                                     "-", input=source))
            for row in result["sources"][0]["modes"]:
                log = row.pop("semantics")
                self.assertEqual(log["standard"], row["standard"])
                self.assertEqual(log["draft"], row["draft"])
                self.assertFalse(log["truncated"])
                self.assertEqual(log["events"][0]["id"], 1)
                self.assertTrue(any(e["kind"] == "template.rebind" and
                                    e["entity_id"] == 1 for e in log["events"]))
                if row["standard"] == "future":
                    self.meta(log)
            self.assertEqual(result, plain)
            err = tool("check", "--trace-semantics", "-", input="", ok=False)
            self.assertIn("requires --matrix", err)

        def test_roundtrip(self):
            ir = tool("fe", MODE, "--target=vm", "-", input=SOURCE)
            self.meta(json.loads(ir))
            self.meta(json.loads(tool("opt", "--analyze", input=ir)))
            module = tool("opt", "-O2", input=ir)
            self.meta(json.loads(module))
            image = tool("codegen", "--link", "-o", "-", "-", input=module)
            self.meta(json.loads(image)["module"])
            result = json.loads(tool("vm", MODE, input=image))
            self.meta(result)
            self.assertEqual(result["result"], 42)
            wrong = tool("vm", "-std=c++26", "--json", input=image, ok=False)
            self.assertEqual(json.loads(wrong)["code"], "E.ir.dialect")

        def test_reject_incompatible(self):
            ir = tool("fe", MODE, "--target=vm", "-", input=SOURCE)
            for key, value in (("standard", "c++26"), ("base_draft", "n4950"),
                               ("proposals", ["P9999R0"]), ("proposals", None),
                               ("proposals", ["p1280r1"]),
                               ("proposals", ["P1280R0", "P1280R1"]),
                               ("proposals", ["P1280R2", "P1280R2"]),
                               ("base_standard", "c++20"), ("base_draft", None)):
                module = json.loads(ir)
                if value is None:
                    del module[key]
                else:
                    module[key] = value
                err = tool("opt", "--verify", "--json", input=json.dumps(module), ok=False)
                self.assertEqual(json.loads(err)["code"], "E.ir.dialect")
            with TemporaryDirectory() as tmp:
                future, current = Path(tmp) / "future.cfir", Path(tmp) / "current.cfir"
                future.write_text(ir)
                current.write_text(tool("fe", "-std=c++26", "--target=vm", "-", input="int x;"))
                for args in ((future, current), (current, future), ("-std=c++26", future)):
                    err = tool("", "--run", "--json", *args, ok=False)
                    self.assertEqual(json.loads(err)["code"], "E.ir.dialect")
    return Future
