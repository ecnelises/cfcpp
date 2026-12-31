#!/usr/bin/env python3
"""Link and execute mixed x64 C++ objects and libraries with the MSVC CRT."""
import argparse
import ctypes
import json
import os
from contextlib import chdir
from itertools import count, product
from pathlib import Path
import struct
import subprocess
import tempfile

from backend import large_coff, x64_saved_arguments
from windows import check_startup, run


# An executable or DLL can still be mapped briefly after the child exits.
# Keep each link result until the case directory is cleaned up. Reusing
# the path can produce LNK1104 or accidentally test an earlier image.
_image_ids = count()


def executable(stem):
    return Path(f"{stem}-{next(_image_ids)}.exe").resolve()


def check_forced_includes(compiler, reference):
    with tempfile.TemporaryDirectory(prefix="cfcpp FI ") as tmp, chdir(tmp):
        Path("src").mkdir()
        Path("inc").mkdir()
        Path("common.hpp").write_text("#error wrong directory\n")
        Path("src/common.hpp").write_text(
            "#pragma once\n#if BASE != 40\n#error options\n#endif\n#define VALUE (BASE+1)\n")
        Path("inc/add one.hpp").write_text(
            "#if VALUE != 41\n#error order\n#endif\n#define ANSWER (VALUE+1)\n")
        Path("src/main.cpp").write_text("int main() { return ANSWER; }\n")
        for driver in (reference, compiler.with_name("cfcpp-cl.exe")):
            exe = executable("force")
            run(driver, "/nologo", "/MD", "/std:c++20", "/FIcommon.hpp", "/Iinc",
                "/FI", "add one.hpp", "/DBASE=40", "src/main.cpp", "/Fe" + str(exe))
            run(exe, expected=42)


def check_sdk_headers(compiler, reference):
    # Read the real SDK from the developer environment's INCLUDE directories.
    source = Path(__file__).resolve().parent / "abi" / "windows_sdk.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp sdk ") as tmp, chdir(tmp):
        for flags in ((), ("/DSDK_FIRST",)):
            for driver in (reference, compiler.with_name("cfcpp-cl.exe")):
                exe = executable("headers")
                run(driver, "/nologo", "/std:c++20", "/MD", "/EHsc", "/O2",
                    *flags, source, "synchronization.lib", "/Fe" + str(exe))
                run(exe, expected=42)


def check_type_headers(compiler, reference):
    # Select the installed Microsoft and UCRT headers with explicit include
    # paths. Keep the separate compiler-query test header-independent.
    directory = Path(__file__).resolve().parent / "abi"
    includes = [item for item in os.environ["INCLUDE"].split(os.pathsep) if item]
    sdk = ["-fms-extensions", "-nostdinc"]
    for path in includes:
        sdk.extend(["-isystem", path])
    counts = {"cl": 0, "x86_64-windows-gnu": 0, "x86_64-windows-msvc": 0}

    def verify(exe, compiler):
        run(exe, expected=42)
        counts[compiler] += 1

    with tempfile.TemporaryDirectory(prefix="cfcpp type headers ") as tmp, chdir(tmp):
        for name, extra in (("msvc_type_queries.cpp", []), ("msvc_cstddef.cpp", sdk),
                            ("msvc_literal_width.cpp", ["-fms-extensions"]),
                            ("msvc_traits.cpp", sdk), ("msvc_utility.cpp", sdk),
                            ("msvc_compare.cpp", sdk), ("msvc_tuple.cpp", sdk),
                            ("msvc_intrin.cpp", sdk), ("msvc_limits.cpp", sdk),
                            ("msvc_interlocked.cpp", sdk),
                            ("msvc_stdarg.cpp", sdk),
                            ("msvc_containers.cpp", [*sdk, "-lmsvcprt"]),
                            ("msvc_vector_ops.cpp", sdk),
                            ("msvc_strings.cpp", [*sdk, "-lmsvcprt"])):
            source = directory / name
            exe = executable("reference")
            run(reference, "/nologo", "/std:c++20", "/permissive-", "/MD", "/EHsc",
                source, "/Fe" + str(exe))
            verify(exe, "cl")
            for level in ("-O0", "-O2"):
                exe = executable("native")
                run(compiler, "--target=x86_64-windows-msvc", "-std=c++20", level,
                    *extra, source, "-o", exe)
                verify(exe, "x86_64-windows-msvc")
        # These Microsoft headers expect explicit x64 and native wchar_t
        # markers even for a client using the GNU C++ ABI. Keep the driver
        # defaults and exercise only C declarations in this configuration.
        for name, libs in (("msvc_vector_ops.cpp", ["kernel32.lib"]), ("msvc_stdarg.cpp", [])):
            for level in ("-O0", "-O2"):
                exe = executable("gnu")
                run(compiler, "--target=x86_64-windows-gnu", "-std=c++20", level, *sdk,
                    "-D_M_X64=100", "-D_M_AMD64=100", "-D_WCHAR_T_DEFINED=1",
                    "-D_NATIVE_WCHAR_T_DEFINED=1", directory / name, *libs, "-o", exe)
                verify(exe, "x86_64-windows-gnu")
        # The ordinary cl comparison for this run-time query is recorded
        # separately by the conformance runner. Keep the same source and
        # the same expected result with Microsoft's headers under cfcpp.
        query = directory.parent / "conformance/cases/library/member-relation-runtime.cpp"
        for level in ("-O0", "-O2"):
            exe = executable("native")
            run(compiler, "--target=x86_64-windows-msvc", "-std=c++20", level,
                *sdk, query, "-o", exe)
            verify(exe, "x86_64-windows-msvc")
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for source, code in (
                    (b"void f(int n){ char *p; __va_start(&p,n); }", b"E.va.context"),
                    (b"void f(int n,...){ int *p; __va_start(&p,n); }", b"E.va.list"),
                    (b"void f(int n,...){ char *p; ::__va_start(p,n); }", b"E.va.list")):
                error = run(compiler, "--target=" + target, "-fms-extensions", "-fsyntax-only",
                            "-", data=source, expected=1, stderr=True)
                assert code in error, error
    return counts


