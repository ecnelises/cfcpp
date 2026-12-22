import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from backend import TARGETS

ROOT = Path(__file__).resolve().parents[1]


def suite(tool):
    class Source(unittest.TestCase):
        def test_end_to_end(self):
            samples = {
                "examples/sum.cpp": (45, ""), "examples/geometry.cpp": (42, "hello cfcpp\n"),
                "tests/programs/functions.cpp": (17, ""), "tests/programs/lifetime.cpp": (4, ""),
                "tests/programs/value.cpp": (37, ""),
                "tests/programs/temporaries.cpp": (0, ""),
                "tests/programs/vec.cpp": (42, ""),
                "tests/programs/sort.cpp": (26, ""),
                "tests/programs/numeric.cpp": (29, ""),
                "tests/programs/hello.cpp": (0, "hello cfcpp, answer = 42 ff\n"),
                "tests/programs/view.cpp": (0, "world 3\n"),
                "tests/programs/strings.cpp": (0, "cfcpp! value = -42\n"),
                "tests/programs/stdio.cpp": (0, "'+0000042/0xff' -12 99 -1024 0.125 1e-08 %\n"),
            }
            with tempfile.TemporaryDirectory() as tmp:
                for file, (rc, stdout) in samples.items():
                    src = ROOT / file
                    for year in (20, 23, 26):
                        with self.subTest(source=file, standard=year):
                            result = json.loads(tool("", "--run", "--json", f"-std=c++{year}", src))
                            self.assertEqual(result["result"], rc)
                            self.assertEqual(result["stdout"], stdout)
                    for level in ("-O0", "-O2"):
                        with self.subTest(source=file, optimization=level):
                            raw = tool("fe", src)
                            optimized = tool("opt", level, input=raw)
                            result = json.loads(tool("vm", input=optimized))
                            self.assertEqual((result["result"], result["stdout"]), (rc, stdout))
                            exe = Path(tmp) / "program"
                            tool("", level, src, "-o", exe)
                            p = subprocess.run([exe], capture_output=True, text=True, timeout=3)
                            self.assertEqual((p.returncode, p.stdout), (rc, stdout))

        def test_source_cross(self):
            with tempfile.TemporaryDirectory() as tmp:
                for target in TARGETS:
                    with self.subTest(target=target):
                        src = ROOT / "tests/programs/value.cpp"
                        exe = Path(tmp) / "program"
                        options = ["-O2", "--target=" + target, "-ffreestanding"]
                        tool("", *options, "-c", src, "-o", exe)
                        linker = "ld" if target == "x86_64-linux" else "ld.lld" if target.endswith("linux") else \
                                 "ld64.lld" if target.endswith("darwin") else "lld-link"
                        if not shutil.which(linker):
                            self.skipTest(linker)
                        tool("", *options, src, "-o", exe)
                        if target.endswith("linux"):
                            emu = "qemu-" + target.split("-")[0]
                            if target != "x86_64-linux" and not shutil.which(emu):
                                self.skipTest(emu)
                            cmd = [exe] if target == "x86_64-linux" else [emu, exe]
                            self.assertEqual(subprocess.run(cmd, timeout=3).returncode, 37)
                        elif __import__("importlib.util").util.find_spec("unicorn"):
                            from emulate import execute
                            self.assertEqual(execute(exe, target), 37)

        def test_semantics(self):
            samples = [
                ("int main(){ int x=4; int y=0; return x ? 42 : 1/y; }", 42),
                ("int main(){ int a=5; int& r=a; r++; return a; }", 6),
                ("int main(){ int *p=new int[2]{}; p[0]=5; int n=p[0]+p[1];delete[] p;return n;}", 5),
                ("consteval int f(int n){return n+1;}int main(){return f(41);}", 42),
                ("constexpr int f(){if consteval {return 1;}else{return 2;}}static_assert(f()==1);int main(){return f();}", 2),
                ("int main(){int x=1; switch(x){case 1:x+=4;break;default:x=7;}return x;}", 5),
                ("int main(){int i=0;do{++i;}while(i<7);return i;}", 7),
                ("int main(){return int(2.5*10.0 + 17.0);}", 42),
                ("int main(){int n=0; if(false && ++n) return 2; if(true || ++n)return n;}", 0),
                ("int main(){unsigned n=0; return --n==4294967295u;}", 1),
            ]
            for source, expected in samples:
                with self.subTest(source=source):
                    result = json.loads(tool("", "--run", "--json", "-", input=source))
                    self.assertEqual(result["result"], expected)

        def test_ill_formed(self):
            bad = [
                "static_assert(2+2==5);", "int main(){return missing;}",
                "int main(){const int x=1;x=2;}", "int main(){int x{4.3};}",
                "constexpr int n = 1/0;", "int main(){int x; int x;}",
                "int main(){int& p=42;}", "int main(){break;}", "int f(){return;}",
                "consteval int f(int n){return n+1;}int main(){int x=1;return f(x);}",
            ]
            for src in bad:
                with self.subTest(source=src):
                    diag = json.loads(tool("check", "-", input=src, ok=False))
                    self.assertEqual(diag["severity"], "error")
                    self.assertEqual(diag["location"]["line"], 1)

        def test_headers(self):
            for year, count in [(20, 124), (23, 134), (26, 144)]:
                with self.subTest(year=year):
                    data = json.loads(tool("check", "--headers", f"-std=c++{year}"))
                    self.assertEqual(data["total"], count)
                    self.assertEqual(count, data["missing"] + data["rejected"] + data["accepted"])
                    self.assertEqual([h for h in data["headers"] if h["status"] == "rejected"], [])
                    self.assertEqual(len({h["name"] for h in data["headers"]}), count)
                    self.assertTrue({"array", "string", "vector", "iostream", "stdio.h"} <=
                                    {h["name"] for h in data["headers"] if h["status"] == "accepted"})
            without = json.loads(tool("check", "--headers", "-nostdinc"))
            self.assertEqual(without["total"], without["missing"])

        def test_matrix(self):
            src = "constexpr int f(){ if consteval {return 2;} return 1; }"
            modes = json.loads(tool("check", "--matrix", "-", input=src))["sources"][0]["modes"]
            self.assertEqual([m["status"] for m in modes], ["rejected", "accepted", "accepted"])
            self.assertEqual(modes[0]["diagnostic"]["code"], "E.version")

        def test_c_headers(self):
            src = """#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <iso646.h>
#include <assert.h>
#define NDEBUG
#include <assert.h>
int main(){ int32_t n = -42; assert(++n); if(true and n < 0) printf("%d", abs(n)); }
"""
            result = json.loads(tool("", "--run", "--json", "-", input=src))
            self.assertEqual((result["result"], result["stdout"]), (0, "42"))

        def test_library_diagnostics(self):
            for header, src, reason in [
                ("vector", "std::vector<int> v{1, 2}; return v[2];", "precondition"),
                ("vector", "std::vector<int> v{1}; auto p=v.data(); v.reserve(9); return *p;", "lifetime"),
                ("string", 'auto p=std::string("hi").data(); return *p;', "lifetime"),
                ("string", 'auto p=std::string("hi").data(); p[0]=1;', "lifetime"),
                ("cstdio", 'char b[2]; return std::snprintf(b,4,"hello");', "bounds"),
            ]:
                with self.subTest(code=src):
                    text = f"#include <{header}>\nint main(){{{src}}}"
                    diag = json.loads(tool("", "--run", "--json", "-", input=text, ok=False))
                    self.assertEqual(diag["code"], "E.vm.ub." + reason)

        def test_ub(self):
            bad = [
                ("int a[3]={1,2,3};return a[3];", "bounds"),
                ("int n=0; return n++ + n++;", "unsequenced"),
                ("int x=2147483647; ++x;return 0;", "overflow"),
                ("int *p=new int(42);delete p;return *p;", "lifetime"),
                ("int *p;{int n=3;p=&n;}return *p;", "lifetime"),
                ("int *p=new int(42);delete[] p;", "deallocation"),
                ("int n=1; return n<<32;", "shift"),
                ("int n=0; return 42/n;", "division"),
                ("int n; return n;", "uninitialized"),
                ("int *p=nullptr; return *p;", "null"),
                ("int a=1; int b=3; return &a-&b;", "pointer-difference"),
            ]
            for code, reason in bad:
                with self.subTest(code=code):
                    src = f"int main() {{\n{code}\n}}"
                    result = json.loads(tool("", "--run", "-O2", "--json", "-", input=src, ok=False))
                    self.assertEqual(result["code"], "E.vm.ub." + reason)
                    self.assertEqual(result["location"]["line"], 2)

    return Source
