import copy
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

        def test_union_image(self):
            source = """
union U { int a; int b; };
constexpr U one{.b = 42};
constexpr auto pointer = &one.a;
int main() { U v{5}; v.b=v.a; return *pointer; }
"""
            ir = json.loads(tool("fe", "--target=vm", "-", input=source))
            layout, = ir["unions"]
            self.assertEqual([f["name"] for f in layout["fields"]], ["a", "b"])
            objects = {d["name"]: d for d in ir["data"]}
            self.assertEqual(objects["one"]["active"][0]["index"], 1)
            self.assertEqual(objects["pointer"]["fixups"][0]["path"][0]["index"], 0)
            optimized = tool("opt", "-O2", "-", input=json.dumps(ir))
            self.assertEqual(json.loads(optimized)["unions"], ir["unions"])
            image = tool("codegen", "-o", "-", input=optimized)
            report = json.loads(tool("vm", "--json", input=image, ok=False))
            self.assertEqual(report["code"], "E.vm.ub.union")
            self.assertEqual(report["location"]["line"], 5)
            for item in ("layout", "path", "active", "prefix", "selector", "depth", "target"):
                with self.subTest(item=item):
                    bad = copy.deepcopy(ir)
                    obj = {d["name"]: d for d in bad["data"]}
                    code = bad["functions"][0]["code"]
                    if item == "layout":
                        bad["unions"].clear()
                    elif item == "path":
                        obj["pointer"]["fixups"][0]["path"][0]["index"] = -1
                    elif item == "active":
                        obj["one"]["active"][0]["offset"] = 9
                    elif item == "prefix":
                        bad["unions"][0]["fields"][0]["common"] = [0, 20]
                    elif item == "selector":
                        next(i for i in code if i["op"] == "union_field")["imm"] = 2
                    elif item == "depth":
                        next(i for i in code if i["op"] == "union_activate")["imm"] = -1
                    else:
                        bad["target"] = "x86_64-linux"
                    error = tool("opt", "--verify", "--json", input=json.dumps(bad), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")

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