def check_driver_mode(compiler, reference, librarian):
    # Run the same switches through both drivers. In each direction the
    # consumer is compiled and linked by the other compiler.
    with tempfile.TemporaryDirectory(prefix="cfcpp cl options ") as tmp, chdir(tmp):
        alias = compiler.with_name("cfcpp-cl.exe")
        includes = Path("demo include")
        includes.mkdir()
        (includes / "value.hpp").write_text(
            "#if defined(OLD) || __cplusplus < 202002L || !defined(_DLL)\n"
            "#error unexpected configuration\n#endif\n"
            "template<class T> concept Addable = requires(T x) { x + x; };\n"
            "template<Addable T> T twice(T x) { return x + x; }\n"
            "int calculate(int);\n")
        Path("source file.cpp").write_text(
            '#include "value.hpp"\nint calculate(int x) { return twice(x) + FACTOR; }\n')
        Path("client.cpp").write_text(
            '#include "value.hpp"\nint main() { return calculate(20); }\n')
        archive = Path("library dir") / "provider.lib"
        archive.parent.mkdir()
        for level in ("/Od", "/O2"):
            flags = ["/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD", "/EHsc",
                     "/Zc:__cplusplus", level, "/I", includes, "/DFACTOR=2", "/DOLD", "/UOLD"]
            for provider, client in ((alias, reference), (reference, alias)):
                args = [*flags, "/c", "source file.cpp", "/Foprovider.obj"]
                Path("options file.rsp").write_text(subprocess.list2cmdline(args))
                run(provider, "@options file.rsp")
                exe = executable("object")
                run(client, *flags, "client.cpp", "provider.obj", "/Fe" + exe.name)
                run(exe, expected=42)
                run(librarian, "/nologo", "/out:" + str(archive), "provider.obj")
                exe = executable("archive")
                run(client, *flags, "client.cpp", archive.name, "/link",
                    "/LIBPATH:" + str(archive.parent), "/OUT:" + exe.name, "/MACHINE:X64")
                run(exe, expected=42)
            exe = executable("source")
            run(compiler, "--driver-mode=cl", *flags, "client.cpp", "source file.cpp",
                "/Fe" + exe.name)
            run(exe, expected=42)


def check_standalone_objects(compiler, reference, librarian):
    # cl links a pair of objects without compiling a source. No incidental
    # cl-generated main is available to select the CRT for a cfcpp program.
    alias = compiler.with_name("cfcpp-cl.exe")
    cases = Path(__file__).resolve().parent / "conformance/cases/templates"
    flags = ["/nologo", "/std:c++20", "/MD", "/EHsc", "/TP", "/c"]
    with tempfile.TemporaryDirectory(prefix="cfcpp obj crt ") as tmp, chdir(tmp):
        for provider, client in (("packed", "empty-pack"), ("move", "move"),
                                 ("dtor", "destructor")):
            source = cases / "units" / f"explicit-default-{provider}.cc"
            main = cases / f"explicit-default-{client}.cpp"
            for left, right in ((alias, alias), (alias, reference), (reference, alias)):
                run(left, *flags, source, "/Foserver.obj")
                run(right, *flags, main, "/Foclient.obj")
                run(librarian, "/nologo", "/out:server.lib", "server.obj")
                for dependency in ("server.obj", "server.lib"):
                    exe = executable("standalone")
                    run(reference, "/nologo", "client.obj", dependency, "/Fe" + exe.name)
                    run(exe, expected=42)
        Path("tls.cpp").write_text(
            "thread_local int state = 41;\nint main() { return ++state; }\n")
        for options, libs in [([], []), (["/Zl"], ["msvcrt.lib", "vcruntime.lib",
                                                   "ucrt.lib", "kernel32.lib"])]:
            run(alias, *flags, *options, "tls.cpp", "/Fotls.obj")
            exe = executable("tls")
            run(reference, "/nologo", "tls.obj", *libs, "/Fe" + exe.name)
            run(exe, expected=42)


