"""Verify object layout and, with lld/qemu-user, cross-link and execute IR."""
from pathlib import Path
import json
import shutil
import struct
import subprocess
import tempfile
import unittest
import importlib.util

TARGETS = {"x86_64-linux": 62, "aarch64-linux": 183, "riscv64-linux": 243,
           "x86_64-windows-gnu": 0x8664, "x86_64-windows-msvc": 0x8664,
           "aarch64-windows": 0xaa64, "aarch64-darwin": 0x100000c}


def host_target(tool):
    return json.loads(tool("", "--version", "--json"))["host"]


def runs_natively(host, target):
    return target == host or (host == "x86_64-windows-gnu" and target == "x86_64-windows-msvc")


def linker_for(target, host):
    if "-windows" in target:
        return "link.exe" if "-windows" in host else "lld-link"
    if target == host:
        return "ld"
    if target.endswith("linux"):
        return "ld.lld"
    return "ld64.lld"


def exercise():
    """Calls, stack arguments, mixed floating arithmetic, memory and relocations."""
    i, code = 0, []

    def op(name, ty=None, *args, **kw):
        nonlocal i
        ins = dict(op=name, args=list(args), **kw)
        if ty:
            i += 1
            ins.update(id=i, type=ty)
        code.append(ins)
        return i

    def num(x, t="i32"):
        if t == "f64":
            x, = struct.unpack("<q", struct.pack("<d", x))
        return op("const", t, imm=x)

    def cast(x, t="i32"):
        return op("cast", t, x)

    params = ["i32", "f64"] * 10
    total = num(0)
    for j, ty in enumerate(params):
        total = op("add", "i32", total, cast(op("arg", ty, imm=j)))
    op("ret", None, total)
    fn = dict(name="mix", params=params, code=code, **{"return": "i32"})

    i, code = 0, []
    values = [num(j + 1, ty) for j, ty in enumerate(params)]
    answer = op("call", "i32", *values, symbol="mix")
    fp = op("addr", "ptr", symbol="mix")
    answer = op("add", "i32", answer, op("indirect", "i32", fp, *values))
    data = op("load", "ptr", op("addr", "ptr", symbol="ref"))
    buf = op("alloc", "ptr", imm=8192, extra=16)
    op("fill", None, buf, num(12, "u8"), imm=8192)
    ptr = op("add", "ptr", buf, num(8000, "i64"))
    op("copy", None, ptr, data, imm=4)
    answer = op("sub", "i32", answer, op("load", "i32", ptr))
    answer = op("add", "i32", answer, cast(op("load", "u8", buf)))
    for ty in ("f32", "f64"):
        lhs, rhs = cast(num(-20), ty), cast(num(4), ty)
        for kind in ["add", "sub", "div", "mul", "eq", "ne", "gt", "le", "ge", "lt"]:
            v = op(kind, ty if len(kind) == 3 else "bool", lhs, rhs)
            answer = op("add", "i32", answer, cast(v))
    op("ret", None, answer)
    main = dict(name="main", params=[], code=code, **{"return": "i32"})
    return {"format": "cfcpp.ir/1", "functions": [fn, main], "data": [
        dict(name="payload", bytes="23000000", align=4, readonly=True, local=True),
        dict(name="ref", bytes="0000000000000000", align=8,
             fixups=[dict(offset=0, symbol="payload")])
    ]}


def x64_saved_arguments(target, count, local=0):
    """Reuse incoming integers across a call, including the fifth (stack) argument."""
    code = [dict(op="arg", id=i+1, imm=i, type="u64") for i in range(count)]
    if local:
        code.append(dict(op="alloc", id=count+1, type="ptr", imm=local, extra=16))
    result = count + 2
    code.append(dict(op="call", id=result, type="u64", symbol="inspect_saved"))
    for _ in range(3):
        for i in range(count):
            code.append(dict(op="add", id=result+1, type="u64", args=[result, i+1]))
            result += 1
    code.append(dict(op="ret", args=[result]))
    fn = {"name": "keep_arguments", "return": "u64", "params": ["u64"] * count, "code": code}
    return json.dumps(dict(format="cfcpp.ir/1", target=target, functions=[fn]))


def large_coff(target, count):
    """One weak function, its unwind records, and enough COMDAT data to cross the limit."""
    code = [dict(op="addr", symbol="payload", type="ptr", id=1),
            dict(op="load", type="i32", args=[1], id=2),
            dict(op="ret", args=[2])]
    fn = {"name": "answer", "return": "i32", "weak": True, "params": [], "code": code}
    # Three primary sections, the function, .xdata, .pdata and payload.
    data = [dict(name=f"cell{i}", bytes="00", align=1, weak=True)
            for i in range(count - 7)]
    data.append(dict(name="payload", bytes="2a000000", align=4, weak=True))
    return json.dumps(dict(format="cfcpp.ir/1", target=target, functions=[fn], data=data),
                      separators=(",", ":"))


def block_transfers():
    """Compare every byte, including guard regions, against a snapshot copy."""
    code = []

    def op(name, ty=None, *args, **kw):
        ins = dict(op=name, args=list(args), **kw)
        if ty:
            ins.update(type=ty, id=len(code) + 1)
        code.append(ins)
        return len(code)

    start = op("addr", "ptr", symbol="storage")
    expected = op("addr", "ptr", symbol="expected")
    pattern = op("load", "u8", start)
    zero = op("const", "u8", imm=0)

    def at(offset):
        return op("add", "ptr", start, op("const", "i64", imm=offset))

    before = bytearray([0xa6])
    after = before.copy()
    for n in (1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 23, 29, 31, 32, 33,
              47, 48, 49, 63, 64, 65, 79, 80, 81, 127, 128, 129, 257):
        for delta in (-3, -1, 0, 1, 3, n + 1):
            payload = bytes((37 * k + 13) % 256 for k in range(n + abs(delta) + 9))
            source = len(before) + 4 + max(0, -delta)
            dest = source + delta
            before.extend(payload)
            after.extend(payload)
            after[dest:dest+n] = before[source:source+n]
            op("copy", None, at(dest), at(source), imm=n)
        for value, byte in ((zero, 0), (pattern, before[0])):
            dest = len(before) + 1
            before.extend(b"!" * (n + 3))
            after.extend(b"!" + bytes([byte]) * n + b"!!")
            op("fill", None, at(dest), value, imm=n)

    cursor = op("alloc", "ptr", imm=8, extra=8)
    op("store", None, cursor, op("const", "i64", imm=0))
    op("label", imm=1)
    pos = op("load", "i64", cursor)
    actual = op("load", "u8", op("add", "ptr", start, pos))
    wanted = op("load", "u8", op("add", "ptr", expected, pos))
    op("branch", None, op("eq", "bool", actual, wanted), imm=2, extra=3)
    op("label", imm=2)
    step = op("add", "i64", pos, op("const", "i64", imm=1))
    op("store", None, cursor, step)
    end = op("const", "i64", imm=len(before))
    op("branch", None, op("lt", "bool", step, end), imm=1, extra=4)
    op("label", imm=3)
    op("ret", None, op("const", "i32", imm=1))
    op("label", imm=4)
    op("ret", None, op("const", "i32", imm=42))
    main = dict(name="main", params=[], code=code, **{"return": "i32"})
    return {"format": "cfcpp.ir/1", "functions": [main], "data": [
        dict(name="storage", bytes=before.hex(), align=1),
        dict(name="expected", bytes=after.hex(), align=1, readonly=True)
    ]}


