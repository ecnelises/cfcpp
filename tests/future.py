"""The opt-in experiment is distinct from each language edition in every tool."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest


MODE = "-std=future"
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
            self.assertEqual(json.loads(tool("", "--list-proposals")),
                             {"format": "cfcpp.proposals/1", **META})
            for args in (("--proposal=P9999R0",), ("--proposal", "p9999r0", MODE),
                         (MODE, "--proposal=P9999R0", "-std=c++26"), (MODE, "--proposal=")):
                with self.subTest(args=args):
                    err = json.loads(tool("", "--json", *args, "-", input="", ok=False))
                    self.assertEqual(err["code"], "E.driver.proposal")
                    self.assertIn("unavailable" if args[-1] == MODE or args[-1] == "--proposal="
                                  else "require", err["message"])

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