def check_definition_sections(compiler, reference):
    # An unreferenced definition and its associated unwind data can disappear.
    # The live function still calls a local helper and follows a data relocation.
    with tempfile.TemporaryDirectory(prefix="cfcpp sections ") as tmp, chdir(tmp):
        Path("client.cpp").write_text('extern "C" int cf_probe(); int main(){return cf_probe();}\n')
        Path("defs.cpp").write_text("""
extern "C" {
int cf_live = 10, cf_dead = 15;
static int local = 9;
char cf_marker[] = "cfcpp unreferenced data contribution";
int *cf_ref = &cf_live;
static int helper() { return ++local; }
int cf_unused() { return ++cf_dead; }
int cf_probe() { return helper() + *cf_ref + 22; }
}
""")
        run(reference, "/nologo", "/c", "/MD", "client.cpp")
        for flags in (["--target=x86_64-windows-gnu", "-ffunction-sections", "-fdata-sections"],
                      ["--target=x86_64-windows-msvc", "-ffunction-sections", "-fdata-sections"],
                      ["--driver-mode=cl", "/Gy", "/Gw"]):
            cl = "--driver-mode=cl" in flags
            compile_flags = ["/c", "/Fodefs.obj"] if cl else ["-c", "-o", "defs.obj"]
            run(compiler, *flags, *compile_flags, "defs.cpp")
            for ref in ("REF", "NOREF"):
                exe = executable("sections")
                run(reference, "/nologo", "/Fe" + exe.name, "defs.obj", "client.obj",
                    "/link", "/INCREMENTAL:NO", "/OPT:" + ref, "/MAP:defs.map")
                run(exe, expected=42)
                names = Path("defs.map").read_bytes().split()
                assert all(n in names for n in (b"cf_probe", b"cf_ref", b"cf_live")), flags
                for name in (b"cf_unused", b"cf_dead"):
                    assert (name in names) == (ref == "NOREF"), (flags, ref, name)
                # Check the driver mapping separately from the cl link above.
                # Conflicting requests use the last setting.
                exe = executable("driver")
                keep = ref == "NOREF"
                if cl:
                    options = ["/Fe" + exe.name, "/link", "/OPT:REF" if keep else "/OPT:NOREF",
                               "/opt:" + ref.lower()]
                else:
                    choices = ["-Wl,--gc-sections", "-Wl,--no-gc-sections"]
                    options = ["-o", exe, *(choices if keep else choices[::-1])]
                run(compiler, *flags, "defs.obj", "client.obj", *options)
                run(exe, expected=42)
                assert (b"cfcpp unreferenced data contribution" in exe.read_bytes()) == keep

            # A separately compiled duplicate must still be a link error.
            for decl in ("int cf_probe() { return 1; }", "int cf_live = 11;"):
                Path("duplicate.cpp").write_text('extern "C" { ' + decl + ' }\n')
                run(reference, "/nologo", "/c", "/MD", "duplicate.cpp")
                result = subprocess.run([reference, "/nologo", "client.obj", "defs.obj",
                                         "duplicate.obj", "/link", "/INCREMENTAL:NO", "/OPT:REF"],
                                        capture_output=True, timeout=60)
                assert result.returncode and b"LNK2005" in result.stdout + result.stderr, result
            if cl:
                run(compiler, "--driver-mode=cl", *compile_flags, "defs.cpp")
                baseline = Path("defs.obj").read_bytes()
                run(compiler, *flags, "/Gy-", "/Gw-", *compile_flags, "defs.cpp")
                assert Path("defs.obj").read_bytes() == baseline
            else:
                check_startup(compiler, executable("ordered"), *flags)


def check_bigobj(compiler, reference):
    client = Path(__file__).resolve().parent / "abi" / "bigobj.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp bigobj ") as tmp, chdir(tmp):
        Path("strong.cpp").write_text('extern "C" int answer() { return 17; }\n')
        run(reference, "/nologo", "/c", "/MD", client, "strong.cpp")
        codegen = compiler.with_name("cfcpp-codegen.exe")
        for target, count in (("x86_64-windows-gnu", 0xfeff), ("x86_64-windows-msvc", 0x10003)):
            run(codegen, "-o", "large.obj", data=large_coff(target, count).encode())
            for inputs, result in ((["bigobj.obj", "large.obj"], 42),
                                   (["large.obj", "strong.obj", "bigobj.obj"], 17)):
                exe = executable("big")
                run(reference, "/nologo", "/Fe" + exe.name, *inputs,
                    "/link", "/INCREMENTAL:NO", "/OPT:REF")
                run(exe, expected=result)

        # Put the function itself in section 65536. Both associated
        # section definitions now need the high word of the parent.
        empty = {"params": [], "return": "void", "weak": True, "code": [dict(op="ret")]}
        functions = [dict(empty, name=f"f{i}") for i in range(65534)]
        functions.append({"name": "answer", "params": [], "return": "i32", "weak": True,
                          "code": [dict(op="const", type="i32", id=1, imm=42),
                                   dict(op="ret", args=[1])]})
        module = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=functions)
        run(codegen, "-o", "high.obj", data=json.dumps(module, separators=(",", ":")).encode())
        exe = executable("high")
        run(reference, "/nologo", "/Fe" + exe.name, "bigobj.obj", "high.obj",
            "/link", "/INCREMENTAL:NO", "/OPT:REF")
        run(exe, expected=42)


