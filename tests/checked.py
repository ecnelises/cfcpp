import json
import unittest


def make_checked(tool):
    class Checked(unittest.TestCase):
        def run_program(self, instructions, trap=None, year=23):
            loc = dict(file="check.cpp", line=13, column=7)
            code = [dict(op="const", type="i32", id=1, imm=0)]
            for i, (op, ty, args, *extras) in enumerate(instructions, 2):
                ins = dict(op=op, args=args, loc=loc)
                if ty:
                    ins.update(type=ty, id=i)
                if extras:
                    ins.update(extras[0])
                code.append(ins)
            code.append(dict(op="ret", args=[1]))
            m = {"format": "cfcpp.ir/1", "target": "vm", "standard": f"c++{year}",
                 "functions": [{"name": "main", "params": [], "return": "i32", "code": code}]}
            image = tool("codegen", "-O2", "-o", "-", input=json.dumps(m))
            self.assertEqual(json.loads(image)["format"], "cfcpp.vm/1")
            report = json.loads(tool("vm", "--json", input=image, ok=not trap))
            if trap:
                self.assertEqual(report["code"], "E.vm." + trap)
                self.assertEqual(report["location"], loc)
            else:
                self.assertEqual(report["result"], 0)

        def test_integer_rules(self):
            for ty in ("i32", "u32"):
                code = [("const", ty, [], dict(imm=2**31 - 1 if ty == "i32" else 2**32 - 1)),
                        ("const", ty, [], dict(imm=1)), ("add", ty, [2, 3])]
                self.run_program(code, "ub.overflow" if ty == "i32" else None)
            self.run_program([("div", "i32", [1, 1])], "ub.division")
            self.run_program([("const", "i32", [], dict(imm=32)), ("shl", "i32", [1, 2])], "ub.shift")

        def test_pointers(self):
            allocate = ("alloc", "ptr", [], dict(imm=8, extra=8))
            for distance, error in [(1, "alignment"), (8, "bounds"), (9, "bounds")]:
                p = [allocate, ("const", "i64", [], dict(imm=distance)), ("add", "ptr", [2, 3])]
                if distance == 8:
                    self.run_program(p)
                self.run_program(p + [("load", "i32", [4])], "ub." + error)
            self.run_program([allocate, allocate, ("distance", "i64", [2, 3])], "ub.pointer-difference")
            self.run_program([allocate, ("end", None, [2]), ("load", "i32", [2])], "ub.lifetime")
            self.run_program([allocate, ("freeze", None, [2]), ("store", None, [2, 1])], "ub.const")
            self.run_program([allocate, ("call", None, [2], dict(symbol="free"))], "ub.deallocation")
            self.run_program([allocate, ("load", "i32", [2])], "ub.uninitialized")
            self.run_program([allocate, ("load", "i32", [2])], "erroneous.uninitialized", 26)
            self.run_program([("const", "ptr", []), ("load", "i32", [2])], "ub.null")
            self.run_program([allocate, ("bounds", "ptr", [2], dict(imm=4)),
                              ("const", "i64", [], dict(imm=5)), ("add", "ptr", [3, 4])], "ub.bounds")

    return Checked
