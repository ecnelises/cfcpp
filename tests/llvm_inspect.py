"""Check object readers and the Windows resource compiler on shared inputs."""
from hashlib import sha256
from pathlib import Path
from shutil import copyfile
from xml.etree import ElementTree

from llvm_archive import run_tool, tool_libraries
from llvm_objects import amd64_object
from llvm_windows import checksum


OPTIONS = {"llvm-size": ("Size",), "llvm-strings": ("Strings",),
           "llvm-rc": ("Rc", "Windres"), "llvm-readobj": ("Readobj",)}
REUSED = ("Option", "TargetParser")
COMMON = ("AsmParser", "BinaryFormat", "BitReader", "BitstreamReader", "Core",
          "DebugInfoDWARFLowLevel", "IRReader", "MC", "MCParser", "Object",
          "Remarks", "TextAPI")
DEBUG = ("DebugInfoCodeView", "DebugInfoDWARF")


def projects(args):
    result = {}
    for tool, tables in OPTIONS.items():
        generated = [f"tools/{tool}/{name}OptsTableGen.vcxproj" for name in tables]
        libraries = COMMON + DEBUG if tool == "llvm-readobj" else COMMON
        files = tool_libraries(args, tool, libraries, reuse=REUSED, generated=generated)
        result[tool] = {name: files[name] for name in libraries}
    return result


def support_inputs(args):
    # LLVMSupport's direct ClCompile entries do not include the separate
    # C and MASM object library used by the object readers. Both builds
    # use the same Release objects, never a prebuilt C++ Support library.
    root = args.build / "lib/Support"
    dependency = root / "BLAKE3/LLVMSupportBlake3.vcxproj"
    directory = (dependency.parent / (dependency.stem + ".dir/Release")).resolve(strict=True)
    directory.relative_to(args.build)
    tree = ElementTree.parse(dependency)
    expected = set()
    for kind in ("ClCompile", "MASM"):
        entries = tree.findall(f".//{{*}}{kind}[@Include]")
        if not entries:
            raise ValueError(f"missing {kind} entries in {dependency}")
        for entry in entries:
            path = (dependency.parent / entry.attrib["Include"]).resolve(strict=True)
            path.relative_to(args.source)
            expected.add(directory / (path.stem + ".obj"))
    files = []
    for item in ElementTree.parse(root / "LLVMSupport.vcxproj").findall(".//{*}Object[@Include]"):
        path = (root / item.attrib["Include"].replace("$(Configuration)", "Release")).resolve(
            strict=True)
        if path not in expected or not amd64_object(path):
            raise ValueError(f"unexpected LLVMSupport object {path}")
        files.append(path)
    if len(files) != len(expected) or set(files) != expected:
        raise ValueError(f"incomplete or duplicate object library from {dependency}")
    return files


def compile_tools(build, projects):
    headers = build.work / "include"
    # The revision header comes from the llvm_vcsrevision_h target. The
    # generated LLVM and tool option tables must come from this build.
    revision = build.build / "include/llvm/Support/VCSRevision.h"
    build.info["revision_header"] = checksum(revision)
    flags = [] if build.driver else ["/Zc:preprocessor"]
    for tool, libraries in projects.items():
        links = [build.existing_library(key) for key in REUSED]
        for name, path in libraries.items():
            links.append(build.component_library(name, path, prepend=[headers], extra=flags,
                                                 timeout=480, memory_mib=3264))
        options = build.work / "tools" / tool
        for table in OPTIONS[tool]:
            base = table if table == "Windres" else ""
            if not (options / (base + "Opts.inc")).is_file():
                raise ValueError(f"missing generated table for {tool}: {table}")
        main = build.compile_component(tool, prepend=[options, headers], extra=flags,
                                       timeout=600, memory_mib=3264)
        build.link(tool, main, libraries=links)


