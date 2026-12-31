"""Build and exercise LLVM's X86 assembler with independently generated tables."""
from hashlib import sha256
from pathlib import Path
import struct

from llvm_archive import run_tool, tool_libraries
from llvm_objects import amd64_object
from llvm_windows import LIMIT, capture, checksum, decode, invoke


TOOL = "llvm-mc"
WINDOWS = "-triple=x86_64-pc-windows-msvc"
X86 = Path("lib/Target/X86")
HEADERS = {X86 / ("X86Gen" + name + ".inc") for name in (
    "AsmMatcher", "AsmWriter", "AsmWriter1", "DisassemblerTables", "InstrInfo",
    "InstrMapping", "MnemonicTables", "RegisterInfo", "SubtargetInfo")}
REGISTER_INFO = X86 / "X86GenRegisterInfo.inc"
REGISTER_PARTS = [X86 / ("X86GenRegisterInfo" + part + ".inc")
                  for part in ("Enums", "Header", "MCDesc", "TargetDesc")]

# Assemble a call to a symbol defined by the C++ caller. The frame uses
# Windows shadow space and generates unwind metadata and relocations.
FRAME = b""".text
.globl answer
.def answer; .scl 2; .type 32; .endef
.seh_proc answer
answer:
  subq $40, %rsp
  .seh_stackalloc 40
  .seh_endprologue
  leal (%rcx,%rdx,2), %ecx
  callq adjust
  addq $40, %rsp
  retq
.seh_endproc
"""
CALLER = """extern "C" int answer(int, int);
extern "C" int adjust(int value) { return value + 3; }
int main() {
  if (answer(-4, 5) != 9) return 1;
  return answer(13, 13);
}
"""
ENCODE = b".text\n.globl inc2\ninc2:\n leal 2(%rcx), %eax\n retq\n"
DECODE = b"0x8d 0x41 0x02 0xc3\n"


def examples():
    return [
        (["--version"], None, 0),
        (["--help"], None, 0),
        ([WINDOWS, "-show-encoding"], ENCODE, 0),
        ([WINDOWS, "-show-inst", "-output-asm-variant=1"], ENCODE, 0),
        ([WINDOWS, "-x86-asm-syntax=intel", "-show-encoding"],
         b"mov rax, qword ptr [rcx+rdx*4+16]\nbswap rax\n", 0),
        ([WINDOWS, "-mattr=+avx2", "-show-encoding"], b"vpaddd %ymm1, %ymm2, %ymm3\n", 0),
        ([WINDOWS, "-disassemble"], DECODE, 0),
        ([WINDOWS, "-disassemble", "-output-asm-variant=1"], DECODE, 0),
        ([WINDOWS, "-show-encoding"], b"movq %rax, %notaregister\n", 1),
        ([WINDOWS, "-filetype=obj", "-o", "-"], b"jmp .Lundefined\n", 1),
        (["-triple=i686-pc-windows-msvc", "-show-encoding"], b"pushl %ebp\npopl %ebp\n", 0),
        (["-triple=x86_64-unknown-linux-gnu", "-filetype=obj", "-o", "-"], ENCODE, 0),
        (["-triple=x86_64-apple-darwin", "-filetype=obj", "-o", "-"], ENCODE, 0),
    ]


def additional_outputs(work, output):
    # RegisterInfo.inc forwards to four files produced by the same job.
    if output != REGISTER_INFO:
        return {}
    parts = {}
    for rel in REGISTER_PARTS:
        file = work / rel
        if not file.is_file() or not file.stat().st_size:
            raise ValueError(f"missing register table {file}")
        parts[rel.as_posix()] = {"size": file.stat().st_size, "sha256": checksum(file)}
    return parts


# llvm-tblgen and llvm-cxxfilt have already built the reusable libraries.
REUSED = ("CodeGenTypes", "TargetParser")
LIBRARIES = ("BinaryFormat", "DWARFCFIChecker", "DebugInfoDWARFLowLevel",
             "MC", "MCDisassembler", "MCParser", "X86AsmParser", "X86Desc",
             "X86Disassembler", "X86Info")


def projects(args):
    """Require the exact library closure of an X86-only llvm-mc."""
    return tool_libraries(args, TOOL, LIBRARIES, reuse=REUSED)