def check_library_fallback(compiler, reference, librarian):
    # A weak COFF library search must find an otherwise unreferenced
    # archive member. It must not redirect ordinary unresolved calls.
    with tempfile.TemporaryDirectory(prefix="cfcpp optional ") as tmp, chdir(tmp):
        codegen = compiler.with_name("cfcpp-codegen.exe")
        functions = [
            {"name": "answer", "params": [], "return": "i32", "weak": True,
             "library_fallback": True,
             "code": [dict(op="const", type="i32", id=1, imm=17), dict(op="ret", args=[1])]},
            {"name": "invoke", "params": [], "return": "i32",
             "code": [dict(op="call", type="i32", id=1, symbol="answer"), dict(op="ret", args=[1])]}]
        module = dict(format="cfcpp.ir/1", target="x86_64-windows-msvc", functions=functions)
        run(codegen, "-o", "optional.obj", data=json.dumps(module).encode())
        Path("provider.cpp").write_text('extern "C" int answer() { return 42; }\n')
        Path("client.cpp").write_text('extern "C" int invoke(); int main() { return invoke(); }\n')
        Path("direct.cpp").write_text('extern "C" int answer(); int main() { return answer(); }\n')
        run(reference, "/nologo", "/c", "/MD", "provider.cpp", "client.cpp", "direct.cpp")
        run(librarian, "/nologo", "/out:provider.lib", "provider.obj")
        for objs in (("optional.obj", "client.obj"), ("client.obj", "optional.obj")):
            for libs, expected in (((), 17), (("provider.lib",), 42)):
                exe = executable("fallback")
                run(reference, "/nologo", *objs, *libs, "/Fe" + exe.name, "/link", "/INCREMENTAL:NO")
                run(exe, expected=expected)
        for objs in (("optional.obj", "direct.obj"), ("direct.obj", "optional.obj")):
            link = subprocess.run([reference, "/nologo", *objs, "/Febad.exe", "/link",
                                   "/INCREMENTAL:NO"], capture_output=True, timeout=60)
            output = link.stdout + link.stderr
            if not link.returncode or b"answer" not in output or b"LNK20" not in output:
                raise AssertionError((link.returncode, output[:1000]))


def check_dll(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "dll.cpp"
    for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            with tempfile.TemporaryDirectory(prefix="cfcpp dll ") as tmp, chdir(tmp):
                exe = Path("client.exe").resolve()
                cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, source]
                cf = [compiler, "--target=" + target, "-std=c++20", opt]
                msvc = target.endswith("-msvc")
                if msvc:
                    cl.append("/DCPP_API")
                    cf.append("-DCPP_API")
                # MSVC produces the import library, cfcpp consumes it.
                run(*cl, "/DPROVIDER", "/LD", "/Fepeer.dll",
                    "/link", "/INCREMENTAL:NO", "/IMPLIB:peer.lib")
                run(*cf, source, "peer.lib", "-o", exe)
                run(exe, expected=42)
                # Reverse the roles. Also check a separate compile and
                # link, and lookup of the default archive with -l.
                if level == "/Od":
                    run(*cf, "-DPROVIDER", source, "-shared", "-o", "mine.dll")
                    archive = Path("mine.lib" if msvc else "libmine.a")
                    peer = ["-L.", "-lmine"]
                else:
                    archive = Path("import libs") / "custom.lib"
                    archive.parent.mkdir()
                    run(*cf, "-DPROVIDER", "-c", source, "-o", "server.obj")
                    run(*cf, "-shared", "server.obj", "--implib", archive, "-o", "mine.dll")
                    peer = [archive]
                exe = executable("cl")
                run(*cl, "/Fe" + exe.name, "/link", "/INCREMENTAL:NO", archive)
                run(exe, expected=42)
                exe = executable("self")
                run(*cf, source, *peer, "-o", exe)
                run(exe, expected=42)
                # A pure freestanding DLL has no CRT startup or entry point.
                run(*cf, "-shared", "-nostdlib", "-",
                    data=b'extern "C" __declspec(dllexport) int answer() { return 42; }')
                image = Path("a.dll").read_bytes()
                pe, = struct.unpack_from("<I", image, 60)
                if not struct.unpack_from("<H", image, pe+22)[0] & 0x2000:
                    raise AssertionError("missing IMAGE_FILE_DLL")
                if struct.unpack_from("<I", image, pe+40)[0]:
                    raise AssertionError("expected zero AddressOfEntryPoint")


def check_dll_classes(compiler, reference, name="dll_class.cpp"):
    source = Path(__file__).resolve().parent / "abi" / name
    for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
        with tempfile.TemporaryDirectory(prefix="cfcpp dll class ") as tmp, chdir(tmp):
            exe = Path("caller.exe").resolve()
            cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                  "/MD", "/GS-", "/EHsc", "/DDLL_TEST", level, "/Ob0", source]
            cf = [compiler, "--target=x86_64-windows-msvc", "-std=c++20", opt, "-DDLL_TEST", source]
            run(*cl, "/DPROVIDER", "/LD", "/Fepeer.dll", "/link", "/INCREMENTAL:NO")
            run(*cf, "peer.lib", "-o", exe)
            run(exe, expected=42)
            if name == "dll_class.cpp":
                # A local weak definition can also return 42. Require the
                # copy and move names in the PE import table of this client.
                imports = run("dumpbin", "/nologo", "/imports:peer.dll", exe)
                for symbol in (b"??4Scale@service@@QEAAAEAV01@AEBV01@@Z",
                               b"??4Scale@service@@QEAAAEAV01@$$QEAV01@@Z"):
                    if symbol not in imports:
                        raise AssertionError((opt, symbol, imports))
            run(*cf, "-DPROVIDER", "-shared", "-o", "mine.dll")
            exe = executable("cl")
            run(*cl, "/Fe" + exe.name, "/link", "/INCREMENTAL:NO", "mine.lib")
            run(exe, expected=42)
            for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                args = [compiler, "--target=" + target, "-std=c++20", opt, "-DDLL_TEST", source]
                # Isolate the two self import libraries as well. A previous
                # libself.a must not satisfy a request for the MSVC self.lib.
                Path(target).mkdir()
                with chdir(target):
                    exe = Path("caller.exe").resolve()
                    run(*args, "-DPROVIDER", "-shared", "-o", "self.dll")
                    run(*args, "-L.", "-lself", "-o", exe)
                    run(exe, expected=42)


