#!/usr/bin/env python3
"""Link and execute mixed x64 C++ objects and libraries with the MSVC CRT."""
import argparse
from contextlib import chdir
from pathlib import Path
import tempfile

from windows import run


def check(compiler, reference, librarian):
    source = Path(__file__).resolve().parent / "abi" / "msvc.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp abi ") as tmp, chdir(tmp):
        exe = Path("mixed.exe").resolve()
        libraries = Path("library path")
        libraries.mkdir()
        archive = libraries / "peer.lib"
        target = "--target=x86_64-pc-windows-msvc"
        for level in ("/Od", "/O2"):
            run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD",
                "/GS-", "/c", level, source, "/Fopeer.obj")
            run(librarian, "/nologo", "/out:" + str(archive), "peer.obj")
            for opt in ("-O0", "-O2"):
                run(compiler, target, "-std=c++20", opt, "-c", source, "-o", "caller.obj")
                for peer in (["peer.obj"], ["-L" + str(libraries), "-lpeer"]):
                    run(compiler, target, "caller.obj", *peer, "-o", exe)
                    run(exe, expected=42)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=Path("build/bin/cfcpp.exe"))
    parser.add_argument("--reference", default="cl.exe")
    parser.add_argument("--lib", default="lib.exe")
    args = parser.parse_args()
    check(args.compiler.resolve(), args.reference, args.lib)
    print("8 mixed x64 C++ executions passed")
