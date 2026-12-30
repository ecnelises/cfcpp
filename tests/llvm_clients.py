"""Optional LLVM symbol, disassembly, IR and profile clients on Windows x64."""
import re
import struct

import llvm_bitcode
import llvm_inspect
from llvm_archive import tool_libraries
from llvm_windows import checksum


INTRINSICS = "include/llvm/IR/intrinsics_gen.vcxproj"
SYMBOLS = llvm_inspect.COMMON + llvm_inspect.DEBUG + (
    "DebugInfoBTF", "DebugInfoGSYM", "DebugInfoMSF", "DebugInfoPDB", "Symbolize")
X86 = ("MCDisassembler", "X86Desc", "X86Info")
PROFILES = SYMBOLS + ("ProfileData",)
WRITER = PROFILES + ("Analysis", "BitWriter", "FrontendHLSL")


def projects(args):
    """Validate all direct edges, including the generators, before compilation."""
    config = args.build / "include/llvm/Config/llvm-config.h"
    if "#define LLVM_ENABLE_DIA_SDK 0" not in config.read_text(encoding="utf-8").splitlines():
        raise ValueError("the native PDB client tests require LLVM_ENABLE_DIA_SDK=OFF")
    result = {}

    def add(tool, libraries, reuse=("TargetParser",), options=(), intrinsics=False):
        generated = [f"tools/{tool}/{name}OptsTableGen.vcxproj" for name in options]
        if intrinsics:
            generated.append(INTRINSICS)
        files = tool_libraries(args, tool, libraries, reuse=reuse, generated=generated)
        result[tool] = (reuse, {name: files[name] for name in libraries}, options)

    if args.dump_tools:
        mc = ("CodeGenTypes", "Option", "TargetParser")
        add("llvm-nm", SYMBOLS + X86 + ("X86AsmParser",), mc, ("Nm",), True)
        add("llvm-objdump", SYMBOLS + X86 + ("Debuginfod", "X86Disassembler"), mc,
            ("Objdump", "Otool"))
        add("llvm-symbolizer", SYMBOLS + ("Debuginfod",), llvm_inspect.REUSED, ("Symbolizer",))
    if args.ir_tools:
        add("llvm-as", WRITER, intrinsics=True)
        add("llvm-cat", WRITER)
        add("llvm-bcanalyzer", llvm_bitcode.LIBRARIES, intrinsics=True)
        add("llvm-profdata", PROFILES + ("Debuginfod",), intrinsics=True)
        add("llvm-cxxmap", PROFILES)
    return result


def compile_tools(build, projects):
    headers = build.work / "include"
    build.info["revision_header"] = checksum(build.build / "include/llvm/Support/VCSRevision.h")
    flags = [] if build.driver else ["/Zc:preprocessor"]
    for tool, (reuse, libraries, options) in projects.items():
        links = [build.existing_library(key) for key in reuse]
        for name, path in libraries.items():
            links.append(build.component_library(name, path, prepend=[headers], extra=flags,
                                                 timeout=600, memory_mib=3584))
        includes = [headers]
        if options:
            directory = build.work / "tools" / tool
            for table in options:
                name = table + "Opts.inc" if len(options) > 1 else "Opts.inc"
                if not (directory / name).is_file():
                    raise ValueError(f"missing generated option table {tool}/{name}")
            includes.insert(0, directory)
        main = build.compile_component(tool, prepend=includes, extra=flags,
                                       timeout=600, memory_mib=3584)
        build.link(tool, main, libraries=links)
        print(build.target, tool, "linked", flush=True)


def metadata_diagnostic(first, second):
    # LLVM's verifier prints an address for unresolved metadata nodes.
    # Preserve the address equality relation within each diagnostic, so
    # two different nodes cannot compare equal to two uses of one node.
    def canonical(data):
        nodes = {}
        parts = re.split(rb"(?<=metadata )(<0x[0-9a-fA-F]+>)", data)
        return parts[::2], [nodes.setdefault(p, len(nodes)) for p in parts[1::2]]

    return first != second and canonical(first) == canonical(second)


