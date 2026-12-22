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
           "x86_64-windows": 0x8664, "aarch64-windows": 0xaa64, "aarch64-darwin": 0x100000c}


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
                        elif name.endswith("windows"):
                            self.assertEqual(struct.unpack_from("<H", binary)[0], machine)
                        else:
                            self.assertEqual(struct.unpack_from("<II", binary), (0xfeedfacf, machine))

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
                for target in TARGETS:
                    with self.subTest(target=target):
                        linker = ("ld" if target == "x86_64-linux" else
                                  "ld.lld" if target.endswith("linux") else
                                  "lld-link" if target.endswith("windows") else "ld64.lld")
                        if not shutil.which(linker):
                            self.skipTest(f"{linker} unavailable")
                        objects = []
                        for src in (first, last):
                            obj = src.with_suffix(".o")
                            tool("", "--target=" + target, "-ffreestanding", "-c", "-O2", src, "-o", obj)
                            objects.append(obj)
                        exe = root / ("joined-" + target)
                        tool("", "--target=" + target, "-ffreestanding", *objects, "-o", exe)
                        if target.endswith("linux"):
                            command = [exe]
                            if target != "x86_64-linux":
                                emulator = "qemu-" + target.split("-")[0]
                                if not shutil.which(emulator):
                                    self.skipTest(f"{emulator} unavailable")
                                command.insert(0, emulator)
                            self.assertEqual(subprocess.run(command, timeout=5).returncode, 42)
                        elif importlib.util.find_spec("unicorn"):
                            from emulate import execute
                            self.assertEqual(execute(exe, target), 42)

        def test_link(self):
            with tempfile.TemporaryDirectory() as tmp:
                for name in TARGETS:
                    linker = ("ld" if name == "x86_64-linux" else
                              "ld.lld" if name.endswith("linux") else
                              "lld-link" if name.endswith("windows") else "ld64.lld")
                    with self.subTest(target=name):
                        if not shutil.which(linker):
                            self.skipTest(f"{linker} unavailable")
                        for module in [exercise(), json.loads(loop.read_text())]:
                            module["target"] = name
                            text = json.dumps(module)
                            expected = json.loads(tool("vm", input=text))["result"] & 255
                            for opt in ["-O0", "-O2"]:
                                exe = Path(tmp) / "out"
                                tool("codegen", "--link", "-ffreestanding", opt, "-o", exe, input=text)
                                self.assertTrue(exe.stat().st_size)
                                if not name.endswith("linux"):
                                    if importlib.util.find_spec("unicorn"):
                                        from emulate import execute
                                        self.assertEqual(execute(exe, name), json.loads(tool("vm", input=text))["result"] & 0xffffffff)
                                    continue
                                prefix = []
                                if name != "x86_64-linux":
                                    emulator = "qemu-" + name.split("-")[0]
                                    if not shutil.which(emulator):
                                        self.skipTest(f"{emulator} unavailable")
                                    prefix = [emulator]
                                p = subprocess.run([*prefix, exe], timeout=10)
                                self.assertEqual(p.returncode, expected, f"{name} {opt} {expected=}")

    return Backend