def inspection_inputs(test):
    for kind, names in (
        ("Object", "dynamic-reloc.so elf-mip64-reloc.o GNU.a IsNAN.o "
         "liblong_filenames.a libsimple_archive.a macho-archive-x86_64.a "
         "macho-bitcode-x86_64.o macho-toc64-archive-x86_64.a MacOSX.a SVR4.a"),
        ("tools/llvm-readobj/COFF", "arm64-win1.obj arm64-win2.obj codeview-types.obj "
         "codeview-inlinees.obj codeview-label.obj codeview-merging-1.obj "
         "codeview-merging-2.obj codeview-merging-anon.obj codeview-unsorted.obj"),
        ("tools/llvm-readobj/XCOFF", "needed-libs-32.o needed-libs-64.o "
         "needed-libs-empty.o xlc32-obj.o"),
        ("tools/llvm-objdump", "private-headers-x86_64.elf"),
        ("tools/llvm-objdump/COFF", "win64-unwind.exe.coff-x86_64.obj"),
        ("tools/llvm-objdump/X86", "stripped-elf.so disassemble-data.obj"),
        ("tools/llvm-objdump/MachO", "macho-tlv.o"),
        ("tools/llvm-objdump/MachO/ARM", "it-nv.o"),
        ("tools/llvm-objdump/XCOFF", "basic32.o basic64.o xcoff-section-headers.o "
         "xcoff-section-headers64.o"),
    ):
        for name in names.split():
            file = test / kind / "Inputs" / name
            yield file.resolve(strict=True)


def fixtures(builds, test, report):
    cl, cf = builds
    # Compare the same bytes and relative names, including the PE
    # timestamp. Each program still runs from its own output directory.
    copies = {"frame.obj": cl.work / "answer.obj", "msvc.obj": cl.work / "caller.obj",
              "native.obj": cf.work / "caller.obj", "app.exe": cf.work / "call-cl.exe",
              "names.lib": cl.work / "LLVMDemangle.lib", "options.lib": cf.work / "LLVMOption.lib",
              "utf8.rc": test / "tools/llvm-rc/Inputs/utf8.rc"}
    raw = {
        "garbage.bin": b"\0junkfile\x01\x02\nabc\0WIDE\0here\xff\x01\n",
        "file.rc": (b'LANGUAGE 9, 1\n42 RCDATA BEGIN 1, 2, 3, "delta", 45000L END\n'
                    b'STRINGTABLE BEGIN\n 1 "Hello"\n 17 L"Wide"\nEND\n'),
        "bad.rc": b"1 RCDATA BEGIN 15,",
    }
    report["fixtures"] = {}
    for build in builds:
        for name, source in copies.items():
            copyfile(source, build.work / name)
        for name, data in raw.items():
            (build.work / name).write_bytes(data)
        inputs = {name: checksum(build.work / name) for name in (*copies, *raw)}
        if report["fixtures"] and report["fixtures"] != inputs:
            raise ValueError("mismatched object reader inputs")
        report["fixtures"] = inputs


def observer(builds, rows):
    """Compare each exit, both streams and any requested output file."""
    def observe(tool, argv, expected=0, *, data=None, dest=None, repeat=False, fixture=None,
                diagnostic=None):
        def execute(build):
            path = build.work / dest if dest else None
            if path and path.exists():
                raise ValueError(f"preexisting result {path}")
            status, out, err = run_tool(build.work / (tool + ".exe"), argv, data)
            blob = path.read_bytes() if path and path.is_file() else None
            return status, out, err, blob

        def record(item):
            status, out, err, blob = item
            return {"status": status, "stdout": sha256(out).hexdigest(),
                    "stderr": sha256(err).hexdigest(),
                    "output": sha256(blob).hexdigest() if blob is not None else None}

        a, b = [execute(build) for build in builds]
        row = {"tool": tool, "argv": argv, "expected": expected, "dest": dest,
               "stdin": sha256(data).hexdigest() if data is not None else None,
               "results": {build.target: record(r) for build, r in zip(builds, (a, b))},
               "match": a == b and (expected is None or a[0] == expected)
                        and bool(a[1] or a[2] or a[3])}
        if fixture is not None:
            row["fixture"] = fixture
        # Keep the raw mismatch in the report. Classify variable diagnostic
        # data only if it changes on another run of *each* executable.
        if (diagnostic and a[0] == b[0] == 1 and expected is None and not dest
                and not a[1] and not b[1] and diagnostic(a[2], b[2])):
            again = [execute(build) for build in builds]
            row["rerun"] = {build.target: record(item) for build, item in zip(builds, again)}
            row["variable_diagnostic"] = all(
                item[0] == 1 and not item[1] and diagnostic(item[2], ref[2])
                for item, ref in zip(again, (a, b)))
        if dest and not expected and not a[3]:
            row["match"] = False
        if repeat:
            row["stable"] = all([execute(build) == ref for build, ref in zip(builds, (a, b))])
            row["match"] &= row["stable"]
        rows.append(row)
        return a

    return observe