def check_destructors(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "msvc_destruct.cpp"
    for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
        for shared in (False, True):
            with tempfile.TemporaryDirectory(prefix="cfcpp dtor ") as tmp, chdir(tmp):
                exe = Path("caller.exe").resolve()
                cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, source]
                cf = [compiler, "--target=x86_64-windows-msvc", "-std=c++20", opt, source]
                if shared:
                    cl.append("/DSHARED")
                    cf.append("-DSHARED")
                    run(*cl, "/DPROVIDER", "/LD", "/Fepeer.dll", "/link", "/INCREMENTAL:NO")
                    run(*cf, "-DPROVIDER", "-shared", "-o", "mine.dll")
                    peer, mine = "peer.lib", "mine.lib"
                else:
                    run(*cl, "/DPROVIDER", "/c", "/Fopeer.obj")
                    run(*cf, "-DPROVIDER", "-c", "-o", "mine.obj")
                    peer, mine = "peer.obj", "mine.obj"
                run(*cf, peer, "-o", exe)
                run(exe, expected=42)
                exe = executable("cl")
                run(*cl, "/Fe" + exe.name, "/link", "/INCREMENTAL:NO", mine)
                run(exe, expected=42)


def check_error_conditions(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "windows_errors.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp errors ") as tmp, chdir(tmp):
        exe = Path("conditions.exe").resolve()
        run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD",
            "/EHsc", "/O2", source, "/Feconditions.exe", "/link", "/INCREMENTAL:NO")
        expected = dict(line.split(b"=") for line in run(exe, expected=42).splitlines())
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            for opt in ("-O0", "-O2"):
                exe = executable("cf")
                run(compiler, "--target=" + target, "-std=c++20", opt, source, "-o", exe)
                actual = dict(line.split(b"=") for line in run(exe, expected=42).splitlines())
                if actual != expected:
                    raise AssertionError((target, opt, actual.items() ^ expected.items()))


def supports_explicit_object(reference):
    with tempfile.TemporaryDirectory(prefix="cfcpp explicit object ") as tmp, chdir(tmp):
        Path("feature.cpp").write_text("#if __cpp_explicit_this_parameter >= 202110L\n"
                                       "explicit_object_supported\n#endif\n")
        output = run(reference, "/nologo", "/std:c++latest", "/EP", "feature.cpp")
        return b"explicit_object_supported" in output


def check_structural_names(compiler):
    # Check the specialization and the parameter object together. A
    # matching function name is insufficient if the linker can select a
    # differently initialized COMDAT from the other compiler.
    cases = Path(__file__).resolve().parent / "conformance" / "cases" / "templates"
    for name, exposed, internal in (
        ("member-object-adjust", 0, 2),
        ("member-object-paths", 0, 2),
        ("member-object-null", 1, 1),
        ("anonymous-object-identity", 2, 0),
    ):
        ir = json.loads(run(compiler, "--target=x86_64-windows-msvc", "-std=c++20",
                            "--emit-ir", cases / (name + ".cpp")))
        symbols = [d["name"] for d in ir["data"]]
        functions = [f["name"] for f in ir["functions"]]
        actual = (sum(s.startswith("??__N") for s in symbols),
                  sum(s.startswith("_ZTA") for s in symbols),
                  sum(s.startswith("??$") for s in functions))
        if actual != (exposed, internal, exposed):
            raise AssertionError((name, actual, symbols, functions))


def check_module_linkage(compiler, reference):
    # The plain unit supplies the callback and declares the module's
    # entry points independently. Neither compiler reads the other's BMI.
    cases = Path(__file__).resolve().parent / "conformance" / "cases" / "modules"
    module = cases / "units" / "global_link_bridge.cppm"
    plain = cases / "global-link-bridge.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp module linkage ") as tmp, chdir(tmp):
        target = "--target=x86_64-windows-msvc"
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            for provider in (False, True):
                cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, "/Ob0", "/c", "/Fopeer.obj"]
                run(*cl, *([plain] if provider else ["/interface", "/Tp" + str(module)]))
                run(compiler, target, "-std=c++20", opt, "-c",
                    module if provider else plain, "-o", "test.obj")
                for order in (("peer.obj", "test.obj"), ("test.obj", "peer.obj")):
                    exe = executable("bridge")
                    run(compiler, target, *order, "-o", exe)
                    run(exe, expected=42)


