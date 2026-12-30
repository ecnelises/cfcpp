"""Exercise llvm-dis on the upstream bitcode compatibility corpus."""
from hashlib import sha256

from llvm_archive import run_tool, tool_libraries
from llvm_windows import checksum


TOOL = "llvm-dis"
LIBRARIES = ("BinaryFormat", "BitReader", "BitstreamReader", "Core", "Remarks")
MODES = ((), ("--show-annotations",), ("--preserve-ll-uselistorder",))


def projects(args):
    return tool_libraries(args, TOOL, LIBRARIES, reuse=("TargetParser",),
                          generated=("include/llvm/IR/intrinsics_gen.vcxproj",))


def compile_tool(build, projects):
    includes = [build.work / "include"]
    flags = [] if build.driver else ["/Zc:preprocessor"]
    libs = [build.existing_library("TargetParser")]
    for name in LIBRARIES:
        # llvm-mc and llvm-dis share the same BinaryFormat project.
        libs.append(build.component_library(name, projects[name], prepend=includes, extra=flags))
    main = build.compile_component(TOOL, prepend=includes, extra=flags)
    build.link(TOOL, main, libraries=libs)


def check_files(args, builds, report):
    # Keep every top-level fixture, including obsolete and rejected files.
    # A matching nonzero result is diagnostic agreement, never a success
    # reading bitcode. Compare the complete output streams for both cases.
    root = args.source / "llvm/test/Bitcode"
    files = sorted(root.glob("*.bc"))
    if not files:
        raise ValueError(f"no bitcode fixtures under {root}")
    results = report["bitcode"] = []
    for path in files:
        data = path.read_bytes()
        for mode in MODES:
            argv = [*mode, "-o", "-"]
            entries = {}
            for build in builds:
                status, out, err = run_tool(build.work / (TOOL + ".exe"), argv, data)
                if not status and not out:
                    raise ValueError(f"missing IR for {path} in {build.target}")
                entries[build.target] = {"status": status, "size": len(out),
                                         "stdout": sha256(out).hexdigest(),
                                         "stderr": sha256(err).hexdigest()}
            first, second = entries.values()
            results.append({"file": path.name, "input": sha256(data).hexdigest(), "argv": argv,
                            "results": entries, "match": first == second})
    failures = [row for row in results if not row["match"]]
    accepted = sum(not row["results"]["cl"]["status"] for row in results)
    print(TOOL, len(files), "files,", accepted, "reference reads,",
          len(results) - accepted, "reference rejections,", len(failures), "differences", flush=True)
    if failures or not accepted:
        raise ValueError(f"bitcode comparison failed: {[r['file'] for r in failures[:8]]}")