def compile_tool(build, projects):
    headers = [build.work / X86, build.work / "include"]
    libraries = [build.existing_library(name) for name in REUSED]
    flags = [] if build.driver else ["/Zc:preprocessor"]
    for name in LIBRARIES:
        # X86MCTargetDesc.cpp includes the generated instruction tables.
        # Limit the larger job to this component and compile one TU at a time.
        budget = {"memory_mib": 4224, "timeout": 420} if name == "X86Desc" and build.driver else {}
        objects = build.compile_component(projects[name], prepend=headers, extra=flags, **budget)
        libraries.append(build.library(name, objects))
    main = build.compile_component(TOOL, prepend=headers, extra=flags)
    build.link(TOOL, main, libraries=libraries)


def assemble(build):
    name = "answer.obj"
    argv = [WINDOWS, "-filetype=obj", "-o", name]
    status, out, err = run_tool(build.work / (TOOL + ".exe"), argv, FRAME)
    obj = build.work / name
    if status or out or err:
        raise ValueError(f"failed to assemble {build.target} Windows frame: " + decode(err[:500]))
    return check_frame(obj)


def check_frame(obj):
    if not obj.is_file() or not amd64_object(obj):
        raise ValueError(f"invalid Windows frame object {obj}")
    data = obj.read_bytes()
    count = struct.unpack_from("<H", data, 2)[0]
    sections = {}
    for i in range(count):
        pos = 20 + i * 40
        key = data[pos:pos + 8].rstrip(b"\0")
        size, = struct.unpack_from("<I", data, pos + 16)
        relocations, = struct.unpack_from("<H", data, pos + 32)
        sections[key] = (size, relocations)
    for key in (b".text", b".pdata", b".xdata"):
        if key not in sections or not sections[key][0]:
            raise ValueError(f"missing COFF section {key} in {obj}")
    if not sections[b".text"][1] or not sections[b".pdata"][1]:
        raise ValueError(f"missing call or unwind table relocations in {obj}")
    return obj


def check_objects(builds, report):
    objects = [assemble(build) for build in builds]
    if objects[0].read_bytes() != objects[1].read_bytes():
        raise ValueError("llvm-mc generated different Windows objects")
    results = report["mc_coff"] = {"source": sha256(FRAME).hexdigest(),
                                    "object": checksum(objects[0]), "executions": []}
    run_callers(builds, objects, results["executions"])
    print(TOOL, "matched Windows COFF, 4 caller executions returned 42", flush=True)


def run_callers(builds, objects, executions, label=None):
    """Link every generated input with callers from both compilers."""
    # The object inspection suite consumes the original llvm-mc fixtures.
    suffix = "-" + label if label else ""
    for build in builds:
        source = build.work / "caller.cpp"
        source.write_text(CALLER, encoding="utf-8")
        obj = build.work / f"caller{suffix}.obj"
        if build.driver:
            driver = [build.driver, "--target=" + build.target]
            compile_args = [*driver, f"-std=c++{build.year}", f"-O{build.opt}",
                            "-c", source, "-o", obj]
        else:
            driver = ["cl", "/nologo", "/MD"]
            compile_args = [*driver, "/std:c++20", "/Od", "/c", source, "/Fo" + str(obj)]
        invoke(build.work, compile_args)
        if not amd64_object(obj):
            raise ValueError(f"invalid Windows caller {obj}")
        for assembler, generated in zip(builds, objects, strict=True):
            exe = build.work / f"call{suffix}-{assembler.target}.exe"
            output = ["-o", exe] if build.driver else ["/Fe" + str(exe)]
            invoke(build.work, [*driver, obj, generated, *output])
            p = capture([exe], cwd=build.work, timeout=15, memory_mib=256,
                        file_mib=16, output_bytes=LIMIT)
            if p.returncode != 42 or p.stdout or p.stderr:
                raise ValueError(f"{assembler.target} {label or TOOL} with {build.target} caller "
                                 f"returned {p.returncode}")
            executions.append({"assembler": assembler.target, "caller": build.target,
                               "result": p.returncode, "input": checksum(generated),
                               "caller_object": checksum(obj), "exe": checksum(exe)})
