"""Exercise upstream LLVM linking, optimization, X86 code generation and JIT."""
from hashlib import sha256

import llvm_clients
import llvm_inspect
import llvm_mc
from llvm_windows import LIMIT, capture, checksum, decode


TARGET = b'target triple = "x86_64-pc-windows-msvc"\n'
WEIGHTED = b"""
define i32 @weighted(i32 %a, i32 %b) {
  %twice = mul i32 %b, 2
  %sum = add i32 %a, %twice
  ret i32 %sum
}
"""
ANSWER = b"""
declare i32 @adjust(i32)
define i32 @answer(i32 %a, i32 %b) uwtable {
  %value = call i32 @weighted(i32 %a, i32 %b)
  %out = notail call i32 @adjust(i32 %value)
  ret i32 %out
}
"""
JIT = TARGET + WEIGHTED + b"""
define i32 @main() {
  %value = call i32 @weighted(i32 12, i32 15)
  ret i32 %value
}
"""


def check_link(builds, report):
    rows = report["link_tools"] = []
    observe = llvm_inspect.observer(builds, rows)
    for name, source in (("weight", WEIGHTED),
                         ("use", b"declare i32 @weighted(i32, i32)\n" + ANSWER),
                         ("changed", WEIGHTED.replace(b"%b, 2", b"%b, 3"))):
        bc = name + ".bc"
        observe("llvm-as", ["-o", bc], data=TARGET + source, dest=bc)
    observe("llvm-link", ["use.bc", "weight.bc", "-o", "linked.bc"], dest="linked.bc")
    _, text, _, _ = observe("llvm-dis", ["linked.bc", "-o", "-"])
    if any(b"define i32 @" + name not in text for name in (b"weighted", b"answer")):
        raise ValueError("linked bitcode is missing a definition")
    observe("llvm-link", ["weight.bc", "changed.bc", "-o", "-"], 1)
    observe("llvm-extract", ["--func=weighted", "linked.bc", "-o", "only.bc"], dest="only.bc")
    _, text, _, _ = observe("llvm-dis", ["only.bc", "-o", "-"])
    if b"define i32 @weighted" not in text or b"define i32 @answer" in text:
        raise ValueError("unexpected extracted function set")
    observe("llvm-extract", ["--func=absent", "linked.bc", "-o", "-"], 1)
    observe("llvm-diff", ["weight.bc", "changed.bc"], 1)
    llvm_clients.summary("IR linking and extraction", rows)
    for build in builds:
        # An equivalent pair produces no output at all.
        p = capture([build.program("llvm-diff"), "weight.bc", "only.bc"], cwd=build.work,
                    timeout=60, memory_mib=1024, file_mib=16, output_bytes=LIMIT)
        report.setdefault("equal_ir", {})[build.target] = p.returncode
        if p.returncode or p.stdout or p.stderr:
            raise ValueError(f"{build.target} extracted IR differs: " + decode(p.stderr[:500]))


def check_windows_object(builds, report, name, rows, source, obj):
    """Inspect unwind information and link both original and archived objects."""
    observe = llvm_inspect.observer(builds, rows)
    objects = [llvm_mc.check_frame(build.work / obj) for build in builds]
    observe("llvm-readobj", ["--unwind", "--relocations", obj])
    observe("llvm-objdump", ["-dr", obj])
    stripped, lib = name + "-stripped.obj", name + ".lib"
    observe("llvm-objcopy", ["--strip-debug", obj, stripped], dest=stripped)
    for build in builds:
        llvm_mc.check_frame(build.work / stripped)
    observe("llvm-ar", ["rcsD", lib, stripped], dest=lib)
    _, listing, _, _ = observe("llvm-ar", ["t", lib])
    if listing.splitlines() != [stripped.encode()]:
        raise ValueError("unexpected archive members")
    _, contents, _, _ = observe("llvm-ar", ["p", lib, stripped])
    if contents != (builds[0].work / stripped).read_bytes():
        raise ValueError("archive member differs from its input")
    observe("llvm-ar", ["t", "missing.lib"], 1)
    observe("llvm-objcopy", ["--bad-argument", obj, "unknown.obj"], 1)
    llvm_clients.summary(name + " Windows objects and archives", rows)
    results = report[name + "_coff"] = {"source": sha256(source).hexdigest(),
                                       "object": checksum(objects[0]),
                                       "stripped": checksum(builds[0].work / stripped),
                                       "archive": checksum(builds[0].work / lib),
                                       "direct": [], "archived": []}
    llvm_mc.run_callers(builds, objects, results["direct"], name)
    llvm_mc.run_callers(builds, [build.work / lib for build in builds],
                        results["archived"], name + "-archive")
    print(name, "and llvm-ar passed all 8 mixed caller executions", flush=True)


def check_archives(builds, report):
    rows = report["archive_tools"] = []
    observe = llvm_inspect.observer(builds, rows)
    obj = "archive-frame.obj"
    observe("llvm-mc", [llvm_mc.WINDOWS, "-filetype=obj", "-o", obj],
            data=llvm_mc.FRAME, dest=obj)
    check_windows_object(builds, report, "archive", rows, llvm_mc.FRAME, obj)


def check_codegen(builds, report):
    rows = report["codegen_tools"] = []
    observe = llvm_inspect.observer(builds, rows)
    source = TARGET + WEIGHTED + ANSWER
    # The returned value is shared with the assembler test. A notail
    # call to adjust requires a real Win64 stack frame and unwind data.
    observe("opt", ["-passes=default<O2>", "-o", "optimized.bc"],
            data=source, dest="optimized.bc")
    observe("opt", ["-passes=verify", "-S", "optimized.bc", "-o", "-"])
    observe("opt", ["-passes=unknown-pass", "-o", "-"], 1, data=source)
    observe("llc", ["-O0", "-filetype=asm", "-o", "-"], data=source)
    observe("llc", ["-O2", "-filetype=asm", "optimized.bc", "-o", "-"])
    obj = "optimized.obj"
    observe("llc", ["-O2", "-filetype=obj", "optimized.bc", "-o", obj], dest=obj)
    check_windows_object(builds, report, "codegen", rows, source, obj)


def check_jit(builds, report):
    results = report["jit"] = {"source": sha256(JIT).hexdigest(), "executions": []}
    for build in builds:
        source = build.work / "jit.ll"
        source.write_bytes(JIT)
        for level in ("-O0", "-O2"):
            p = capture([build.program("lli"), level, source], cwd=build.work,
                        timeout=90, memory_mib=2048, file_mib=64, output_bytes=LIMIT)
            results["executions"].append({"target": build.target, "level": level,
                                          "status": p.returncode,
                                          "stdout": sha256(p.stdout).hexdigest(),
                                          "stderr": sha256(p.stderr).hexdigest()})
            if p.returncode != 42 or p.stdout or p.stderr:
                raise ValueError(f"{build.target} lli {level} returned {p.returncode}: "
                                 + decode(p.stderr[:500]))
    print("lli returned 42 at O0 and O2 for", len(builds), "builds", flush=True)
