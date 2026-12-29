"""Resource-bounded, serial compiler probes for external inputs and self-compilation."""
import json
import os
from pathlib import Path
import signal
import struct
import subprocess
from tempfile import TemporaryDirectory

from . import limits
from .plan import require

LINUX = "x86_64-linux"
DARWIN = "aarch64-darwin"
WINDOWS = ("x86_64-windows-gnu", "x86_64-windows-msvc")


def invoke(command, work, options, *, file_mib=64):
    try:
        result = limits.capture(command, work, options.timeout, memory_mib=options.memory_mib,
                                file_mib=file_mib, output_bytes=65536,
                                env=dict(os.environ, SOURCE_DATE_EPOCH="0", LC_ALL="C"))
    except limits.MemoryLimit as exc:
        return -getattr(signal, "SIGKILL", 9), b"", str(exc).encode()
    return result.returncode, result.stdout, result.stderr


def verdict(stage, outcome, source, expect, work, *, resolution=None):
    """A diagnostic requires the intended primary location and cfcpp code."""
    status, output, errors = outcome
    failed = {"phase": stage, "status": "ERROR", "exit": status}
    if status:
        try:
            record = json.loads(errors)
        except (ValueError, UnicodeDecodeError):
            record = {}
        if (status != 1 or not isinstance(record, dict) or record.get("severity") != "error"
                or not record.get("code") or not isinstance(record.get("location"), dict)):
            return dict(failed, detail=errors[:800].decode(errors="replace"))
        loc = record["location"]
        file = Path(loc.get("file", ""))
        match = (stage == "translation" and record["code"] == expect.get("code")
                 and loc.get("line") == expect.get("line") and file == source)
        for item in [record, *record.get("notes", [])]:
            where = item.get("location", {})
            path = Path(where.get("file", ""))
            if path.is_relative_to(work):
                where["file"] = path.relative_to(work).as_posix()
        return {"status": "PASS" if match else "DIFF", "phase": stage, "diagnostic": record}
    if stage == "translation" and "code" in expect:
        return {"status": "DIFF", "phase": stage, "detail": "missing diagnostic"}
    if stage in ("translation", "verify", "vm"):
        try:
            record = json.loads(output)
            if resolution:
                require(record["standard"] == "future" and record["base_standard"] == "c++26"
                        and record["base_draft"] == "n5050" and record["proposals"] == []
                        and record["resolutions"] == [resolution], "unexpected issue profile")
            if stage == "vm":
                match = (type(record["result"]) is int and record["result"] == expect["result"]
                         and record["stdout"] == expect.get("stdout", "")
                         and record["stderr"] == "")
                return {"status": "PASS" if match else "DIFF", "phase": stage, "execution": record}
            if stage == "translation":
                require(record["format"] == "cfcpp.check/1" and len(record["sources"]) == 1
                        and record["sources"][0]["status"] == "accepted",
                        "invalid translation response")
            else:
                require(record["valid"] is True, "invalid verification response")
        except (KeyError, TypeError, ValueError, UnicodeDecodeError) as exc:
            return dict(failed, detail=str(exc))
    return {"status": "PASS", "phase": stage}


