#!/usr/bin/env python3
"""Link and execute mixed x64 C++ objects and libraries with the MSVC CRT."""
import argparse
from contextlib import chdir
from pathlib import Path
import tempfile

from windows import run


def check_templates(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "msvc_templates.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp templates ") as tmp, chdir(tmp):
        exe = Path("templates.exe").resolve()
        target = "--target=x86_64-windows-msvc"
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            for provider in (False, True):
                cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, "/Ob0", "/c", source, "/Fopeer.obj"]
                cf = [compiler, target, "-std=c++20", opt, "-c", source, "-o", "test.obj"]
                if provider:
                    cf.append("-DPROVIDER")
                else:
                    cl.append("/DPROVIDER")
                run(*cl)
                run(*cf)
                for order in (("peer.obj", "test.obj"), ("test.obj", "peer.obj")):
                    run(compiler, target, *order, "-o", exe)
                    run(exe, expected=42)


def check_unwind(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "unwind.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp unwind ") as tmp, chdir(tmp):
        exe = Path("unwind.exe").resolve()
        run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD",
            "/O2", "/c", source, "/Fowalk.obj")
        for target in ("x86_64-windows", "x86_64-windows-msvc"):
            for opt in ("-O0", "-O2"):
                args = [compiler, "--target=" + target, opt, "-ffreestanding", "-c", source]
                run(*args, "-o", "first.obj")
                run(*args, "-DSECOND_UNIT", "-o", "second.obj")
                for order in (("first.obj", "second.obj"), ("second.obj", "first.obj")):
                    run(reference, "/nologo", "walk.obj", *order, "/Fe" + str(exe),
                        "/link", "kernel32.lib", "/INCREMENTAL:NO", "/STACK:2097152")
                    run(exe, expected=42)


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
    check_templates(args.compiler.resolve(), args.reference)
    print("8 mixed x64 template executions passed")
    check_unwind(args.compiler.resolve(), args.reference)
    print("8 Windows x64 stack walks passed")