def make_suite(tool, loop):
    class Backend(unittest.TestCase):
        def test_machine_types(self):
            with tempfile.TemporaryDirectory() as tmp:
                for name, machine in TARGETS.items():
                    with self.subTest(name=name):
                        module = exercise()
                        module["target"] = name
                        obj = Path(tmp) / "input.o"
                        tool("codegen", "-o", obj, input=json.dumps(module))
                        binary = obj.read_bytes()
                        if name.endswith("linux"):
                            self.assertEqual(binary[:6], b"\x7fELF\x02\x01")
                            self.assertEqual(struct.unpack_from("<H", binary, 18)[0], machine)
                        elif "-windows" in name:
                            self.assertEqual(struct.unpack_from("<H", binary)[0], machine)
                        else:
                            self.assertEqual(struct.unpack_from("<II", binary), (0xfeedfacf, machine))

        def test_ir_label_width(self):
            # Remap all three loop labels to the upper end of the int
            # range, including both directions of the conditional edge.
            module = json.loads(loop.read_text())
            code = module["functions"][0]["code"]
            for inst in code:
                if inst["op"] in ("label", "jump", "branch"):
                    inst["imm"] = (1 << 31) - inst["imm"]
                if inst["op"] == "branch":
                    inst["extra"] = (1 << 31) - inst["extra"]
            self.assertEqual(json.loads(tool("vm", input=json.dumps(module)))["result"], 45)
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "loop.o"
                for name in (*TARGETS, "wasm64"):
                    with self.subTest(name=name):
                        tool("codegen", "-o", obj, input=json.dumps(module | dict(target=name)))
                        self.assertGreater(obj.stat().st_size, 0)

            # Reject out-of-range immediates even when their low bits
            # match an existing label.
            for op in ("label", "jump", "branch"):
                inst = next(i for i in code if i["op"] == op)
                original = inst["imm"]
                for high in (-1, 1):
                    with self.subTest(op=op, high=high):
                        inst["imm"] = original + (high << 32)
                        error = tool("opt", "--verify", input=json.dumps(module), ok=False)
                        self.assertIn("invalid label", error)
                inst["imm"] = original

        def test_vectorcall_ir(self):
            callee = {"name": "sink", "vectorcall": True, "params": [],
                      "return": "void", "code": [dict(op="ret")]}
            code = [dict(op="arg", id=1, type="ptr", imm=0),
                    dict(op="call", symbol="sink", vectorcall=True),
                    dict(op="indirect", args=[1], vectorcall=True),
                    dict(op="ret")]
            caller = {"name": "call", "params": ["ptr"], "return": "void", "code": code}
            module = dict(format="cfcpp.ir/1", functions=[callee, caller])
            for abi in ("gnu", "msvc"):
                target = "x86_64-windows-" + abi
                data = json.dumps(module | dict(target=target))
                output = json.loads(tool("opt", "-O0", "-", input=data))
                self.assertTrue(output["functions"][0]["vectorcall"])
                calls = output["functions"][1]["code"]
                self.assertEqual([i["op"] for i in calls if i.get("vectorcall")],
                                 ["call", "indirect"])
                with tempfile.TemporaryDirectory() as tmp:
                    obj = Path(tmp) / "both.obj"
                    tool("codegen", "-o", obj, input=data)
                    self.assertEqual(obj.read_bytes()[:2], b"\x64\x86")
            for target in ("vm", "x86_64-linux", "aarch64-windows"):
                error = tool("opt", "--verify", "-", input=json.dumps(module | dict(target=target)),
                             ok=False)
                self.assertIn("vectorcall", error)
            for index, field in ((-1, dict(vectorcall=False)), (-1, dict(variadic=True)),
                                 (0, dict(vectorcall=True)), (1, dict(vectorcall=False)),
                                 (2, dict(extra=1))):
                bad = json.loads(data)
                fn, client = bad["functions"]
                (fn if index < 0 else client["code"][index]).update(field)
                error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                self.assertRegex(error, "vectorcall|calling convention mismatch")

        def test_vectorcall_aggregate_ir(self):
            # The first CFIR argument supplies a destination for the two
            # output registers. Only the second argument consumes a slot.
            shapes = [dict(param=0, element="f64", count=2, result=True),
                      dict(param=1, element="f32", count=3)]
            callee = dict(name="convert", params=["ptr", "ptr"], vectorcall=True,
                          hvas=shapes, code=[dict(op="arg", type="ptr", id=1, imm=0),
                                             dict(op="ret", args=[1])])
            callee["return"] = "ptr"
            call = dict(op="call", symbol="convert", args=[1, 2], type="ptr", id=3,
                        vectorcall=True, hvas=shapes)
            code = [dict(op="arg", type="ptr", id=1, imm=0),
                    dict(op="arg", type="ptr", id=2, imm=1), call, dict(op="ret")]
            caller = {"name": "use", "return": "void", "params": ["ptr", "ptr"], "code": code}
            module = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc",
                          functions=[callee, caller])
            data = json.dumps(module)
            result = json.loads(tool("opt", "-O2", "-", input=data))
            self.assertEqual(result["functions"][0]["hvas"], shapes)
            self.assertEqual(result["functions"][1]["code"][2]["hvas"], shapes)
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "test.obj"
                tool("codegen", "-o", obj, input=data)
                self.assertEqual(obj.read_bytes()[:2], b"\x64\x86")
            for update in (dict(count=0), dict(count=5), dict(element="i64"),
                           dict(param=-1), dict(param=0), dict(param=2), dict(result=True)):
                for fn in (True, False):
                    with self.subTest(update=update, function=fn):
                        bad = json.loads(data)
                        provider, client = bad["functions"]
                        node = provider if fn else client["code"][2]
                        node["hvas"][1].update(update)
                        error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                        self.assertIn("vectorcall", error)
            for update in (dict(vectorcall=False), dict(hvas=shapes[:1]),
                           dict(hvas=[shapes[0], shapes[1] | {"count": 2}])):
                bad = json.loads(data)
                bad["functions"][1]["code"][2].update(update)
                error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                self.assertRegex(error, "vectorcall|calling convention mismatch")

        def test_windows_simd_result_ir(self):
            # A register result has a CFIR destination even without
            # __vectorcall. The physical parameter list starts after it.
            args = [dict(op="arg", type="ptr", id=i + 1, imm=i) for i in range(2)]
            callee = {"name": "pass", "params": ["ptr", "ptr"], "return": "ptr",
                      "code": args + [dict(op="ret", args=[2])]}
            call = dict(op="call", symbol="pass", args=[1, 2], type="ptr", id=3)
            caller = {"name": "use", "params": ["ptr", "ptr"], "return": "void",
                      "code": args + [call, dict(op="ret")]}
            module = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc",
                          functions=[callee, caller])
            for width in (16, 32, 64):
                callee["simd_result"] = call["simd_result"] = width
                data = json.dumps(module)
                result = json.loads(tool("opt", "-O0", "-", input=data))
                provider, client = result["functions"]
                self.assertEqual(provider["simd_result"], width)
                self.assertNotIn("vectorcall", provider)
                self.assertEqual(client["code"][2]["simd_result"], width)
                with tempfile.TemporaryDirectory() as tmp:
                    obj = Path(tmp) / "vectors.obj"
                    tool("codegen", "-o", obj, input=data)
                    self.assertEqual(obj.read_bytes()[:2], b"\x64\x86")
            for update in (dict(simd_result=0), dict(simd_result=-1), dict(simd_result=48),
                           dict(vectorcall=True), dict(hvas=[]), dict(simd_result=16)):
                for index in (0, 1):
                    with self.subTest(update=update, index=index):
                        bad = json.loads(data)
                        provider, client = bad["functions"]
                        (provider if index == 0 else client["code"][2]).update(update)
                        error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                        self.assertRegex(error, "vectorcall|calling convention mismatch")

        def test_vectorcall_simd_ir(self):
            shapes = [dict(param=0, element="void", count=2, vector_bytes=16),
                      dict(param=1, element="void", count=1, vector_bytes=32, positional=True)]
            args = [dict(op="arg", type="ptr", id=i + 1, imm=i) for i in range(2)]
            code = args + [dict(op="ret")]
            callee = {"name": "vectors", "params": ["ptr", "ptr"], "return": "void",
                      "vectorcall": True, "hvas": shapes, "code": code}
            module = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=[callee])
            data = json.dumps(module)
            result = json.loads(tool("opt", "-O0", "-", input=data))
            self.assertEqual(result["functions"][0]["hvas"], shapes)
            for update in (dict(element="f64"), dict(count=2), dict(vector_bytes=8),
                           dict(vector_bytes=0), dict(vector_bytes=128)):
                with self.subTest(update=update):
                    bad = json.loads(data)
                    bad["functions"][0]["hvas"][1].update(update)
                    error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                    self.assertIn("vectorcall", error)

        def test_coff_definition_sections(self):
            # Number of contributions, COFF selection policy and unwind associations.
            code = [dict(op="const", type="i32", id=1, imm=42), dict(op="ret", args=[1])]
            # A returned literal needs no stack on x64. Repeat every section
            # combination with a real, volatile local and a 16-byte frame.
            local = [dict(op="alloc", type="ptr", id=1, imm=4, extra=4),
                     dict(op="const", type="i32", id=2, imm=42),
                     dict(op="store", args=[1, 2], volatile=True),
                     dict(op="load", type="i32", id=3, args=[1], volatile=True),
                     dict(op="ret", args=[3])]
            data = [dict(name="global", bytes="01", align=1),
                    dict(name="private", bytes="02", align=1, readonly=True, local=True),
                    dict(name="common", bytes="03", align=1, weak=True)]
            f, d = "-ffunction-sections", "-fdata-sections"
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "group.obj"
                for target, body, size in (("x86_64-windows-gnu", code, 0),
                                           ("x86_64-windows-msvc", code, 0),
                                           ("x86_64-windows-gnu", local, 16),
                                           ("x86_64-windows-msvc", local, 16),
                                           ("aarch64-windows", code, 0)):
                    fn = {"return": "i32", "params": [], "code": body}
                    functions = [dict(fn, name="exported"), dict(fn, name="internal", local=True),
                                 dict(fn, name="shared", weak=True)]
                    module = json.dumps(dict(format="cfcpp.ir/1", target=target,
                                             functions=functions, data=data))
                    for flags, text, globals_ in (([f], 2, 0), ([d], 0, 2), ([d, f], 2, 2),
                                                  ([f, d, "-fno-function-sections",
                                                    "-fno-data-sections"], 0, 0)):
                        with self.subTest(target=target, flags=flags, frame=size):
                            tool("codegen", *flags, "-o", obj, input=module)
                            image = obj.read_bytes()
                            start, count = struct.unpack_from("<II", image, 8)
                            selections = {}
                            index = 0
                            while index < count:
                                pos = start + 18 * index
                                section, kind, aux = struct.unpack_from("<H2xBB", image, pos+12)
                                if kind == 3 and aux == 1:
                                    name = image[pos:pos+8].rstrip(b"\0")
                                    parent, policy = struct.unpack_from("<HB", image, pos+18+12)
                                    selections[section] = (name, parent, policy)
                                index += 1 + aux
                            strong = [name for name, _, sel in selections.values() if sel == 1]
                            self.assertEqual(strong.count(b".text"), text)
                            self.assertEqual(strong.count(b".data") + strong.count(b".rdata"), globals_)
                            self.assertCountEqual([n for n, _, s in selections.values() if s == 2],
                                                  [b".text", b".data"])
                            if target.startswith("x86_64"):
                                self.check_unwind(image, [size] * 3)
                                for number, (name, _, policy) in selections.items():
                                    if name == b".text" and policy in (1, 2):
                                        linked = [n for n, parent, sel in selections.values()
                                                  if sel == 5 and parent == number]
                                        self.assertCountEqual(linked, [b".pdata", b".xdata"])
                error = tool("", "--target=x86_64-windows-msvc", "-S", f, "-", "-o", "-",
                             input="int answer() { return 42; }", ok=False)
                self.assertIn("E.driver.sections", error)

        def test_coff_library_fallback(self):
            normal = {"name": "ordinary", "weak": True, "params": [], "return": "void",
                      "code": [dict(op="ret")]}
            fallback = normal | dict(name="optional", library_fallback=True)
            module = dict(format="cfcpp.ir/1", functions=[normal, fallback])
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "weak.obj"
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc", "aarch64-windows"):
                    with self.subTest(target=target):
                        ir = json.dumps(module | dict(target=target))
                        optimized = tool("opt", "-O2", "-", input=ir)
                        self.assertTrue(json.loads(optimized)["functions"][1]["library_fallback"])
                        tool("codegen", "-o", obj, input=optimized)
                        image = obj.read_bytes()
                        start, count = struct.unpack_from("<II", image, 8)
                        modes = {}
                        index = 0
                        while index < count:
                            pos = start + 18 * index
                            kind, aux = image[pos+16:pos+18]
                            if kind == 105:  # IMAGE_SYM_CLASS_WEAK_EXTERNAL
                                self.assertEqual(aux, 1)
                                default, search = struct.unpack_from("<II", image, pos + 18)
                                self.assertEqual(default, index + 2)
                                modes[image[pos:pos+8].rstrip(b"\0")] = search
                            index += 1 + aux
                        self.assertEqual(modes, {b"ordinary": 3, b"optional": 2})
            for target, weak in (("x86_64-windows-msvc", False), ("x86_64-linux", True),
                                 ("aarch64-darwin", True), ("vm", True)):
                with self.subTest(target=target, weak=weak):
                    bad = module | dict(target=target, functions=[fallback | dict(weak=weak)])
                    error = tool("opt", "--verify", "-", input=json.dumps(bad), ok=False)
                    self.assertIn("E.ir.verify", error)
                    self.assertIn("library fallback", error)

        def test_coff_section_limits(self):
            cases = [(0xfeff, "x86_64-windows-gnu"), (0xff00, "x86_64-windows-msvc"),
                     (0x10003, "x86_64-windows-gnu")]
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "large.obj"
                for count, target in cases:
                    with self.subTest(count=count):
                        tool("codegen", "-o", obj, input=large_coff(target, count))
                        image = obj.read_bytes()
                        big = count > 0xfeff
                        if big:
                            self.assertEqual(struct.unpack_from("<4H", image), (0, 0xffff, 2, 0x8664))
                            self.assertEqual(image[12:28].hex(), "c7a1bad1eebaa94baf20faf66aa4dcb8")
                            self.assertEqual(struct.unpack_from("<I", image, 44)[0], count)
                        else:
                            self.assertEqual(struct.unpack_from("<HH", image), (0x8664, count))
                        header, width = (56, 20) if big else (20, 18)
                        start, n = struct.unpack_from("<II", image, 48 if big else 8)
                        strings = start + width * n
                        self.assertEqual(strings + struct.unpack_from("<I", image, strings)[0],
                                         len(image))
                        # The last data COMDAT has a relocation from the weak
                        # function. Read both copies of its section number.
                        payload = count - 2
                        checked = set()
                        i = 0
                        while i < n:
                            pos = start + i * width
                            section, = struct.unpack_from("<I" if big else "<H", image, pos + 12)
                            aux = image[pos + width - 1]
                            if section == payload:
                                name = image[pos:pos+8].rstrip(b"\0")
                                checked.add(name)
                                if name == b".data":
                                    self.assertEqual(aux, 1)
                                    lo, selection, hi = struct.unpack_from("<HBxH", image, pos+width+12)
                                    self.assertEqual((lo | hi << 16, selection), (payload, 2))
                            i += 1 + aux
                        self.assertEqual(i, n)
                        self.assertEqual(checked, {b".data", b"payload"})
                        for index, name in ((count-1, b".xdata"), (count, b".pdata")):
                            pos = header + 40 * (index - 1)
                            self.assertEqual(image[pos:pos+8].rstrip(b"\0"), name)

        def test_windows_x64_dll(self):
            source = """
extern "C" {
__declspec(dllimport) int input[2];
__declspec(dllimport) int fetch(int);
__declspec(dllexport) int result = 8;
__declspec(dllexport) int read();
__declspec(dllexport) int only_declared();
int read() { return fetch(input[1]) + result; }
__declspec(dllexport) inline int extra() { return 42; }
}
"""
            with tempfile.TemporaryDirectory() as tmp:
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    module = tool("fe", "--target=" + target, "-", input=source)
                    optimized = tool("opt", "-O2", "-", input=module)
                    ir = json.loads(optimized)
                    self.assertEqual(ir["dll_imports"], ["fetch", "input"])
                    self.assertEqual(ir["dll_exports"], ["extra", "read", "result"])
                    obj = Path(tmp) / "dll.obj"
                    tool("codegen", "-o", obj, input=optimized)
                    binary = obj.read_bytes()
                    count, = struct.unpack_from("<H", binary, 2)
                    sections = {}
                    for i in range(count):
                        name, size, raw, num, flags = struct.unpack_from(
                            "<8s8xII8xH2xI", binary, 20 + 40*i)
                        sections[name.rstrip(b"\0")] = binary[raw:raw+size], num, flags
                    directives, num, flags = sections[b".drectve"]
                    self.assertEqual((num, flags), (0, 0x100a00))
                    self.assertCountEqual(directives.split(), [
                        b"/EXPORT:result,DATA", b"/EXPORT:read", b"/EXPORT:extra"])
                    self.assertIn(b"__imp_fetch\0", binary)
                    self.assertIn(b"__imp_input\0", binary)
                    self.assertIn(b"\xff\x15", binary)
                    self.assertIn(b"\x48\x8b\x05", binary)
                    listing = tool("codegen", "-S", "-o", "-", input=optimized)
                    for name in (".drectve", "__imp_fetch", "__imp_input", "/EXPORT:result,DATA"):
                        self.assertIn(name, listing)

        def test_dll_override_decoration(self):
            # Layout identifies overrides even when no 'virtual' was written.
            code = """
struct Base { virtual int f(int) = 0; virtual int f(double) = 0; };
struct D : Base {
  API int f(int) override;
  API int f(double) final;
  API int plain(int);
};
"""
            defs = """
int D::f(int x) { return x; }
int D::f(double x) { return int(x); }
int D::plain(int x) { return x; }
"""
            fe = ("fe", "--target=x86_64-windows-msvc", "-")
            api = code.replace("API", "__declspec(dllimport)")
            expected = ["?f@D@@UEAAHH@Z", "?f@D@@UEAAHN@Z", "?plain@D@@QEAAHH@Z"]
            provider = code.replace("API", "__declspec(dllexport)") + defs
            client = api + "int call() { D d; return d.D::f(42); }"
            server = json.loads(tool(*fe, input=provider))
            caller = json.loads(tool(*fe, input=client))
            self.assertCountEqual(server["dll_exports"], expected)
            self.assertCountEqual(caller["dll_imports"], expected)
            # The same final name must participate in redeclaration checks.
            for declarator in ("int f(int) override;", "int f(int);", "int f(int) final;"):
                unit = api.replace("int f(int) override;", declarator)
                for attr in ("", "__declspec(dllexport) "):
                    with self.subTest(declarator=declarator, attr=attr):
                        error = tool(*fe, input=unit + attr + "int D::f(int n) { return n; }", ok=False)
                        self.assertIn("E.windows.dll", error)
            for attr in ("", "__declspec(dllexport) "):
                unit = ("struct B { virtual ~B() {} };"
                        "struct D : B { __declspec(dllimport) ~D() override; };"
                        + attr + "D::~D() {}")
                error = tool(*fe, input=unit, ok=False)
                self.assertIn("E.windows.dll", error)

        def test_dll_function_thunks(self):
            # Virtual dispatch stores a callable address. A qualified call
            # to the same import still uses the import address table.
            source = """
struct Base { virtual __declspec(dllimport) int sum(int, ...); };
int use(Base *p) { return p->sum(1, 3.5); }
int fn() { Base b; return b.Base::sum(2, 5, 7) + use(&b); }
"""
            with tempfile.TemporaryDirectory() as tmp:
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    module = tool("fe", "--target=" + target, "-", input=source)
                    for opt in ("-O0", "-O2"):
                        with self.subTest(target=target, opt=opt):
                            data = tool("opt", opt, "-", input=module)
                            ir = json.loads(data)
                            name, = ir["dll_imports"]
                            slots = [fix for obj in ir["data"] for fix in obj.get("fixups", ())
                                     if fix["symbol"] == name]
                            self.assertTrue(slots)
                            for fix in slots:
                                self.assertIs(fix["import_thunk"], True)
                                self.assertEqual(fix["addend"], 0)
                            listing = tool("codegen", "-S", "-o", "-", input=data)
                            self.assertIn(".quad " + name, listing.replace('"', ''))
                            self.assertIn("__imp_" + name, listing)
                            path = Path(tmp) / "table.obj"
                            tool("codegen", "-o", path, input=data)
                            self.assertIn(b"__imp_" + name.encode() + b"\0", path.read_bytes())

        def test_invalid_import_thunks(self):
            for imports, attrs in (([], {}), (["f"], dict(addend=1)), (["f"], dict(addend=-1)),
                                   (["f"], dict(rva=True)), (["f"], dict(lo=0, hi=0)),
                                   (["f"], dict(packing=1)), (["f"], dict(base_stride=8, hi=0))):
                with self.subTest(imports=imports, attrs=attrs):
                    fix = dict(offset=0, symbol="f", import_thunk=True, **attrs)
                    data = [dict(name="slot", bytes="00" * 8, align=8, fixups=[fix])]
                    m = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=[],
                             data=data, dll_imports=imports)
                    error = tool("opt", "--verify", "-", input=json.dumps(m), ok=False)
                    self.assertIn("E.ir.verify", error)

        def test_merge_dll_ir(self):
            with tempfile.TemporaryDirectory() as tmp:
                files = []
                for i, source in enumerate((
                    '__declspec(dllimport) int x; __declspec(dllexport) int get() { return x; }',
                    '__declspec(dllimport) int x; __declspec(dllexport) void put(int i) { x = i; }',
                    'int x = 0;',
                )):
                    unit = tool("fe", "--target=x86_64-windows-msvc", "-",
                                input='extern "C" { ' + source + ' }')
                    path = Path(tmp) / f"unit{i}.cfir"
                    path.write_text(unit)
                    files.append(path)
                ir = json.loads(tool("", "--emit-ir", *files[:2]))
                self.assertEqual(ir["dll_imports"], ["x"])
                self.assertEqual(ir["dll_exports"], ["get", "put"])
                for order in (files, files[::-1]):
                    self.assertIn("definition of DLL import", tool("", "--emit-ir", *order, ok=False))

        def test_invalid_dll_ir(self):
            m = dict(format="cfcpp.ir/1", target="x86_64-windows-gnu", functions=[])
            def obj(name, **kw):
                return dict(name=name, bytes="0000000000000000", align=8, **kw)
            for change in (
                dict(target="x86_64-linux", dll_imports=["f"]),
                dict(dll_imports=["x", "x"]),
                dict(dll_imports=["x"], data=[obj("x")]),
                dict(dll_exports=["x"], data=[obj("x", local=True)]),
                dict(dll_exports=["x"], data=[obj("x", thread_local=True)]),
                dict(dll_exports=["x"]),
                dict(dll_exports=["x,DATA"], data=[obj("x,DATA")]),
                dict(dll_exports=["x /EXPORT:y"], data=[obj("x /EXPORT:y")]),
                dict(dll_imports=["x"], data=[obj("p", fixups=[dict(offset=0, symbol="x")])]),
            ):
                with self.subTest(change=change):
                    error = tool("opt", "--verify", "-", input=json.dumps(m | change), ok=False)
                    self.assertIn("E.ir.verify", error)

        def test_msvc_receiver_thunk(self):
            # The callee must still see the caller's original unnamed argument.
            # Both bodies are local, so merging CFIR has to rewrite the jump.
            target = "x86_64-windows-msvc"
            sig = {"params": ["ptr"], "return": "i32", "local": True, "variadic": True}
            body = dict(sig, name="read", code=[
                dict(op="arg", type="ptr", id=1, imm=0),
                dict(op="load", type="i32", id=2, args=[1]),
                dict(op="alloc", type="ptr", id=3, imm=8, extra=8),
                dict(op="va_start", args=[3]),
                dict(op="va_arg", type="i32", id=4, args=[3]),
                dict(op="va_end", args=[3]),
                dict(op="add", type="i32", id=5, args=[2, 4]),
                dict(op="ret", args=[5])])
            thunk = dict(sig, name="adjust", code=[dict(op="adjust_this", symbol="read", imm=-4)])
            code = [dict(op="addr", type="ptr", id=1, symbol="data"),
                    dict(op="const", type="i64", id=2, imm=4),
                    dict(op="add", type="ptr", id=3, args=[1, 2]),
                    dict(op="const", type="i32", id=4, imm=17),
                    dict(op="call", symbol="adjust", type="i32", id=5, args=[3, 4], extra=2),
                    dict(op="ret", args=[5])]
            main = {"name": "main", "params": [], "return": "i32", "code": code}
            data = [dict(name="data", bytes="1900000000000000", align=8, local=True)]
            module = dict(format="cfcpp.ir/1", target=target, functions=[body, thunk, main], data=data)
            with tempfile.TemporaryDirectory() as tmp:
                first, second = Path(tmp) / "main.cfir", Path(tmp) / "peers.cfir"
                first.write_text(json.dumps(module))
                second.write_text(json.dumps(module | dict(functions=[body, thunk])))
                merged = tool("", "--emit-ir", first, second)
                for opt in ("-O0", "-O2"):
                    with self.subTest(opt=opt):
                        ir = tool("opt", opt, "-", input=merged)
                        self.assertEqual(json.loads(tool("vm", "-", input=ir))["result"], 42)
                        fs = json.loads(ir)["functions"]
                        jumps = [f for f in fs if f["code"][0]["op"] == "adjust_this"]
                        self.assertEqual(len(jumps), 2)
                        self.assertEqual(len({f["code"][0]["symbol"] for f in jumps}), 2)
                        listing = tool("codegen", "-S", "-o", "-", input=ir)
                        self.assertEqual(listing.count(".seh_proc "), len(fs) - 2)
                        for f in jumps:
                            self.assertNotIn(".seh_proc " + f["name"], listing)

        def test_invalid_receiver_thunks(self):
            op = dict(op="adjust_this", imm=-8, symbol="callee")
            fn = {"name": "adjust", "params": ["ptr"], "return": "void", "local": True, "code": [op]}
            m = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=[fn])
            invalid = [dict(target=t) for t in ("vm", "x86_64-windows-gnu", "x86_64-linux", "aarch64-windows")]
            invalid.extend(dict(functions=[fn | x]) for x in (
                dict(local=False), dict(constexpr=True), dict(params=[]), dict(params=["i64"]),
                dict(params=["ptr", "i32"], code=[op | dict(extra=1)]),
                dict(params=["i64", "ptr"], code=[op | dict(extra=1)]),
                dict(code=[dict(op="nop"), op]), dict(code=[op, dict(op="ret")])))
            invalid.extend(dict(functions=[fn | dict(code=[op | x])]) for x in (
                dict(symbol="adjust"), dict(extra=1), dict(extra=-1), dict(imm=0),
                dict(imm=1 << 31), dict(imm=-(1 << 31) - 1), dict(type="ptr", id=1)))
            invalid.append(dict(data=[dict(name="callee", bytes="00", align=1)]))
            peer = dict(fn, name="callee", code=[dict(op="ret")])
            invalid.extend(dict(functions=[fn, peer | x]) for x in (
                dict(params=["i32"]), dict(variadic=True), {"return": "i32", "code": [dict(op="trap")]}))
            for change in invalid:
                with self.subTest(change=change):
                    error = tool("opt", "--verify", "-", input=json.dumps(m | change), ok=False)
                    self.assertIn("E.ir.verify", error)

        def test_msvc_rtti_replay(self):
            source = """#include <typeinfo>
struct A { virtual int a() const { return 17; } };
struct B { virtual int b() const { return 25; } };
struct C : A, B {};
int query(B *p) {
  auto a = dynamic_cast<A *>(p);
  if (!a || typeid(*p) != typeid(C) || typeid(*a) == typeid(A)) return 1;
  if (dynamic_cast<void *>(p) != a) return 2;
  return a->a() + p->b();
}
int main() { C c; return query(&c); }
"""
            for opt in ("-O0", "-O2"):
                with self.subTest(opt=opt):
                    report = tool("", "--target=x86_64-windows-msvc", "--run", "--json",
                                  opt, "-", input=source)
                    self.assertEqual(json.loads(report)["result"], 42)

        def test_native_base_relocation_replay(self):
            path = (Path(__file__).resolve().parent / "conformance" / "cases" /
                    "language" / "rtti-constant-descriptor.cpp")
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                for opt in ("-O0", "-O2"):
                    with self.subTest(target=target, opt=opt):
                        report = tool("", "--target=" + target, "--run", "--json",
                                      "-std=c++23", opt, path)
                        self.assertEqual(json.loads(report)["result"], 42)

        def test_coff_image_relative(self):
            # A pointer and two adjacent RVAs share the same contribution.
            # Moving or discarding a COMDAT must preserve both RVAs.
            code = [dict(op="addr", symbol="refs", type="ptr", id=1),
                    dict(op="const", type="i64", id=2, imm=8),
                    dict(op="add", args=[1, 2], type="ptr", id=3),
                    dict(op="load", type="i32", args=[3], id=4),
                    dict(op="const", type="i64", id=5, imm=4),
                    dict(op="add", args=[3, 5], type="ptr", id=6),
                    dict(op="load", type="i32", args=[6], id=7),
                    dict(op="sub", type="i32", args=[7, 4], id=8),
                    dict(op="ret", args=[8])]
            fn = {"name": "main", "return": "i32", "params": [], "code": code}
            data = [dict(name="payload", bytes="00" * 48, align=8, local=True),
                    dict(name="refs", bytes="00" * 16, align=8, weak=True, readonly=True,
                         fixups=[dict(offset=0, symbol="payload"),
                                 dict(offset=8, symbol="payload", rva=True),
                                 dict(offset=12, symbol="payload", rva=True, addend=42)])]
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc", "aarch64-windows"):
                with self.subTest(target=target), tempfile.TemporaryDirectory() as tmp:
                    ir = json.dumps(dict(format="cfcpp.ir/1", target=target,
                                         functions=[fn], data=data))
                    optimized = tool("opt", "-O2", "-", input=ir)
                    self.assertEqual(json.loads(tool("vm", "-", input=optimized))["result"], 42)
                    listing = tool("codegen", "-S", "-o", "-", input=optimized)
                    self.assertEqual(listing.count(".rva "), 2)
                    self.assertIn("payload+42", listing)
                    obj = Path(tmp) / "image.obj"
                    tool("codegen", "-o", obj, input=optimized)
                    binary = obj.read_bytes()
                    count, = struct.unpack_from("<H", binary, 2)
                    found = []
                    for i in range(count):
                        section = 20 + 40 * i
                        if binary[section:section + 6] != b".rdata":
                            continue
                        raw, fix, n = struct.unpack_from("<II4xH", binary, section + 20)
                        for j in range(n):
                            at, _, kind = struct.unpack_from("<IIH", binary, fix + 10 * j)
                            addend, = struct.unpack_from("<I", binary, raw + at)
                            found.append((at, kind, addend))
                    pointer, rva = (14, 2) if target.startswith("aarch64") else (1, 3)
                    self.assertEqual(found, [(0, pointer, 0), (8, rva, 0), (12, rva, 42)])

        def test_invalid_image_relative(self):
            ref = dict(offset=0, symbol="value", rva=True)
            for target, fixups in (
                ("vm", [ref]), ("x86_64-linux", [ref]), ("aarch64-darwin", [ref]),
                ("x86_64-windows-gnu", [ref | dict(addend=1 << 31)]),
                ("x86_64-windows-gnu", [ref | dict(addend=-(1 << 31) - 1)]),
                ("x86_64-windows-gnu", [ref | dict(lo=0, hi=1)]),
                ("x86_64-windows-gnu", [ref | dict(offset=9)]),
                ("x86_64-windows-gnu", [ref, ref | dict(offset=3)]),
                ("x86_64-windows-gnu", [ref | dict(offset=6), ref | dict(rva=False)]),
            ):
                with self.subTest(target=target, fixups=fixups):
                    data = [dict(name="value", bytes="00" * 12, align=4, fixups=fixups)]
                    module = dict(format="cfcpp.ir/1", target=target, data=data, functions=[])
                    error = tool("opt", "--verify", "-", input=json.dumps(module), ok=False)
                    self.assertIn("E.ir.verify", error)

        def test_member_call_reproducible_loads(self):
            # The hosted and self-built compilers must emit the same
            # order after joining the direct and virtual call paths.
            source = """
struct Owner { int value() const; };
int apply(Owner *object, int (Owner::*member)() const) {
  return (object->*member)();
}
"""
            for target in ("x86_64-windows-gnu", "x86_64-linux", "aarch64-darwin"):
                with self.subTest(target=target):
                    unit = json.loads(tool("fe", "--target=" + target, "-", input=source))
                    code = [op for fn in unit["functions"] for op in fn["code"]]
                    call, = (op for op in code if op["op"] == "indirect")
                    loads = [op["id"] for op in code if op["op"] == "load" and op["id"] in call["args"]]
                    self.assertEqual(len(loads), 2)
                    self.assertEqual(call["args"], loads)

        def test_windows_sdk_thread_initializers(self):
            # The lifecycle tag must survive optimization and round trip
            # through CFIR even on hosts without an installed Windows SDK.
            f = {"name": "init", "return": "void", "params": [], "startup": 2, "code": [{"op": "ret"}]}
            m = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=[f])
            optimized = tool("opt", "-O2", "-", input=json.dumps(m))
            self.assertEqual(json.loads(optimized)["functions"][0]["startup"], 2)
            listing = tool("codegen", "-S", "-o", "-", input=optimized)
            self.assertIn(".CRT$XDU", listing)
            self.assertIn("/INCLUDE:__dyn_tls_on_demand_init", listing)
            self.assertNotIn(".CRT$XPU", listing)
            for change in (
                dict(target="x86_64-windows-gnu"),
                dict(target="x86_64-linux"),
                dict(functions=[f | dict(startup=3)]),
                dict(functions=[f | dict(params=["i32"])]),
            ):
                with self.subTest(change=change):
                    error = tool("opt", "--verify", "-", input=json.dumps(m | change), ok=False)
                    self.assertIn("invalid static lifetime routine", error)

        def test_x64_register_homes(self):
            # Verify the actual prologue and the unwind records, including
            # the Windows home area for calls. A value crossing a label,
            # a call or a context save must not depend on a scratch register.
            value = dict(op="const", type="i32", id=1, imm=21)
            # Use a run-time value to check preservation across clobbers.
            dynamic = [dict(op="addr", id=4, type="ptr", symbol="input_value"),
                       dict(op="load", id=1, type="i32", args=[4])]
            result = dict(op="ret", args=[1])
            examples = {
                "product": [*dynamic, dict(op="const", type="i32", id=2, imm=2),
                            dict(op="mul", type="i32", id=3, args=[1, 2]),
                            dict(op="ret", args=[3])],
                "double_value": [*dynamic, dict(op="add", type="i32", id=2, args=[1, 1]),
                                 dict(op="ret", args=[2])],
                "across": [*dynamic, dict(op="jump", imm=1), dict(op="label", imm=1), result],
                "restore_env": [dict(op="fenv_get", id=2, type="u64"),
                                dict(op="fenv_set", args=[2]), value, result],
                "after_call": [*dynamic, dict(op="call", symbol="effect"), result],
                "after_save": [*dynamic, dict(op="addr", id=2, type="ptr", symbol="area"),
                               dict(op="save_context", id=3, type="i32", args=[2]), result],
            }
            functions = [dict(name=name, params=[], code=code, **{"return": "i32"})
                         for name, code in examples.items()]
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "homes.obj"
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    source = json.dumps(dict(format="cfcpp.ir/1", target=target, functions=functions))
                    tool("codegen", "-o", obj, input=source)
                    self.check_unwind(obj.read_bytes(), [0, 0, 16, 16, 16, 48])

        def test_x64_reconstructed_operands(self):
            value = dict(op="const", type="i32", id=1, imm=21)
            result = dict(op="ret", args=[1])
            edge = [dict(op="jump", imm=1), dict(op="label", imm=1)]

            def local(alignment):
                return [dict(op="alloc", type="ptr", id=2, imm=16, extra=alignment), value,
                        dict(op="store", args=[2, 1]), *edge,
                        dict(op="load", type="i32", id=3, args=[2]), dict(op="ret", args=[3])]

            examples = {
                "product": ([value, dict(op="const", type="i32", id=2, imm=2),
                             dict(op="mul", type="i32", id=3, args=[1, 2]),
                             dict(op="ret", args=[3])], 0),
                "double_value": ([value, dict(op="add", type="i32", id=2, args=[1, 1]),
                                  dict(op="ret", args=[2])], 0),
                "constant": ([value, *edge, result], 0),
                "after_call": ([value, dict(op="call", symbol="effect"), result], 32),
                "after_save": ([value, dict(op="addr", id=2, type="ptr", symbol="area"),
                                dict(op="save_context", id=3, type="i32", args=[2]), result], 16),
                "local": (local(16), 16),
                "aligned": (local(32), 48),
                # The constant feeding LDMXCSR needs a real stack slot,
                # including when its defining block follows the use.
                "environment": ([dict(op="jump", imm=2), dict(op="label", imm=1),
                                 dict(op="fenv_set", args=[2]), dict(op="jump", imm=3),
                                 dict(op="label", imm=2),
                                 dict(op="const", type="u64", id=2, imm=0x1f80),
                                 dict(op="jump", imm=1), dict(op="label", imm=3),
                                 value, result], 16),
            }
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "operand.obj"
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    for name, (code, frame) in examples.items():
                        with self.subTest(target=target, name=name):
                            fn = dict(name=name, params=[], code=code, **{"return": "i32"})
                            module = dict(format="cfcpp.ir/1", target=target, functions=[fn])
                            tool("codegen", "-o", obj, input=json.dumps(module))
                            self.check_unwind(obj.read_bytes(), [frame])

        def test_x64_integer_operands(self):
            # Immediate encodings sign-extend both imm8 and imm32. Exercise
            # both boundaries, a materialized comparison used more than
            # once, and register/stack arguments of different widths.
            source = """
extern "C" {
using U = unsigned long long;
using I = long long;
int equal(U a) { if (a == 0xffffffffULL) return 1; return 0; }
int narrow(signed char a, unsigned short b, bool c, int d, unsigned e,
           short f, float g, double h, long long i) {
  return a == -1 && b == 65535 && c && d == -42 && e == 0x80000000u &&
         f == -100 && g == -1.25f && h == 42.5 && i == -1;
}
int scaled(I a, I b) {
  if (a > b) return 1;
  if (b <= 3) return 2;
  if (a >= 0) return 3;
  return (a * -129 + b * 127 - 128) + ((a >> 3) < 0);
}
int count(U a, U b) {
  int score = 0;
  if (a < b) score += 1;
  if (a <= 0x80000000ULL) score += 2;
  if (a != 0xffffffffffffffffULL) score += 4;
  if (b >= a) score += 8;
  return score;
}
bool twice(U x) {
  bool value = x != 127;
  if (value) return x > 100;
  return !value;
}
U bits(U a, U b) {
  return ((a << 40) ^ (a >> 13) ^ (a & 0xffffffffULL) ^ (a | 0x80000000ULL)) +
         ((b << a) ^ (a >> b)) + a * b + a / b + a % b;
}
int ratio(I x, I y) { return (x / y) * y + x % y; }
}
int main() {
  volatile U k = 17, l = 11;
  U a = k, b = l;
  alignas(64) volatile int slot = 42;
  if (slot != 42 || (reinterpret_cast<U>(&slot) & 63)) return 1;
  if (!equal(0xffffffffULL) || equal(~0ULL)) return 2;
  if (!narrow(-1, 65535, true, -42, 0x80000000u, -100, -1.25f, 42.5, -1)) return 3;
  if (scaled(-9, 8) != 2050 || scaled(5, 4) != 1 || scaled(2, 3) != 2 ||
      scaled(2, 4) != 3) return 4;
  if (count(0, 1) != 15 || count(~0ULL, 0) != 0 || count(0x80000001ULL, 4) != 4) return 5;
  if (!twice(127) || !twice(128) || twice(100)) return 6;
  if (bits(a, b) != ((17ULL << 40) + 0x80000000ULL + (11ULL << 17) + 194)) return 7;
  if (ratio(-43, 5) != -43 || ratio(43, -5) != 43) return 8;
  return 42;
}
"""
            self.check_x64_program(source)

        def test_x64_bit_builtins(self):
            source = Path(__file__).with_name("programs") / "bit-builtins.cpp"
            self.check_x64_program(source.read_text(encoding="utf-8"))

        def test_x64_memory_operands(self):
            # Fixed fields, an address used as its own stored value, and
            # signed displacements just inside and outside the disp8 range.
            # The high bits of a 64-bit store must survive imm32 selection.
            self.check_x64_program("""
extern "C" {
using U = unsigned long long;
using I = long long;
struct Record {
  unsigned stamp;
  signed char tag;
  unsigned char code;
  short flags;
  U slot[8];
  int ready;
  float value;
  double weight;
  void *self;
};
void fill(Record *r, int n) {
  r->stamp = 0x80000000u;
  r->tag = -42;
  r->code = 255;
  r->flags = -32123;
  r->slot[0] = 0xffffffffULL;
  r->slot[1] = 0x80000000ULL;
  r->slot[2] = 0xffffffff80000000ULL;
  r->slot[3] = ~0ULL;
  r->slot[4] = 0x8000000000000001ULL;
  r->slot[5] = 0x7fffffffULL;
  r->value = -1.25f;
  r->weight = 3.75;
  r->ready = n;
  r->self = &r->self;
}
int observe(Record *r) { return __builtin_cfcpp_atomic(load, &r->ready, 2); }
int inspect(Record *r, int n) {
  if (r->stamp != 0x80000000u || r->tag != -42 ||
      r->code != 255 || r->flags != -32123) return 1;
  if (r->slot[0] != 0xffffffffULL || r->slot[1] != 0x80000000ULL ||
      r->slot[2] != 0xffffffff80000000ULL || r->slot[3] != ~0ULL ||
      r->slot[4] != 0x8000000000000001ULL || r->slot[5] != 0x7fffffffULL) return 2;
  if (r->value != -1.25f || r->weight != 3.75 || r->ready != n) return 3;
  if (r->self != &r->self) return 4;
  return observe(r);
}
int edges(volatile signed char *p, int n) {
  p[-129] = -127;
  p[-128] = n;
  p[127] = n + 1;
  p[128] = -1;
  return p[-129] + p[-128] + p[127] + p[128];
}
I forward(I *p, I n) {
  I *q = p - 17;
  *q = n;
  p[0] = *q + 1;
  return *q + p[0];
}
}
int main() {
  Record r;
  fill(&r, 42);
  if (int e = inspect(&r, 42); e != 42) return e;
  signed char a[258];
  if (edges(a + 129, 83) != 39 || a[0] != -127 || a[1] != 83 ||
      a[256] != 84 || a[257] != -1) return 5;
  I b[18];
  if (forward(b + 17, 20) != 41 || b[0] != 20 || b[17] != 21) return 6;
  return 42;
}
""")

        def check_x64_program(self, source):
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                for target in ("x86_64-linux", "x86_64-windows-gnu", "x86_64-windows-msvc"):
                    native = runs_natively(host, target) or (
                        host.startswith("x86_64-windows-") and "-windows-" in target)
                    for level in ("-O0", "-O2"):
                        with self.subTest(target=target, level=level):
                            flags = ("--target=" + target, "-ffreestanding", level)
                            obj = Path(tmp) / "operands.o"
                            tool("", *flags, "-c", "-", "-o", obj, input=source)
                            self.assertGreater(obj.stat().st_size, 0)
                            if native:
                                exe = Path(tmp) / "operands.exe"
                                tool("", *flags, obj, "-o", exe)
                                self.assertEqual(subprocess.run([exe], timeout=10).returncode, 42)

        def test_x64_inline_paths(self):
            self.check_x64_program("""
inline int pick(bool yes, const volatile int *a, const volatile int *b) {
  if (yes) return *a;
  return *b;
}
inline void touch(bool yes, volatile int *p) {
  if (yes) *p = *p + 1;
}
inline double choose(int n, double x, double y) {
  if (n < 0) return x;
  if (n > 0) return y;
  return x + y;
}
inline int at(int *a, unsigned i) {
  if (i >= 2) __builtin_trap();
  return a[i];
}
inline int* address(bool first, int* p) {
  if (first) return p;
  return p + 1;
}
int through(bool yes, int* p) {
  return pick(yes, p, nullptr);
}
int work(int n, int *a) {
  volatile int calls = 0;
  for (int i = 0; i != n; ++i) {
    int k = i & 1;
    touch(k, &calls);
    touch(false, nullptr);
    if (pick(true, a, nullptr) + pick(false, nullptr, a + 1) != 42)
      return 1;
    if (at(a, k) != *address(!k, a)) return 2;
    if (choose(k, 1.25, 2.5) + choose(-1, 0.5, 2.0) != (k ? 3.0 : 4.25))
      return 3;
  }
  return through(true, a) + calls;
}
int main() {
  int a[] = {12, 30};
  return work(60, a);
}
""")

        def test_x64_block_transfers(self):
            module = block_transfers()
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                for target in ("vm", "x86_64-windows-gnu", "x86_64-windows-msvc", "x86_64-linux"):
                    ir = json.dumps(module | dict(target=target))
                    for level in ("-O0", "-O2"):
                        with self.subTest(target=target, level=level):
                            optimized = tool("opt", level, "-", input=ir)
                            if target == "vm":
                                self.assertEqual(json.loads(tool("vm", input=optimized))["result"], 42)
                                continue
                            obj = Path(tmp) / "blocks.o"
                            tool("codegen", "-o", obj, input=optimized)
                            self.assertGreater(obj.stat().st_size, 0)
                            if runs_natively(host, target):
                                exe = Path(tmp) / "blocks.exe"
                                tool("", "--target=" + target, "-ffreestanding", obj, "-o", exe)
                                self.assertEqual(subprocess.run([exe], timeout=10).returncode, 42)

        def test_x64_incoming_homes(self):
            # Arguments are materialized at entry even if their Arg
            # instructions are interleaved with normal instructions.
            def arg(i):
                return dict(op="arg", id=i + 1, type="u64", imm=i)

            result = dict(op="ret", args=[1])
            zero = dict(op="const", type="u64", id=2, imm=0)
            cases = {
                "leaf": (2, [arg(0), arg(1), dict(op="sub", type="u64", id=3, args=[1, 2]),
                             dict(op="ret", args=[3])], 0),
                "ignored": (3, [arg(0), arg(1), arg(2), result], 0),
                "through_block": (1, [arg(0), dict(op="jump", imm=1),
                                      dict(op="label", imm=1), result], 16),
                "through_call": (1, [arg(0), dict(op="call", symbol="effect"), result], 48),
                "call_operand": (1, [arg(0), dict(op="call", symbol="consume", args=[1]),
                                     zero, dict(op="ret", args=[2])], 32),
                "environment": (1, [arg(0), dict(op="fenv_set", args=[1]),
                                    zero, dict(op="ret", args=[2])], 16),
            }
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "incoming.obj"
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    for name, (n, code, size) in cases.items():
                        with self.subTest(target=target, name=name):
                            fn = dict(name=name, params=["u64"] * n, code=code, **{"return": "u64"})
                            module = dict(format="cfcpp.ir/1", target=target, functions=[fn])
                            tool("codegen", "-o", obj, input=json.dumps(module))
                            self.check_unwind(obj.read_bytes(), [size])

        def test_x64_incoming_execution(self):
            self.check_x64_program("""
extern "C" {
using I = long long;
using F = I (*)(I, I, I, I, I, I, I);
I total(I a, I b, I c, I d, I e, I f, I g) {
  return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7;
}
I relay(F fn, I x) { return fn(1, 2, x, x, 5, 6, x); }
I late(F fn, I x, I y) { return fn(y, y, y, y, y, y, y) + x; }
I stack(int, int, int, int, int, int, signed char x, unsigned short y) {
  return y - x;
}
I wide(I a, I b, I c, I d) { return total(d, c, b, a, a, b, c); }
I order(I a, I b) {
  volatile I v = a + 3;
  return v * 2 - b;
}
}
int main() {
  if (relay(total, 3) != 108 || late(total, 10, 2) != 66) return 1;
  if (stack(0, 0, 0, 0, 0, 0, -1, 65535) != 65536) return 2;
  if (wide(1, 2, 3, 4) != 58 || order(21, 6) != 42) return 3;
  return 42;
}
""")

        def test_windows_x64_unwind(self):
            # Cover a saved RBP alone, both sides of the 128 and 512K
            # encoding thresholds and a probed frame in a separate COMDAT.
            functions = []
            for size in (0, 8, 120, 136, 4088, 524264, 524280):
                code = []
                if size:
                    code.append(dict(op="alloc", type="ptr", id=1, imm=size, extra=16))
                code.append(dict(op="ret"))
                functions.append({"name": f"frame{size}", "params": [], "return": "void",
                                  "weak": size == 4088, "code": code})
            with tempfile.TemporaryDirectory() as tmp:
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    source = json.dumps(dict(format="cfcpp.ir/1", target=target, functions=functions))
                    obj = Path(tmp) / "frames.obj"
                    tool("codegen", "-o", obj, input=source)
                    self.check_unwind(obj.read_bytes(), [0, 16, 128, 144, 4096, 524272, 524288])
                    listing = tool("codegen", "-S", "-o", "-", input=source)
                    for directive in (".seh_proc ", ".seh_pushreg ", ".seh_endprologue", ".seh_endproc"):
                        self.assertEqual(listing.count(directive), len(functions))
                    self.assertIn(".seh_stackalloc 524288", listing)

        def test_x64_saved_arguments(self):
            # Odd numbers of nonvolatile pushes require an extra eight
            # bytes of alignment. The sixth value needs a spill slot.
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "saved.obj"
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    for count, local in ((1, 0), (2, 0), (3, 4096), (4, 524288),
                                         (5, 0), (5, 8192), (6, 0)):
                        with self.subTest(target=target, count=count, local=local):
                            source = x64_saved_arguments(target, count, local)
                            tool("codegen", "-o", obj, input=source)
                            saved = min(count, 5)
                            stack = (32 + local + 8 * count + 15) & ~15
                            self.check_unwind(obj.read_bytes(), [stack - 8 * saved], saved)

        def check_unwind(self, data, expected, saved=0):
            count, symbols = struct.unpack_from("<H4xI", data, 2)
            sections = {}
            for i in range(count):
                name, size, raw, refs, num, flags = struct.unpack_from("<8s8xIII4xH2xI", data, 20 + 40*i)
                sections[i+1] = name.rstrip(b"\0"), data[raw:raw+size], refs, num, flags
            allocations = []
            for name, table, refs, num, flags in sections.values():
                if name != b".pdata":
                    continue
                self.assertEqual(len(table), 4 * num)
                self.assertFalse(flags & 0x80000000)
                for i in range(0, num, 3):
                    parts = []
                    for j in range(i, i+3):
                        offset, index, kind = struct.unpack_from("<IIH", data, refs + 10*j)
                        self.assertEqual((offset, kind), (4*j, 3))  # ADDR32NB
                        section, = struct.unpack_from("<H", data, symbols + 18*index + 12)
                        parts.append(sections[section])
                    self.assertEqual([part[0] for part in parts], [b".text", b".text", b".xdata"])
                    self.assertTrue(all((part[4] ^ flags) & 0x1000 == 0 for part in parts))
                    begin, end, at = struct.unpack_from("<III", table, 4*i)
                    code = parts[0][1][begin:end]
                    self.assertEqual(code[0], 0x55)
                    self.assertEqual(code[-2:], b"\x5d\xc3")
                    self.assertEqual(at % 4, 0)
                    info = parts[2][1][at:]
                    version, prolog, slots, frame = info[:4]
                    self.assertEqual((version, frame), (1, 0))
                    self.assertEqual(info[2+slots*2:4+slots*2], b"\x01\x50")
                    if saved:
                        pushes = [b"\x53", b"\x41\x54", b"\x41\x55", b"\x41\x56", b"\x41\x57"][:saved]
                        pops = [b"\x5b", b"\x41\x5c", b"\x41\x5d", b"\x41\x5e", b"\x41\x5f"][:saved]
                        self.assertTrue(code.startswith(b"\x55\x48\x89\xe5" + b"".join(pushes)))
                        self.assertTrue(code.endswith(b"".join(reversed(pops)) + b"\x5d\xc3"))
                        self.assertGreater(slots, saved)
                        for j, reg in enumerate((3, 12, 13, 14, 15)[:saved]):
                            pos = 2 * (slots - j)
                            self.assertEqual(tuple(info[pos:pos+2]), (5 + j * 2, reg << 4))
                        slots -= saved
                    allocation = 0
                    if slots > 1:
                        self.assertEqual(info[4], prolog)
                        if slots == 2:
                            self.assertEqual(info[5] & 15, 2)
                            allocation = ((info[5] >> 4) + 1) * 8
                        elif slots == 3:
                            self.assertEqual(info[5], 1)
                            allocation = int.from_bytes(info[6:8], "little") * 8
                        else:
                            self.assertEqual((slots, info[5]), (4, 17))
                            allocation = int.from_bytes(info[6:10], "little")
                        width = 1 if allocation < 128 else 4
                        at = prolog - width
                        self.assertEqual(code[at-3:at], b"\x48\x83\xec" if width == 1 else b"\x48\x81\xec")
                        self.assertEqual(int.from_bytes(code[at:prolog], "little"), allocation)
                    allocations.append(allocation)
            self.assertEqual(sorted(allocations), expected)

        @unittest.skipUnless(importlib.util.find_spec("unicorn"), "needs unicorn")
        def test_thread_callbacks(self):
            import weakref
            from emulate import activate_thread, invoke, load_program
            previous = None
            with tempfile.TemporaryDirectory() as tmp:
                worker = Path(tmp) / "worker.cpp"
                worker.write_text("""
extern "C" int putchar(int);
struct Status {
  int counter;
  ~Status() { putchar('A' + counter - 42); }
};
thread_local Status status{41};
extern "C" int worker() { return ++status.counter; }
""")
                for target in ("aarch64-darwin", "x86_64-windows-gnu", "aarch64-windows"):
                    win = "-windows" in target
                    if not shutil.which("lld-link" if win else "ld64.lld"):
                        continue
                    entry = "worker" if win else "_worker"
                    for opt in ("-O0", "-O2"):
                        with self.subTest(target=target, opt=opt):
                            exe = Path(tmp) / "worker"
                            tool("", "--target=" + target, "--entry=" + entry,
                                 opt, worker, "-o", exe)
                            runtime, start = load_program(exe, target)
                            if previous:
                                self.assertIsNone(previous(), "previous guest engine is still live")
                            for i in range(2):
                                if i:
                                    activate_thread(runtime)
                                self.assertEqual(invoke(runtime, start), 42)
                                if win:
                                    self.assertNotEqual(runtime.thread_callback, 0)
                                    invoke(runtime, runtime.thread_callback, 0, 2, 0)
                                if not i:
                                    self.assertEqual(invoke(runtime, start), 43)
                                self.assertEqual(runtime.stdout, b"B"[:i])
                                if win:
                                    invoke(runtime, runtime.thread_callback, 0, 3, 0)
                                else:
                                    callback, context = runtime.thread_finalizers.pop()
                                    invoke(runtime, callback, context)
                                    self.assertFalse(runtime.thread_finalizers)
                            self.assertEqual(runtime.stdout, b"BA")
                            previous = weakref.ref(runtime.machine)
                            del runtime

        def test_inline_sections(self):
            common = ("inline int shared=20; inline int& access(){static int n=22; return n;}"
                      "inline int sum(){return shared+access();}")
            with tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                first, last = root / "a.cpp", root / "b.cpp"
                first.write_text(common + "int* get(){return &shared;} int* get2(){return &access();}"
                                 "int first(){return sum();}")
                last.write_text(common + "int* get(); int* get2(); int first();"
                                "int main(){if(&shared!=get() || &access()!=get2() || sum()!=first())"
                                "return 1; return sum();}")
                self.check_objects(root, first, last)

        def test_thread_sections(self):
            cases = Path(__file__).parent / "conformance/cases/language"
            with tempfile.TemporaryDirectory() as tmp:
                self.check_objects(Path(tmp), cases / "units/thread-local.cc",
                                   cases / "thread-local-link.cpp", both_orders=True)

        def check_objects(self, root, first, last, both_orders=False):
            host = host_target(tool)
            for target in TARGETS:
                with self.subTest(target=target):
                    linker = linker_for(target, host)
                    if not shutil.which(linker):
                        self.skipTest(f"{linker} unavailable")
                    objects = []
                    for src in (first, last):
                        obj = root / (src.stem + ".o")
                        tool("", "--target=" + target, "-ffreestanding", "-c", "-O2", src, "-o", obj)
                        objects.append(obj)
                    exe = root / ("joined-" + target)
                    for order in ([objects, objects[::-1]] if both_orders else [objects]):
                        tool("", "--target=" + target, "-ffreestanding", *order, "-o", exe)
                        if runs_natively(host, target) or target.endswith("linux"):
                            command = [exe]
                            if not runs_natively(host, target):
                                emulator = "qemu-" + target.split("-")[0]
                                if not shutil.which(emulator):
                                    self.skipTest(f"{emulator} unavailable")
                                command.insert(0, emulator)
                            self.assertEqual(subprocess.run(command, timeout=5).returncode, 42)
                        elif importlib.util.find_spec("unicorn"):
                            from emulate import execute
                            self.assertEqual(execute(exe, target), 42)

        def test_link(self):
            host = host_target(tool)
            with tempfile.TemporaryDirectory() as tmp:
                for name in TARGETS:
                    linker = linker_for(name, host)
                    with self.subTest(target=name):
                        if not shutil.which(linker):
                            self.skipTest(f"{linker} unavailable")
                        for module in [exercise(), json.loads(loop.read_text())]:
                            module["target"] = name
                            text = json.dumps(module)
                            mask = 0xffffffff if "-windows" in name else 255
                            expected = json.loads(tool("vm", input=text))["result"] & mask
                            for opt in ["-O0", "-O2"]:
                                exe = Path(tmp) / "out"
                                tool("codegen", "--link", "-ffreestanding", opt, "-o", exe, input=text)
                                self.assertTrue(exe.stat().st_size)
                                if not runs_natively(host, name) and not name.endswith("linux"):
                                    if importlib.util.find_spec("unicorn"):
                                        from emulate import execute
                                        self.assertEqual(execute(exe, name), json.loads(tool("vm", input=text))["result"] & 0xffffffff)
                                    continue
                                prefix = []
                                if not runs_natively(host, name):
                                    emulator = "qemu-" + name.split("-")[0]
                                    if not shutil.which(emulator):
                                        self.skipTest(f"{emulator} unavailable")
                                    prefix = [emulator]
                                p = subprocess.run([*prefix, exe], timeout=10)
                                self.assertEqual(p.returncode, expected, f"{name} {opt} {expected=}")

    return Backend