def check(binary, work, source, year, includes, expect, options, *, bootstrap=False,
          target="vm", extra=(), object_file=None, resolution=None):
    language = (["-std=future", "--resolution=" + resolution] if resolution
                else [f"-std=c++{year}"])
    if bootstrap:
        # Lambda linkage includes its source path. Keep random snapshot
        # directory names out of the compiler inputs in every stage.
        source = source.relative_to(work)
        includes = [path.relative_to(work) for path in includes]
        language.append("--resource-dir=lib/cfcpp")
    flags = ["--json", f"--target={target}", *language, *extra,
             *("-I" + str(p) for p in includes)]
    with TemporaryDirectory(dir=work) as temp:
        scratch = Path(temp)
        ir = scratch / "unit.ir"
        steps = [("preprocess", [binary / "cfcpp", *flags, "-E", source, "-o", scratch / "unit.i"]),
                 ("translation", [binary / "cfcpp-check", *flags, source])]
        if "result" in expect:
            command = [binary / "cfcpp", *flags, "--run"]
            if "arguments" in expect:
                command.extend(["--argv0=upstream-audit", source, "--", *expect["arguments"]])
            else:
                command.append(source)
            steps.append(("vm", command))
        if bootstrap:
            steps.extend([("lower", [binary / "cfcpp-fe", *flags, source, "-o", ir]),
                          ("verify", [binary / "cfcpp-opt", "--json", "--verify", ir])])
        if object_file:
            require(bootstrap and target in (LINUX, DARWIN, *WINDOWS), "unexpected native output")
            object_file.parent.mkdir(exist_ok=True, parents=True)
            steps.append(("object", [binary / "cfcpp-codegen", "--json", "-c", ir,
                                     "-o", object_file]))
        for phase, command in steps:
            try:
                # The compiler's own large translation units can produce over
                # 90 MiB of textual CFIR. Keep the smaller limit for probes.
                if phase == "lower":
                    outcome = invoke(command, work, options, file_mib=128)
                else:
                    outcome = invoke(command, work if bootstrap else scratch, options)
            except subprocess.TimeoutExpired:
                return {"status": "ERROR", "phase": phase, "detail": "timeout"}
            value = verdict(phase, outcome, source, expect, work, resolution=resolution)
            if value["status"] != "PASS" or outcome[0]:
                return value
    return object_verdict(object_file, target) if object_file else value


def windows_header(stream, executable):
    """Distinguish AMD64 COFF, bigobj and PE32+ console programs."""
    data = stream.read(64)
    if executable:
        if len(data) < 64 or data[:2] != b"MZ":
            return False
        offset, = struct.unpack_from("<I", data, 60)
        if offset < 64:
            return False
        stream.seek(offset)
        pe = stream.read(94)
        if len(pe) != 94 or pe[:4] != b"PE\0\0":
            return False
        machine, sections, size, flags, magic = struct.unpack_from("<HH12xHHH", pe, 4)
        subsystem, = struct.unpack_from("<H", pe, 92)
        return (machine == 0x8664 and sections > 0 and size >= 70 and
                flags & 0x2002 == 2 and magic == 0x20b and subsystem == 3)
    if len(data) < 20:
        return False
    if data.startswith(b"\0\0\xff\xff"):
        if len(data) < 56:
            return False
        version, machine = struct.unpack_from("<HH", data, 4)
        sections, = struct.unpack_from("<I", data, 44)
        return (version == 2 and machine == 0x8664 and sections > 0 and
                data[12:28] == bytes.fromhex("c7a1bad1eebaa94baf20faf66aa4dcb8"))
    machine, sections, size, flags = struct.unpack_from("<HH12xHH", data)
    return machine == 0x8664 and sections > 0 and size == 0 and not flags & 0x2002


def native_header(path, target, *, executable):
    """Check the file format, architecture and file kind of each new output."""
    if not path.is_file():
        return False
    with path.open("rb") as stream:
        if target in WINDOWS:
            return windows_header(stream, executable)
        header = stream.read(32)
    if target == DARWIN:
        if len(header) != 32:
            return False
        magic, cpu, subtype, kind = struct.unpack_from("<4I", header)
        return (magic == 0xFEEDFACF and cpu == 0x0100000C and subtype == 0
                and kind == (2 if executable else 1))
    if target != LINUX or len(header) < 20 or not header.startswith(b"\x7fELF\x02\x01"):
        return False
    kind, machine = struct.unpack_from("<HH", header, 16)
    return machine == 62 and kind in ((2, 3) if executable else (1,))


def object_verdict(path, target):
    if native_header(path, target, executable=False):
        return {"status": "PASS", "phase": "object"}
    return {"status": "ERROR", "phase": "object", "detail": "invalid object header"}


def control(compiler, work, source, include, year, options, *, extra=()):
    # Consumer validity is independent of cfcpp support. Never execute the
    # native compiler's output, or run build systems from downloaded archives.
    command = [compiler, f"-std=c++{year}", "-fsyntax-only", *extra, "-I", include, source]
    try:
        status, _, errors = invoke(command, work, options)
    except subprocess.TimeoutExpired:
        return {"status": "ERROR", "detail": "timeout"}
    if status:
        return {"status": "ERROR", "exit": status, "detail": errors[:800].decode(errors="replace")}
    return {"status": "PASS"}
