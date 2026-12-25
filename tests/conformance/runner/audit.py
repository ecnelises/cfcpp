"""Resource-bounded, serial compiler probes for external inputs and self-compilation."""
import json
import os
from pathlib import Path
import resource
import signal
import subprocess
from tempfile import TemporaryDirectory, TemporaryFile

from .plan import require


def limit_resources(memory_mib, file_mib=64):
    # Only the child and its descendants inherit these limits.
    for kind, maximum in ((resource.RLIMIT_AS, memory_mib * 1024**2),
                          (resource.RLIMIT_FSIZE, file_mib * 1024**2),
                          (resource.RLIMIT_CORE, 0)):
        soft, hard = resource.getrlimit(kind)
        if soft != resource.RLIM_INFINITY:
            maximum = min(soft, maximum)
        resource.setrlimit(kind, (maximum, hard))


def invoke(command, work, options, *, file_mib=64):
    with TemporaryFile() as out, TemporaryFile() as err:
        with subprocess.Popen(command, cwd=work, stdin=subprocess.DEVNULL, stdout=out, stderr=err,
                              start_new_session=True,
                              env=dict(os.environ, SOURCE_DATE_EPOCH="0", LC_ALL="C"),
                              preexec_fn=lambda: limit_resources(options.memory_mib, file_mib)) as process:
            try:
                status = process.wait(timeout=options.timeout)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
                raise
        out.seek(0)
        err.seek(0)
        return status, out.read(65536), err.read(65536)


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
            require(bootstrap and target == "x86_64-linux", "unexpected native output")
            object_file.parent.mkdir(exist_ok=True, parents=True)
            steps.append(("object", [binary / "cfcpp-codegen", "--json", "-c", ir,
                                     "-o", object_file]))
        for phase, command in steps:
            try:
                outcome = invoke(command, work if bootstrap else scratch, options)
            except subprocess.TimeoutExpired:
                return {"status": "ERROR", "phase": phase, "detail": "timeout"}
            value = verdict(phase, outcome, source, expect, work, resolution=resolution)
            if value["status"] != "PASS" or outcome[0]:
                return value
    return object_verdict(object_file) if object_file else value


def object_verdict(path):
    # ELF64, little endian, relocatable x86-64. Each stage uses a fresh
    # output directory. A successful process must produce a new object.
    if path.is_file():
        with path.open("rb") as stream:
            header = stream.read(20)
        if header.startswith(b"\x7fELF\x02\x01") and header[16:] == b"\x01\x00>\x00":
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
