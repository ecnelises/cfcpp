import copy
import json
from pathlib import Path
import tempfile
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

        def test_batch_state(self):
            source = """extern "C" int getchar();
extern "C" int putchar(int);
int count;
extern "C" int next(int n) { return ++count + n; }
extern "C" int divide(int n) { ++count; return 84 / n; }
extern "C" int spin() { for (;;) {} }
extern "C" int echo() {
  int c, n = 0;
  while ((c = getchar()) >= 0) { putchar(c); ++n; }
  return n;
}
int main(int argc, char **argv) {
  return argc == 3 && argv[0][0] == 'p' ? argv[1][0] + argv[2][0] : argc;
}
"""
            requests = [
                {"id": "start", "entry": "next", "args": [41]},
                {"entry": "divide", "args": [0]},
                {"entry": "next", "args": [-1]},
                {"entry": "spin"},
                {"entry": "divide", "args": [2]},
                {"entry": "echo", "input": "a\n\0λ"},
                {"entry": "echo", "input_hex": "00ff800a"},
                {"entry": "echo"},
                {"id": 0, "argv": [" ", "\n"]},
                {"entry": "missing"},
                {"id": "end", "entry": "next", "args": [41]}
            ]
            data = "\n".join(map(json.dumps, requests))
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                path = root / "run.cpp"
                image = root / "run.cfvm"
                path.write_text(source)
                tool("", "-std=c++26", "--target=vm", path, "-o", image)
                flags = ("--batch", "--steps=1000", "--argv0=probe")
                compiled = tool("", "-std=c++26", "--run", *flags, path, input=data)
                replay = tool("vm", *flags, image, input=data)
                self.assertEqual(compiled, replay)
                rows = list(map(json.loads, replay.splitlines()))
                self.assertEqual(len(rows), len(requests))
                for i, (request, result) in enumerate(zip(requests, rows), 1):
                    self.assertEqual(result["format"], "cfcpp.vm.result/1")
                    self.assertEqual(result["line"], i)
                    self.assertEqual(result.get("id"), request.get("id"))
                    if i in (2, 4, 10):
                        self.assertEqual(result["status"], "error")
                        self.assertNotIn("result", result)
                        continue
                    self.assertEqual(result["status"], "ok")
                    self.assertEqual(result["standard"], "c++26")
                    self.assertNotIn("error", result)
                    self.assertGreater(result["steps"], 0)
                    self.assertLessEqual(result["steps"], 1000)
                self.assertEqual([r["result"] for r in rows if "result" in r],
                                 [42, 0, 42, 5, 4, 0, 42, 42])
                self.assertEqual([r["error"]["code"] for r in rows if "error" in r],
                                 ["E.vm.ub.division", "E.vm.limit", "E.vm.unresolved"])
                self.assertEqual(rows[1]["error"]["location"]["line"], 5)
                self.assertEqual(rows[5]["stdout"], "a\n\0λ")
                self.assertEqual(rows[6]["stdout_hex"], "00ff800a")
                self.assertNotIn("stdout", rows[6])
                self.assertEqual(rows[7]["stdout"], "")
                self.assertEqual(rows[0]["steps"], rows[-1]["steps"])
                raw = root / "binary"
                raw.write_bytes(bytes(range(256)))
                single = tool("vm", "--entry=echo", "--stdin=" + str(raw), image)
                self.assertEqual(json.loads(single)["stdout_hex"], raw.read_bytes().hex())

        def test_batch_protocol(self):
            loop = Path(__file__).parent / "ir/loop.json"
            invalid = [
                "", "[]", "{", '{"id":true}', '{"id":1,"id":1}', '{"args":null}',
                '{"entry":""}', '{"entry":3}', '{"argv":[0]}', '{"args":["1"]}',
                '{"args":[9223372036854775808]}', '{"input":42}', '{"input_hex":"1"}',
                '{"input_hex":"00","input":""}', '{"argv":["a\\u0000b"]}',
                '{"extra":1}', '{}\0', ' ' * (1 << 20) + '{}'
            ]
            good = '{"entry":"sum","args":[6]}'
            data = "\n".join([*invalid, good, "{}", '{"args":[9]}'])
            out = tool("vm", "--batch", "--entry=sum", loop, input=data)
            rows = list(map(json.loads, out.splitlines()))
            self.assertEqual(len(rows), len(invalid) + 3)
            for i, row in enumerate(rows[:len(invalid)], 1):
                self.assertEqual(row["line"], i)
                self.assertEqual(row["status"], "error")
                self.assertEqual(row["error"]["code"], "E.input")
            self.assertEqual(rows[-3]["result"], 21)
            self.assertEqual(rows[-2]["error"]["code"], "E.vm")
            self.assertEqual(rows[-1]["result"], 45)
            self.assertEqual(tool("vm", "--batch", loop, input=""), "")
            boundary = good.ljust(1 << 20)
            for end in ("\n", ""):
                output = tool("vm", "--batch", loop, input=boundary + end)
                self.assertEqual(json.loads(output)["result"], 21)
            for args in ((), ("-",), ("--arg=1", loop), ("--stdin=-", loop),
                         ("--input=x", loop), (loop, "--", "x"), ("--pretty", loop),
                         ("-o", "out", loop)):
                error = tool("vm", "--batch", *args, ok=False, input="")
                self.assertEqual(json.loads(error)["code"], "E.driver")
            error = tool("check", "--batch", "-", input="", ok=False)
            self.assertEqual(json.loads(error)["code"], "E.driver")

        def test_scheduled_threads(self):
            programs = Path(__file__).parent / "programs"
            for stem, answer in (("local_threads", 0), ("exception_threads", 0),
                                 ("scheduled_threads", 42), ("thread_limit", 42)):
                with self.subTest(stem=stem):
                    report = json.loads(tool("", "--run", "--json", "--steps=3000000",
                                             programs / f"{stem}.cpp"))
                    self.assertEqual(report["result"], answer)

        def test_thread_blocking(self):
            sleep = """#include <ctime>
extern "C" int nanosleep(const std::timespec *, std::timespec *);
extern "C" int clock_gettime(int, std::timespec *);
int main() {
  std::timespec pause{86400, 15}, a{}, b{};
  clock_gettime(1, &a);
  if (nanosleep(&pause, nullptr))
    return 1;
  clock_gettime(1, &b);
  return (b.tv_sec - a.tv_sec) * 1000000000LL + b.tv_nsec - a.tv_nsec >=
                 86400000000015LL
             ? 42
             : 1;
}
"""
            report = json.loads(tool("", "--run", "--json", "-", input=sleep))
            self.assertEqual(report["result"], 42)
            cycle = """extern "C" int pthread_create(unsigned long *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(unsigned long, void **);
extern "C" unsigned long pthread_self();
void *worker(void *p) {
  pthread_join(*static_cast<unsigned long *>(p), nullptr);
  return p;
}
int main() {
  unsigned long t, me = pthread_self();
  pthread_create(&t, nullptr, worker, &me);
  pthread_join(t, nullptr);
  return 1;
}
"""
            report = json.loads(tool("", "--run", "--json", "-", input=cycle, ok=False))
            self.assertEqual(report["code"], "E.vm.deadlock")
            self.assertEqual(report["location"]["line"], 12)
            self.assertIn((6, "thread 2 is joining thread 1"), [
                (note["location"]["line"], note["message"]) for note in report["notes"]
            ])

        def test_deadlock_call_sites(self):
            # Vary which user call blocks last, including the case in which
            # the main thread is only waiting for a worker to finish.
            source = """#include <atomic>
#include <thread>
std::atomic<int> a, b;
int main() {
  std::thread t([] {
    WORKER_DELAY
    b.wait(0);
  });
  MAIN_DELAY
  MAIN_WAIT
  t.join();
}
"""
            delay = "for (int i = 0; i < 4; ++i) std::this_thread::yield();"
            for worker, main, waits in [("", delay, True), (delay, "", True),
                                        ("", "", False)]:
                program = (source.replace("WORKER_DELAY", worker)
                           .replace("MAIN_DELAY", main)
                           .replace("MAIN_WAIT", "a.wait(0);" if waits else ""))
                for level in ("-O0", "-O2"):
                    with self.subTest(program=program, level=level):
                        report = json.loads(tool("", "--run", "--json", level, "-",
                                                 input=program, ok=False))
                        self.assertEqual(report["code"], "E.vm.deadlock")
                        self.assertEqual(report["location"]["file"], "-")
                        self.assertEqual(report["location"]["line"], 10 if waits else 7)
                        other = "thread 2 is waiting for notification" if waits else (
                            "thread 1 is joining thread 2")
                        self.assertIn(("-", 7 if waits else 11, other), [
                            (n["location"]["file"], n["location"]["line"], n["message"])
                            for n in report["notes"]
                        ])

        def test_wait_without_notifier(self):
            for source in [
                "#include <atomic>\nint main(){std::atomic<int> x(1);x.wait(1);}",
                "#include <latch>\nint main(){std::latch l(1);l.wait();}",
                "#include <semaphore>\nint main(){std::binary_semaphore s(0);s.acquire();}",
                "#include <barrier>\nint main(){std::barrier b(2);b.arrive_and_wait();}",
            ]:
                with self.subTest(source=source):
                    report = json.loads(tool("", "--run", "--json", "-", input=source, ok=False))
                    self.assertEqual(report["code"], "E.vm.deadlock")

        def test_thread_storage_image(self):
            source = ("thread_local int values[2] = {4, 41};"
                      "int main(){ return ++values[1]; }")
            module = json.loads(tool("", "--target=vm", "--emit-ir", "-", input=source))
            data = next(d for d in module["data"] if d["name"] == "values")
            self.assertTrue(data["thread_local"])
            text = tool("opt", "-O2", input=json.dumps(module))
            self.assertEqual(json.loads(tool("vm", input=text))["result"], 42)
            for fault in ("ordinary", "template", "empty", "function", "fixup", "external"):
                with self.subTest(fault=fault):
                    bad = copy.deepcopy(module)
                    var = next(d for d in bad["data"] if d["name"] == "values")
                    code = next(f for f in bad["functions"] if f["name"] == "main")["code"]
                    addr = next(op for op in code if op["op"] == "thread_addr")
                    if fault == "ordinary":
                        addr["op"] = "addr"
                    elif fault == "template":
                        var["thread_local"] = False
                    elif fault == "empty":
                        var["bytes"] = ""
                    elif fault == "function":
                        addr["symbol"] = "main"
                    elif fault == "fixup":
                        bad["data"].append(dict(name="ptr", align=8, bytes="00" * 8,
                                                fixups=[dict(offset=0, symbol="values")]))
                    else:
                        bad["data"].remove(var)
                        code.insert(0, dict(id=1+max(op.get("id", 0) for op in code),
                                            op="addr", type="ptr", symbol="values"))
                    error = tool("opt", "--verify", "--json", input=json.dumps(bad), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")

        def test_string_terminator_policy(self):
            # [expr.const.core] The implementation may reject a violation
            # of a library precondition during constant evaluation.
            source = """#include <string>
constexpr bool check() {
  std::string s = "x";
  s[1] = 'j';
  return true;
}
static_assert(check());
"""
            for year in (20, 23, 26):
                with self.subTest(year=year):
                    report = json.loads(tool("check", f"-std=c++{year}", "--json",
                                             "-", input=source, ok=False))
                    self.assertEqual(report["code"], "E.constexpr")
                    self.assertEqual((report["location"]["line"], report["location"]["column"]), (4, 8))
                    self.assertIn("terminator", report["message"])

        def test_embedded_base_stride(self):
            source = """struct Root { int x = 39; };
struct Arm : virtual Root { int y = 3; };
struct Top : virtual Arm {};
constexpr Top objects[2]{};
constexpr const Arm *first = &objects[1];
constexpr const Arm *last = first + 1;
int main() { return (last - first == 1) ? first->x + (last - 1)->y : 0; }
"""
            ir = json.loads(tool("fe", "-std=c++26", "--target=vm", "-", input=source))

            def fixups(image):
                objects = {d["name"]: d for d in image["data"]}
                return [objects[key]["fixups"][0] for key in ("first", "last")]

            first, last = fixups(ir)
            self.assertEqual(first["lo"], first["addend"])
            self.assertEqual(first["base_stride"], last["base_stride"])
            self.assertEqual(first["hi"], last["hi"])
            self.assertGreater(last["addend"], last["hi"])
            self.assertEqual(last["addend"] - first["addend"], first["base_stride"])
            for level in ("-O0", "-O2"):
                with self.subTest(level=level):
                    optimized = tool("opt", level, "-", input=json.dumps(ir))
                    self.assertEqual(fixups(json.loads(optimized)), [first, last])
                    image = tool("codegen", "-o", "-", input=optimized)
                    self.assertEqual(json.loads(tool("vm", "-", input=image))["result"], 42)
            for patch in (dict(base_stride=0), dict(base_stride=-1),
                          dict(base_stride=last["hi"] - last["lo"]),
                          dict(addend=last["lo"] + 1), dict(addend=last["addend"] + 1),
                          dict(hi=-1), dict(lo=-1), dict(rva=True)):
                with self.subTest(patch=patch):
                    bad = copy.deepcopy(ir)
                    fixups(bad)[1].update(patch)
                    error = tool("opt", "--verify", "--json", "-", input=json.dumps(bad), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")

        def test_partial_union_image(self):
            source = """#include <memory>
union U { int previous; int items[4]; };
constexpr U table = [] {
  U u;
  std::start_lifetime(u.items);
  std::construct_at(u.items + 1, 40);
  u.items[2] = 2;
  return u;
}();
int main() { return table.items[0]; }
"""
            ir = json.loads(tool("fe", "-std=c++26", "--target=vm", "-", input=source))
            layout = next(u for u in ir["unions"] if u["type"] == "U")
            self.assertEqual(layout["fields"][1]["element_size"], 4)
            data = next(d for d in ir["data"] if d["name"] == "table")
            self.assertEqual(data["inactive"], "01" * 4 + "00" * 8 + "01" * 4)
            for level in ("-O0", "-O2"):
                with self.subTest(level=level):
                    optimized = tool("opt", level, "-", input=json.dumps(ir))
                    result = next(d for d in json.loads(optimized)["data"] if d["name"] == "table")
                    self.assertEqual(result["inactive"], data["inactive"])
                    image = tool("codegen", "-o", "-", input=optimized)
                    report = json.loads(tool("vm", "--json", input=image, ok=False))
                    self.assertEqual(report["code"], "E.vm.ub.lifetime")
                    self.assertEqual(report["location"]["line"], 10)
            for key, value in (("element_size", -4), ("element_size", 3),
                               ("inactive", "01"), ("inactive", "ff" * 16)):
                with self.subTest(key=key, value=value):
                    obj = data if key == "inactive" else layout["fields"][1]
                    old, obj[key] = obj[key], value
                    error = tool("opt", "--verify", "--json", input=json.dumps(ir), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")
                    obj[key] = old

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

        def test_bit_fields(self):
            text = """
struct Bits { unsigned low : 3; int high : 6; };
int main() { Bits b; b.high = -2; b.low = 1; return 39 + b.low - b.high; }
"""
            ir = json.loads(tool("fe", "--target=vm", "-", input=text))
            code = ir["functions"][0]["code"]
            for op in ("load_bits", "store_bits"):
                matches = [(i["imm"], i.get("extra", 0)) for i in code if i["op"] == op]
                self.assertIn((6, 3), matches)
                self.assertIn((3, 0), matches)
                for change in (dict(imm=0), dict(imm=-1), dict(imm=33),
                               dict(extra=-1), dict(imm=8, extra=25), dict(args=[])):
                    with self.subTest(op=op, change=change):
                        bad = copy.deepcopy(ir)
                        ins = next(i for i in bad["functions"][0]["code"] if i["op"] == op)
                        ins.update(change)
                        error = tool("opt", "--verify", "--json", input=json.dumps(bad), ok=False)
                        self.assertEqual(json.loads(error)["code"], "E.ir.verify")
            optimized = tool("opt", "-O2", "-", input=json.dumps(ir))
            self.assertEqual(json.loads(tool("vm", "--json", input=optimized))["result"], 42)
            native = json.loads(tool("fe", "--target=x86_64-linux", "-", input=text))
            ops = {i["op"] for i in native["functions"][0]["code"]}
            self.assertTrue({"and", "or", "shl", "shr"} <= ops)
            self.assertFalse({"load_bits", "store_bits"} & ops)

        def test_union_bit_prefix(self):
            text = """
struct A { unsigned x : 3, y : 6; };
struct B { unsigned head : 3, tail : 5; };
union Both { A a; B b; };
int main() { Both u{{2, 7}}; return u.b.tail; }
"""
            ir = json.loads(tool("fe", "--target=vm", "-", input=text))
            field = ir["unions"][0]["fields"][1]
            self.assertEqual(field["common"][0], 0)
            self.assertEqual(field["common_tail"][0], 3)
            image = tool("codegen", "-O2", "-o", "-", input=json.dumps(ir))
            report = json.loads(tool("vm", "--json", input=image, ok=False))
            self.assertEqual(report["code"], "E.vm.ub.union")
            for tail in ([-1, 0], [8, 0], [3], [0, 0, 0]):
                with self.subTest(tail=tail):
                    field["common_tail"] = tail
                    error = tool("opt", "--verify", "--json", input=json.dumps(ir), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")

        def test_const_lifetime(self):
            source = """
struct Bits {
  unsigned low : 3;
  mutable unsigned cache : 5;
  unsigned high : 3;
};
constexpr Bits global{3, 0, 7};
int main() {
  const Bits local{1, 0, 0};
  ++local.cache;
  global.cache = local.cache;
  const_cast<Bits&>(global).high = 3;
  return 0;
}
"""
            ir = json.loads(tool("fe", "--target=vm", "-", input=source))
            data = next(obj for obj in ir["data"] if obj["name"] == "global")
            self.assertTrue(data["readonly"])
            self.assertEqual(data["mutable_bits"], "f8000000")
            code = next(f["code"] for f in ir["functions"] if f["name"] == "main")
            freeze = next(i for i in code if i["op"] == "freeze" and len(i["args"]) == 2)
            optimized = tool("opt", "-O2", "-", input=json.dumps(ir))
            image = tool("codegen", "-o", "-", input=optimized)
            result = json.loads(tool("vm", "--json", input=image, ok=False))
            self.assertEqual((result["code"], result["location"]["line"]), ("E.vm.ub.const", 12))
            for obj, field, value in [(data, "mutable_bits", "ff"), (data, "readonly", False),
                                      (freeze, "imm", 2), (freeze, "imm", 1),
                                      (freeze, "args", [])]:
                with self.subTest(field=field, value=value):
                    saved = obj.copy()
                    obj[field] = value
                    error = tool("opt", "--verify", "--json", input=json.dumps(ir), ok=False)
                    self.assertEqual(json.loads(error)["code"], "E.ir.verify")
                    obj.clear()
                    obj.update(saved)

        def test_integer_rules(self):
            for ty in ("i32", "u32"):
                code = [("const", ty, [], dict(imm=2**31 - 1 if ty == "i32" else 2**32 - 1)),
                        ("const", ty, [], dict(imm=1)), ("add", ty, [2, 3])]
                self.run_program(code, "ub.overflow" if ty == "i32" else None)
            self.run_program([("div", "i32", [1, 1])], "ub.division")
            self.run_program([("const", "i32", [], dict(imm=32)), ("shl", "i32", [1, 2])], "ub.shift")

        def test_packed(self):
            start = [("alloc", "ptr", [], dict(imm=8, extra=8)),
                     ("const", "i64", [], dict(imm=1)), ("add", "ptr", [2, 3]),
                     ("packed", "ptr", [4], dict(imm=1)), ("store", None, [5, 1])]
            self.run_program(start + [("load", "i32", [5])])
            self.run_program(start + [("packed", "ptr", [5], dict(imm=2)),
                                      ("load", "i32", [7])])
            # Keep the original pointer, atomics and extent checks strict.
            self.run_program(start + [("load", "i32", [4])], "ub.alignment")
            self.run_program(start + [("atomic_load", "i32", [5])], "ub.alignment")
            self.run_program(start + [("load", "i64", [5])], "ub.bounds")
            self.run_program(start + [("end", None, [2]), ("load", "i32", [5])],
                             "ub.lifetime")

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