def check_files(args, builds, report):
    test = args.source / "llvm/test"
    fixtures(builds, test, report)
    rows = report["object_tools"] = []
    images = ["frame.obj", "msvc.obj", "native.obj", "app.exe"]
    observe = observer(builds, rows)

    for tool in ("llvm-size", "llvm-strings", "llvm-readobj"):
        observe(tool, ["--version"])
        observe(tool, ["--help"])
        observe(tool, ["--bad-option"], 1)

    for flags in ([], ["-A"], ["-B", "-x"], ["--radix=8", "--totals"]):
        observe("llvm-size", [*flags, *images])
    observe("llvm-size", ["-A", "names.lib"])
    observe("llvm-size", ["--totals", "options.lib"])
    observe("llvm-size", ["garbage.bin"], 1)

    for flags in ([], ["-n", "5"], ["-a", "-t", "x"], ["-f", "-t", "d"]):
        observe("llvm-strings", [*flags, "garbage.bin", *images])
    observe("llvm-strings", ["-n", "3", "-"], data=b"\x00plain\x00inside text\n\x00")
    observe("llvm-strings", ["-n", "0", "garbage.bin"], 1)

    observe("llvm-rc", ["/?"])
    for stem, flags, status in [("file", [], 0), ("utf8", ["/C", "65001"], 0), ("bad", [], 1)]:
        dest = stem + ".res"
        observe("llvm-rc", ["-no-preprocess", *flags, "/FO", dest, "--", stem + ".rc"],
                status, dest=dest)

    reader = "llvm-readobj"
    modes = (["--file-headers", "--sections"], ["--symbols", "--relocations"], ["--unwind"])
    for flags in modes:
        observe(reader, [*flags, *images[:-1]])
    observe(reader, ["--coff-imports", "--coff-exports", "--unwind", "app.exe"])
    observe(reader, ["--file-headers", "--archive-headers", "names.lib"], 1)
    observe(reader, ["--file-headers", "names.lib"])
    observe(reader, ["--file-headers", "options.lib"])
    observe(reader, ["garbage.bin"], 1)
    for image in images:
        for flags in (["--symbols"], ["--relocations"], ["--unwind"], ["--coff-directives"],
                      ["--expand-relocs", "--relocations"],
                      ["--file-headers", "--sections", "--section-relocations", "--section-symbols"]):
            observe(reader, [*flags, image], repeat=True)

    for path in inspection_inputs(test):
        name = str(path)
        report["fixtures"][name] = checksum(path)
        # XCOFFDumper::printUnwindInfo unconditionally calls llvm_unreachable.
        # Its result in an optimized build cannot serve as an oracle.
        for flags in modes[:2] if "XCOFF" in path.parts else modes:
            observe(reader, [*flags, name])
        if path.name.startswith("codeview"):
            observe(reader, ["--codeview", name])
        if path.name.startswith("needed-libs"):
            observe(reader, ["--needed-libs", name])
        if path.suffix in (".elf", ".so"):
            observe(reader, ["--all", name])
    failures = [row for row in rows if not row["match"]]
    print("Object tools:", len(rows), "invocations,", len(failures), "differences", flush=True)
    if failures:
        raise ValueError(f"LLVM object or resource output differs: {failures[:2]}")
