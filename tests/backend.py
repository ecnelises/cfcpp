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
           "x86_64-windows": 0x8664, "x86_64-windows-msvc": 0x8664,
           "aarch64-windows": 0xaa64, "aarch64-darwin": 0x100000c}


def host_target(tool):
    return json.loads(tool("", "--version", "--json"))["host"]


def runs_natively(host, target):
    return target == host or (host == "x86_64-windows" and target == "x86_64-windows-msvc")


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

        @unittest.skipUnless(importlib.util.find_spec("unicorn"), "needs unicorn")
        def test_thread_callbacks(self):
            from emulate import activate_thread, invoke, load_program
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
                for target in ("aarch64-darwin", "x86_64-windows", "aarch64-windows"):
                    win = target.endswith("windows")
                    if not shutil.which("lld-link" if win else "ld64.lld"):
                        continue
                    entry = "worker" if win else "_worker"
                    for opt in ("-O0", "-O2"):
                        with self.subTest(target=target, opt=opt):
                            exe = Path(tmp) / "worker"
                            tool("", "--target=" + target, "--entry=" + entry,
                                 opt, worker, "-o", exe)
                            runtime, start = load_program(exe, target)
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