def summary(name, rows):
    raw = [row for row in rows if not row["match"]]
    failures = [row for row in raw if not row.get("variable_diagnostic")]
    accepted = sum(not row["results"]["cl"]["status"] for row in rows)
    print(name, len(rows), "invocations,", accepted, "reference successes,",
          len(rows) - accepted, "reference rejections,", len(raw), "raw differences,",
          len(failures), "unexplained", flush=True)
    if failures or not accepted:
        raise ValueError(f"{name} comparison failed: {failures[:2]}")


def check_dump(args, builds, report):
    rows = report["dump_tools"] = []
    observe = llvm_inspect.observer(builds, rows)
    test = args.source / "llvm/test"
    nm, dump, symbolizer = "llvm-nm", "llvm-objdump", "llvm-symbolizer"
    for tool in (nm, dump, symbolizer):
        observe(tool, ["--version"])
        observe(tool, ["--help"])
        observe(tool, ["--bad-option"], 1)
    images = ["frame.obj", "msvc.obj", "native.obj", "app.exe"]
    for flags in ([], ["--demangle"], ["-n", "--print-size"], ["--defined-only", "-A"],
                  ["--undefined-only"], ["-f", "posix"], ["--format=sysv"]):
        observe(nm, [*flags, *images])
    for image in images:
        for flags in (["-d", "-r"], ["-d", "--x86-asm-syntax=intel"],
                      ["-h", "-t"], ["--unwind-info"], ["-s"]):
            observe(dump, [*flags, image], repeat=True)
    for image in ("names.lib", "options.lib"):
        observe(nm, ["--print-armap", image])
        observe(dump, ["-a", "-h", image])
    for tool in (nm, dump):
        observe(tool, (["-h"] if tool == dump else []) + ["garbage.bin"], 1)
    for path in llvm_inspect.inspection_inputs(test):
        # These object files can target architectures other than X86.
        # Inspect their containers without requesting a foreign disassembler.
        # Include section symbols even when there are no external names.
        observe(nm, ["--demangle", "--debug-syms", str(path)], None)
        observe(nm, ["--demangle", "--format=sysv", str(path)], None)
        observe(dump, ["-h", "-r", "-t", str(path)], None)
    directory = test / "tools/llvm-symbolizer/Inputs"
    for file, offsets, flags in (
        ("coff-dwarf.exe", ["0x5009", "0x5038"], ["--relative-address"]),
        ("coff-exports.exe", ["0x500A", "0x5038", "0x504B"], ["--relative-address"]),
        ("addr.exe", ["0x40054d", "0x400558"], []),
    ):
        path = directory / file
        report["fixtures"][str(path)] = checksum(path)
        base = ["--obj=" + str(path), *flags]
        for mode in (["--inlining"], ["--no-inlines", "--functions=short"],
                     ["--output-style=JSON"], ["--pretty-print", "--addresses"]):
            observe(symbolizer, [*base, *mode, *offsets])
        observe(symbolizer, base, data=("\n".join(offsets) + "\n").encode())
    summary("Symbol tools", rows)


def is_bitcode(data):
    # Darwin modules have an LLVM wrapper with a little-endian offset
    # and byte count. Check the embedded bitcode as well as its bounds.
    if data.startswith(b"\xde\xc0\x17\x0b"):
        if len(data) < 16:
            return False
        offset, size = struct.unpack_from("<II", data, 8)
        if offset < 16 or offset + size > len(data):
            return False
        data = data[offset:offset + size]
    return data.startswith(b"BC\xc0\xde")