def check_module_imports(compiler, reference):
    # Each compiler reads its own interface. Only the COFF objects
    # cross the compiler boundary, with the provider source removed.
    cases = Path(__file__).resolve().parent / "conformance" / "cases" / "modules"
    target = "--target=x86_64-windows-msvc"
    for case, units in (
        ("core", [("core", "interop.core")]),
        ("defined", [("defined", "interop.definition")]),
        ("foreign", [("foreign", "interop.type")]),
        ("chained", [("core", "interop.core"), ("reader", "interop.reader")]),
        ("partition", [("part_values", "interop.part:values"), ("part", "interop.part")]),
    ):
        caller = cases / f"native-link-{case}.cpp"
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            with tempfile.TemporaryDirectory(prefix="cfcpp mixed imports ") as tmp, chdir(tmp):
                cl = [reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, "/Ob0", "/c"]
                cf = [compiler, target, "-std=c++20", opt, "-c"]
                for stem, name in units:
                    module = Path(stem + ".cppm")
                    source = cases / "units" / f"native_link_{stem}.cppm"
                    module.write_bytes(source.read_bytes())
                    run(*cl, "/interface", "/Tp" + str(module), "/ifcOutput",
                        stem + ".ifc", f"/Focl-{stem}.obj")
                    run(*cf, module, f"--module-output={stem}.cfmi", "-o", f"cf-{stem}.obj")
                    module.unlink()
                    cl.extend(["/reference", f"{name}={stem}.ifc"])
                    cf.append(f"--module-file={stem}.cfmi")
                run(*cl, caller, "/Focl-user.obj")
                run(*cf, caller, "-o", "cf-user.obj")
                stems = [stem for stem, _ in units] + ["user"]
                for tools in product(("cl", "cf"), repeat=len(stems)):
                    if len(set(tools)) == 1:
                        continue
                    objects = [f"{tool}-{stem}.obj" for tool, stem in zip(tools, stems)]
                    for order in (objects, objects[::-1]):
                        exe = executable("client")
                        run(compiler, target, *order, "-o", exe)
                        run(exe, expected=42)


def simd_arguments():
    # IsProcessorFeaturePresent checks OS support for the extended states.
    supported = ctypes.windll.kernel32.IsProcessorFeaturePresent
    if not supported(39):  # PF_AVX_INSTRUCTIONS_AVAILABLE
        return ()
    return ("avx", "avx512") if supported(41) else ("avx",)


def check_objects(compiler, reference, name, year=20, *, dll=False, flags=(), run_args=()):
    source = Path(__file__).resolve().parent / "abi" / name
    with tempfile.TemporaryDirectory(prefix="cfcpp objects ") as tmp, chdir(tmp):
        target = "--target=x86_64-windows-msvc"
        if dll:
            loader = Path("client.exe").resolve()
            run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8",
                "/MD", "/DLOADER", source, "/Feclient.exe")
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            for provider in (False, True):
                mode = "/std:c++20" if year == 20 else "/std:c++latest"
                cl = [reference, "/nologo", mode, "/permissive-", "/utf-8",
                      "/MD", "/GS-", level, "/Ob0", "/c", source, "/Fopeer.obj"]
                cf = [compiler, target, f"-std=c++{year}", opt, *flags, "-c", source, "-o", "test.obj"]
                if dll:
                    cl.append("/DBUILD_DLL")
                    cf.append("-DBUILD_DLL")
                if provider:
                    cf.append("-DPROVIDER")
                else:
                    cl.append("/DPROVIDER")
                run(*cl)
                run(*cf)
                for order in (("peer.obj", "test.obj"), ("test.obj", "peer.obj")):
                    if dll:
                        # The loader requests peer.dll by name in its own
                        # directory. Give each link order its own copy.
                        directory = Path(f"dll-{next(_image_ids)}")
                        directory.mkdir()
                        exe = directory / loader.name
                        exe.write_bytes(loader.read_bytes())
                        run(compiler, target, *order, "-shared", "-o", directory / "peer.dll")
                    else:
                        exe = executable("client")
                        run(compiler, target, *order, "-o", exe)
                    run(exe.resolve(), *run_args, expected=42)


def check_destructor_archive(compiler, librarian):
    # The defining object owns the function-try-block, even if only
    # a weak reference to the complete entry initially needs the archive.
    cases = Path(__file__).resolve().parent / "conformance/cases/language"
    with tempfile.TemporaryDirectory(prefix="cfcpp virtual dtor ") as tmp, chdir(tmp):
        for opt in ("-O0", "-O2"):
            args = [compiler, "--target=x86_64-windows-msvc", opt, "-std=c++20"]
            run(*args, "-c", cases / "units/virtual_dtor_handler.cc", "-o", "impl.obj")
            run(librarian, "/nologo", "/out:impl.lib", "impl.obj")
            run(*args, "-c", cases / "virtual-dtor-handler.cpp", "-o", "caller.obj")
            exe = executable("client")
            run(*args, "caller.obj", "impl.lib", "-o", exe)
            run(exe, expected=42)


