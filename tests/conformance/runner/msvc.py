"""Black-box checks against cl.exe in a Visual Studio developer shell."""
import os
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from . import limits
from .plan import require


# /FC and /diagnostics:column put the source path, line and optional
# column before the diagnostic code. Notes and warnings do not count.
ERROR = re.compile(rb"^(.+?)\((\d+)(?:,\d+)?\)\s*:\s*(?:fatal )?error (C\d+)\s*:",
                   re.MULTILINE)
FAULT = re.compile(rb"\b(?:C1001|C1060|C1076|C3859|D8\d{3}|D9002)\s*:")
STANDARDS = {20: ("c++20",), 23: ("c++23", "c++23preview"), 26: ("c++26", "c++latest")}


def decode(data, path=None):
    # With redirected streams and no console, cl may use the system code
    # page for diagnostics even when /utf-8 selects the source encoding.
    # Some paths have valid but different spellings in both encodings.
    if os.name == "nt" and not (path and not str(path).isascii() and
                                str(path).encode("utf-8") in data):
        return data.decode("mbcs", "replace")
    return data.decode("utf-8", "replace")


def diagnostics(process, path):
    return (decode(process.stdout, path) + "\n" + decode(process.stderr, path)).encode()


def flags(exe, standard, extra):
    return [exe, "/nologo", "/EHsc", "/MD", "/utf-8", "/FC", "/diagnostics:column",
            "/permissive-", "/Zc:preprocessor", "/Zc:__cplusplus", *extra, "/std:" + standard]


def probe(exe, extra, source, years, standards):
    available = {}
    with TemporaryDirectory(prefix="cfcpp-msvc-") as directory:
        path = Path(directory) / "probe.cpp"
        path.write_text(source, encoding="utf-8")
        for year in years:
            available[year] = {}
            for standard in STANDARDS[year]:
                cmd = [*flags(exe, standard, extra), "/EP", path]
                p = limits.capture(cmd, cwd=directory, timeout=30)
                diagnostics = p.stderr + p.stdout
                # An unknown /std option can succeed in the default mode.
                if any(b"D9002" in line and b"std:" + standard.encode() in line
                       for line in diagnostics.splitlines()):
                    continue
                values = re.findall(rb'^CFCPP_PROBE "(\w+)"\s+(\d+)[Ll]?\s*$', p.stdout,
                                    re.MULTILINE)
                macros = {k.decode(): int(v) for k, v in values}
                require(not p.returncode and not FAULT.search(diagnostics) and
                        "_MSC_VER" in macros and "__cplusplus" in macros,
                        f"MSVC C++{year} probe failed (check developer shell and flags) / " +
                        decode(diagnostics[:800]))
                available[year] = macros
                standards[year] = standard
                break
    return available


def compile_case(job, tmp, timeout):
    case = job.case
    standard = job.reference_standard or STANDARDS[case.year][0]
    args = flags(job.reference, standard, job.reference_args)
    objects = []
    for index, path in enumerate(case.extra_sources()):
        obj = tmp / f"unit{index}.obj"
        interface = path.suffix == ".cppm"
        ifc = obj.with_suffix(".ifc")
        options = ["/interface", "/ifcOutput", ifc] if interface else []
        cmd = [*args, "/c", "/TP", "/Fo" + str(obj), *options, path]
        p = limits.capture(cmd, tmp, timeout)
        if p.returncode or FAULT.search(p.stdout + p.stderr):
            return "reference-unit", p, None
        objects.append(obj)
        if interface:
            args.extend(["/reference", ifc])
    exe = None
    if case.mode == "run" and not job.translation_only:
        exe = tmp / "oracle.exe"
        args.extend(["/Od", "/Fo" + str(tmp / "main.obj"), "/Fe" + str(exe), *objects])
    else:
        args.append("/Zs")
    return "reference", limits.capture([*args, case.path], tmp, timeout), exe