def check_ir(args, builds, report):
    rows = report["ir_tools"] = []
    observe = llvm_inspect.observer(builds, rows)
    test = args.source / "llvm/test"
    assembler, analyzer = "llvm-as", "llvm-bcanalyzer"
    for tool in (assembler, analyzer, "llvm-cat", "llvm-profdata", "llvm-cxxmap"):
        observe(tool, ["--version"])
        observe(tool, ["--help"])
        observe(tool, ["--bad-option"], 1)

    modules = [
        b'define i32 @f(i32 %a) { %v = mul i32 %a, 7\n ret i32 %v }\n',
        b'declare i32 @f(i32)\ndefine i32 @g() { %v = call i32 @f(i32 6)\n ret i32 %v }\n',
    ]
    for i, data in enumerate(modules):
        name = f"module{i}.bc"
        observe(assembler, ["-o", name], data=data, dest=name)
        observe(analyzer, ["-dump", name])
        observe("llvm-dis", ["-o", "-", name])
    for flags, name in (([], "pair.bc"), (["-b"], "pair-binary.bc")):
        observe("llvm-cat", [*flags, "module0.bc", "module1.bc", "-o", name], dest=name)
        observe(analyzer, ["-dump", name])
    observe(assembler, ["-o", "-"], 1, data=b"define i32 @bad() { ret i8 1 }\n")
    observe(analyzer, ["-dump"], 1, data=b"invalid bitcode")

    profile = test / "tools/llvm-profdata/Inputs"
    paths = sorted(profile.glob("*.proftext")) + sorted(profile.glob("*.profraw"))
    if not paths:
        raise ValueError(f"no profile inputs under {profile}")
    fixtures = report.setdefault("fixtures", {})
    for path in paths:
        fixtures[str(path)] = checksum(path)
        observe("llvm-profdata", ["show", "--all-functions", "--counts", str(path)],
                0 if path.name == "basic.proftext" else None, fixture=path.name)
    basic = profile / "basic.proftext"
    dest = "merged.profdata"
    observe("llvm-profdata", ["merge", "-num-threads=1", "-o", dest, str(basic)], dest=dest)
    observe("llvm-profdata", ["show", "--all-functions", "--counts", dest])

    remap = test / "tools/llvm-cxxmap/Inputs"
    for filename in ("before.sym", "after.sym", "remap.map", "expected"):
        fixtures[str(remap / filename)] = checksum(remap / filename)
    dest = "symbols.txt"
    argv = [str(remap / "before.sym"), str(remap / "after.sym"), "-r", str(remap / "remap.map"),
            "-o", dest, "-Wambiguous", "-Wincomplete"]
    _, _, _, mapped = observe("llvm-cxxmap", argv, dest=dest)
    if not mapped or mapped.splitlines() != (remap / "expected").read_bytes().splitlines():
        raise ValueError("llvm-cxxmap reference differs from the LLVM fixture")
    summary("IR and profile tools", rows)

    # Feed each whole file to the tool as-is. This is a differential
    # experiment, not execution of the lit commands embedded in comments.
    # Invalid inputs are retained and reported separately from successful
    # reads. Compare binary stdout before passing it to both disassemblers.
    for directory in ("Assembler", "Bitcode"):
        rows = report["ir_" + directory] = []
        observe = llvm_inspect.observer(builds, rows)
        for path in sorted((test / directory).glob("*.ll")):
            status, out, _, _ = observe(assembler, ["-o", "-"], None, data=path.read_bytes(),
                                        fixture=path.name, diagnostic=metadata_diagnostic)
            if not status and rows[-1]["match"]:
                if not is_bitcode(out):
                    raise ValueError(f"llvm-as did not emit bitcode for {path}")
                observe("llvm-dis", ["-o", "-"], data=out, fixture=path.name)
        summary(directory + " IR", rows)

    rows = report["bitcode_analyzer"] = []
    observe = llvm_inspect.observer(builds, rows)
    for path in sorted((test / "Bitcode").glob("*.bc")):
        observe(analyzer, ["-dump"], None, data=path.read_bytes(), fixture=path.name)
    summary("Bitcode analyzer", rows)