def check_unwind(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "unwind.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp unwind ") as tmp, chdir(tmp):
        run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD",
            "/O2", "/c", source, "/Fowalk.obj")
        codegen = compiler.with_name("cfcpp-codegen.exe")
        for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
            run(codegen, "-o", "saved.obj", data=x64_saved_arguments(target, 5, 8192).encode())
            for opt in ("-O0", "-O2"):
                args = [compiler, "--target=" + target, opt, "-ffreestanding", "-c", source]
                run(*args, "-o", "first.obj")
                run(*args, "-DSECOND_UNIT", "-o", "second.obj")
                for order in (("first.obj", "second.obj"), ("second.obj", "first.obj")):
                    exe = executable("unwind")
                    run(reference, "/nologo", "walk.obj", "saved.obj", *order, "/Fe" + str(exe),
                        "/link", "kernel32.lib", "/INCREMENTAL:NO", "/STACK:2097152")
                    run(exe, expected=42)


def check_exception_transit(compiler, reference):
    source = Path(__file__).resolve().parent / "abi" / "msvc_transit.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp exception transit ") as tmp, chdir(tmp):
        for level, opt in (("/Od", "-O0"), ("/O2", "-O2")):
            for dll in (False, True):
                flags = ["-DDLL_TEST"] if dll else []
                # /EHs keeps calls to the extern "C" bridge potentially throwing.
                run(reference, "/nologo", "/std:c++20", "/permissive-", "/utf-8", "/MD",
                    "/EHs", level, "/c", *flags, source, "/Fohost.obj")
                for target in ("x86_64-windows-gnu", "x86_64-windows-msvc"):
                    args = [compiler, "--target=" + target, opt, "-ffreestanding", "-c",
                            *flags, source]
                    run(*args, "-o", "outer.obj")
                    run(*args, "-DSECOND_UNIT", "-o", "inner.obj")
                    for order in (("outer.obj", "inner.obj"), ("inner.obj", "outer.obj")):
                        exe = executable("host")
                        if dll:
                            bridge = exe.with_suffix(".dll")
                            run(reference, "/nologo", "/LD", *order, "/Fe" + bridge.name,
                                "/link", "/NOENTRY", "/INCREMENTAL:NO")
                            inputs = [bridge.with_suffix(".lib")]
                        else:
                            inputs = order
                        run(reference, "/nologo", "host.obj", *inputs, "/Fe" + str(exe),
                            "/link", "/INCREMENTAL:NO", "/STACK:2097152")
                        run(exe, expected=42)


def check(compiler, reference, librarian):
    source = Path(__file__).resolve().parent / "abi" / "msvc.cpp"
    with tempfile.TemporaryDirectory(prefix="cfcpp abi ") as tmp, chdir(tmp):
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
                    exe = executable("mixed")
                    run(compiler, target, "caller.obj", *peer, "-o", exe)
                    run(exe, expected=42)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=Path("build/bin/cfcpp.exe"))
    parser.add_argument("--reference", default="cl.exe")
    parser.add_argument("--lib", default="lib.exe")
    args = parser.parse_args()
    check_driver_mode(args.compiler.resolve(), args.reference, args.lib)
    print("8 mixed and 2 cfcpp x64 executions using CL options passed")
    check_standalone_objects(args.compiler.resolve(), args.reference, args.lib)
    print("18 explicit instantiation and 2 standalone TLS executions passed")
    check_forced_includes(args.compiler.resolve(), args.reference)
    print("2 forced include executions passed")
    check_sdk_headers(args.compiler.resolve(), args.reference)
    print("4 SDK and C++ header order executions passed")
    headers = check_type_headers(args.compiler.resolve(), args.reference)
    print("Compiler and installed Microsoft C++ header executions passed", headers)
    check_objects(args.compiler.resolve(), args.reference, "msvc_initializer_list.cpp")
    print("8 mixed x64 initializer_list executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_novtable.cpp")
    print("8 mixed x64 novtable executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_cpuid.cpp")
    print("8 mixed x64 CPUID executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_timestamp.cpp")
    print("8 mixed x64 timestamp executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_vectorcall.cpp")
    print("8 mixed x64 vectorcall executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_vectorcall_aggregate.cpp")
    print("8 mixed x64 vectorcall aggregate executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_simd.cpp")
    print("8 mixed x64 SIMD executions passed")
    widths = simd_arguments()
    check_objects(args.compiler.resolve(), args.reference, "msvc_simd_wide.cpp", run_args=widths)
    print("8 mixed x64 wide SIMD links passed, executed", ", ".join(widths) or "baseline")
    check_objects(args.compiler.resolve(), args.reference, "msvc_specialization.cpp")
    print("8 mixed x64 member specialization executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_long_name.cpp")
    print("8 mixed x64 long decorated name executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_variable_template.cpp")
    print("8 mixed x64 variable template executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_parameter_cleanup.cpp")
    print("8 mixed x64 class parameter cleanup executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_string_alloc.cpp")
    print("8 mixed x64 UCRT string allocation executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_environment.cpp")
    print("8 mixed x64 UCRT environment executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_mbstate.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_wctype.cpp")
    print("8 mixed x64 multibyte conversion state executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_file.cpp")
    print("8 mixed x64 FILE stream executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_time.cpp")
    print("8 mixed x64 C time structure executions passed")
    check(args.compiler.resolve(), args.reference, args.lib)
    print("8 mixed x64 C++ executions passed")
    check_module_linkage(args.compiler.resolve(), args.reference)
    print("8 mixed x64 module linkage executions passed")
    check_module_imports(args.compiler.resolve(), args.reference)
    print("72 mixed x64 named module executions passed")
    check_definition_sections(args.compiler.resolve(), args.reference)
    check_bigobj(args.compiler.resolve(), args.reference)
    print("5 mixed x64 large COFF executions passed")
    check_library_fallback(args.compiler.resolve(), args.reference, args.lib)
    print("4 COFF library fallback executions and 2 unresolved-reference checks passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_uuid.cpp",
                  flags=("-fms-extensions",))
    print("8 mixed x64 class UUID executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_anonymous.cpp")
    print("8 mixed x64 anonymous struct executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_linkage.cpp")
    print("8 mixed x64 static data linkage executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_selectany.cpp")
    print("8 mixed x64 selectany executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_unaligned.cpp")
    print("8 mixed x64 unaligned access executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_templates.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_template_values.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_member_values.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_member_adjust.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_structural.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_structural_members.cpp")
    check_structural_names(args.compiler.resolve())
    print("48 mixed x64 template executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_methods.cpp")
    print("8 mixed x64 member function pointer executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_overloads.cpp")
    print("16 mixed x64 virtual member executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_layout.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_layout.cpp")
    print("8 mixed object and 8 DLL non-virtual base layout executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_bases.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_bases.cpp")
    print("8 mixed object and 8 DLL virtual base layout executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_ctor.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_ctor.cpp")
    print("8 mixed object and 8 DLL virtual base constructor executions passed")
    for fixture in ("msvc_virtual_dtor.cpp", "msvc_virtual_import.cpp"):
        check_objects(args.compiler.resolve(), args.reference, fixture)
        check_dll_classes(args.compiler.resolve(), args.reference, fixture)
    print("16 mixed object and 16 DLL virtual base destructor and imported method executions passed")
    for fixture in ("msvc_virtual_varargs.cpp", "msvc_virtual_adjust.cpp"):
        check_objects(args.compiler.resolve(), args.reference, fixture)
        check_dll_classes(args.compiler.resolve(), args.reference, fixture)
    print("16 mixed object and 16 DLL variadic virtual method executions passed")
    for fixture in ("msvc_virtual_override.cpp", "msvc_virtual_adjust_import.cpp"):
        check_objects(args.compiler.resolve(), args.reference, fixture)
        check_dll_classes(args.compiler.resolve(), args.reference, fixture)
    print("16 mixed object and 16 DLL implicit virtual override executions passed")
    check_destructor_archive(args.compiler.resolve(), args.lib)
    print("2 destructor archive executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_empty.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_empty.cpp")
    print("8 mixed object and 8 DLL empty virtual base executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_polymorphic.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_polymorphic.cpp")
    print("8 mixed object and 8 DLL polymorphic virtual base executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_delete.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_delete.cpp")
    print("8 mixed object and 8 DLL scalar virtual destruction executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_virtual_base_delete.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_virtual_base_delete.cpp")
    print("8 mixed object and 8 DLL virtual base deletion executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_array_delete.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_array_delete.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_array_release.cpp")
    print("16 mixed object and 8 DLL array deletion executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_rtti.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_typeid.cpp")
    check_dll_classes(args.compiler.resolve(), args.reference, "msvc_rtti.cpp")
    print("16 mixed object and 8 DLL RTTI executions passed")
    for fixture in ("msvc_virtual_rtti.cpp", "msvc_virtual_construction.cpp"):
        check_objects(args.compiler.resolve(), args.reference, fixture)
        check_dll_classes(args.compiler.resolve(), args.reference, fixture)
    print("16 mixed object and 16 DLL virtual base RTTI executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_fields.cpp")
    print("8 mixed x64 data member pointer executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_pack.cpp")
    print("8 mixed x64 packed layout executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_threads.cpp")
    print("8 mixed x64 TLS destructor executions passed")
    check_objects(args.compiler.resolve(), args.reference, "msvc_tls_init.cpp")
    check_objects(args.compiler.resolve(), args.reference, "msvc_tls_init.cpp", dll=True)
    print("16 mixed x64 EXE and DLL TLS initializer executions passed")
    if supports_explicit_object(args.reference):
        check_objects(args.compiler.resolve(), args.reference, "msvc_explicit.cpp", 23)
        print("8 mixed x64 explicit object executions passed")
    else:
        print("Skipping mixed explicit object tests without reference support")
    check_unwind(args.compiler.resolve(), args.reference)
    print("8 Windows x64 stack walks passed")
    check_exception_transit(args.compiler.resolve(), args.reference)
    print("16 Windows x64 MSVC exception transits through passive cfcpp frames passed")
    check_dll(args.compiler.resolve(), args.reference)
    print("12 Windows x64 DLL executions passed")
    check_dll_classes(args.compiler.resolve(), args.reference)
    print("8 Windows x64 DLL class executions passed")
    check_destructors(args.compiler.resolve(), args.reference)
    print("8 mixed x64 destructor executions passed")
    check_error_conditions(args.compiler.resolve(), args.reference)
    print("Windows system error conditions match MSVC")
