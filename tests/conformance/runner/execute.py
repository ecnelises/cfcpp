"""Run only defined behavior on native machines or a reference compiler."""
from dataclasses import dataclass, replace
import hashlib
import importlib.util
import json
import os
import re
from pathlib import Path
import shutil
import signal
import subprocess
from tempfile import TemporaryDirectory

from . import edg, limits, msvc
from .links import denied_links, link_defines
from .plan import VM_MODES


@dataclass(frozen=True)
class Invocation:
    case: object
    target: str
    level: int | None
    reference: str = ""
    sysroot: Path | None = None
    future: bool = False
    reference_args: tuple[str, ...] = ()
    reference_kind: str = "gnu"
    reference_standard: str = ""

    @property
    def translation_only(self):
        return bool(self.reference) and (self.reference_kind == "edg" or bool(self.case.profile))

    @property
    def standard(self):
        return "future" if self.future else f"c++{self.case.year}"

    def check_module(self, ir):
        if (ir["format"], ir["standard"], ir["target"]) != (
                "cfcpp.ir/1", self.standard, self.target):
            return False
        if self.future:
            return (ir["base_standard"], ir["base_draft"], ir["proposals"]) == (
                "c++26", "n5050", [])
        return not {"base_standard", "base_draft", "proposals"}.intersection(ir)


@dataclass(frozen=True)
class Verdict:
    status: str
    phase: str
    detail: str = ""
    code: str = ""
    engine: str = ""
    imports: tuple[str, ...] = ()
    reference_diagnostic: dict | None = None
    denied_links: tuple[str, ...] | None = None


def outcome(verdict, gap=None):
    if not gap or verdict.status in ("ERROR", "SKIP"):
        return verdict
    if verdict.status == "PASS":
        return Verdict("XPASS", verdict.phase, "retire or narrow known gap: " + gap.reason)
    if (verdict.phase, verdict.code) == (gap.phase, gap.code) and gap.detail in verdict.detail:
        return Verdict("XFAIL", verdict.phase, gap.reason + " / " + verdict.detail, verdict.code)
    return verdict


def failure(phase, text, code=""):
    return Verdict("FAIL", phase, text, code)


def error(phase, text):
    return Verdict("ERROR", phase, text)


def invoke(command, cwd, timeout, data=None):
    return subprocess.run(command, cwd=cwd, capture_output=True, input=data, timeout=timeout,
                          stdin=subprocess.DEVNULL if data is None else None)


def excerpt(data):
    return data[:1800].decode("utf-8", "backslashreplace")


def diagnostic(p, phase, case, expected=False):
    if p.returncode < 0:
        return error(phase, f"compiler terminated by signal {-p.returncode}")
    if p.returncode == 0:
        if expected:
            return failure(phase, f"expected {case.code} on line {case.line}, succeeded")
        return None
    if p.returncode != 1:
        return error(phase, f"unexpected tool exit {p.returncode} / {excerpt(p.stderr)}")
    try:
        records = [json.loads(line) for line in p.stderr.splitlines()]
        errors = [r for r in records if r["severity"] == "error"]
        if len(errors) != 1:
            return error(phase, f"expected exactly one structured error / {excerpt(p.stderr)}")
        detail = errors[0]
        code, loc = detail["code"], detail["location"]
        file, line, col = loc["file"], loc["line"], loc["column"]
        message = f"{file}:{line}:{col} {code} / " + detail["message"]
    except (KeyError, AttributeError, ValueError, TypeError):
        return error(phase, "invalid diagnostic / " + excerpt(p.stderr))
    if code.startswith(("E.input", "E.ir.", "E.driver")):
        return error(phase, message)
    if not expected:
        return failure(phase, message, code)
    if code != case.code or file != str(case.path) or line != case.line or col < 1 or (
            case.column and case.column != col):
        return failure(phase, f"expected {case.code} at {case.path}:{case.line} / got {message}", code)
    if case.cross_unit:
        if case.ifndr and detail.get("behavior") != "ill-formed-no-diagnostic-required":
            return failure(phase, "missing IFNDR classification", code)
        peers = {str(p) for p in case.extra_sources()}
        notes = detail.get("notes", [])
        if not isinstance(notes, list) or not any(
                isinstance(n, dict) and isinstance(n.get("location"), dict)
                and n["location"].get("file") in peers
                and type(n["location"].get("line")) is int and n["location"]["line"] > 0
                for n in notes):
            return failure(phase, "missing previous definition in a peer unit", code)
    if case.call_line:
        notes = detail.get("notes", [])
        if not isinstance(notes, list) or any(not isinstance(n, dict) or
                not isinstance(n.get("location"), dict) for n in notes):
            return error(phase, "invalid diagnostic notes")
        if not any(n["location"].get("file") == str(case.path) and
                   n["location"].get("line") == case.call_line and
                   type(n["location"].get("column")) is int and n["location"]["column"] > 0 and
                   str(n.get("message", "")).startswith("in call to ") for n in notes):
            return failure(phase, f"expected call note at {case.path}:{case.call_line}", code)
    return Verdict("PASS", phase, code=code)


def terminated(phase, status, stderr):
    try:
        name = signal.Signals(-status).name
    except ValueError:
        name = f"signal {-status}"
    detail = "program terminated by " + name
    if stderr:
        detail += " / " + excerpt(stderr)
    return failure(phase, detail, "signal." + str(-status))


def compare(case, status, out, err, phase="execute", *, windows_text=False):
    # Only subprocess return codes have the POSIX signal convention. The
    # VM reports signed C++ return values, including legitimate negatives.
    if phase == "reference-execute" and status < 0:
        return terminated(phase, status, err)
    actual = (status, out, err)
    expected = (case.result, case.stdout.encode(), case.stderr.encode())
    # Native UCRT text streams expand LF to CRLF. Keep exact binary
    # matches and never normalize guest output, input or lone CR bytes.
    if windows_text or (phase == "reference-execute" and os.name == "nt"):
        def stream(data, want):
            return want if data == want.replace(b"\n", b"\r\n") else data

        actual = (status, stream(out, expected[1]), stream(err, expected[2]))
    if actual != expected:
        return failure(phase, f"expected {expected!r}, got {repr(actual)[:1600]}")
    return Verdict("PASS", phase)


def runs_natively(host, target):
    return target == host or (host == "x86_64-windows-gnu" and target == "x86_64-windows-msvc")


def native_command(host, target, program, sysroot, models):
    if runs_natively(host, target):
        return [program], ""
    if target.endswith("-linux"):
        emulator = "qemu-" + target.split("-")[0]
        if not shutil.which(emulator):
            return [], "missing " + emulator
        if sysroot:
            prefix = sysroot / "usr" / (target + "-gnu")
            if not (prefix / "lib/crt1.o").is_file():
                prefix = sysroot
            return [emulator, "-L", prefix, program], ""
        return [emulator, program], ""
    if not importlib.util.find_spec("unicorn"):
        return [], "Unicorn CPU emulator is unavailable"
    import sys
    # The model directory is a verified input snapshot. Importing its
    # helpers must not add __pycache__ files during a cross-target run.
    return [sys.executable, "-B", models / "emulate.py", program, target, "--json", "--stdin"], ""


def runtime_dir(tmp):
    # Tests may create files named "test" or "oracle". Truncating the
    # running binary can fail with ETXTBSY or crash a user-mode emulator.
    cwd = tmp / "runtime"
    cwd.mkdir()
    # GetCurrentDirectoryW preserves the spelling passed to CreateProcess.
    # Use the directory's actual name even when TEMP has different casing
    # or names a junction. Keep lexical path comparisons case-sensitive.
    return cwd.resolve(strict=True)


def native(job, exe, host, tmp, timeout, models):
    local = runs_natively(host, job.target)
    cmd, why = native_command(host, job.target, exe, job.sysroot, models)
    if why:
        return Verdict("SKIP", "execute", why)
    proc = invoke(cmd, runtime_dir(tmp), timeout, job.case.input_bytes)
    if proc.returncode < 0:
        return replace(terminated("execute", proc.returncode, proc.stderr),
                       engine="native" if local else "emulator")
    if not local and not job.target.endswith("-linux"):
        if proc.returncode != 0 or proc.stderr:
            return error("emulate", excerpt(proc.stderr))
        report = json.loads(proc.stdout)
        result = compare(job.case, report["result"], report["stdout"].encode(),
                         report["stderr"].encode())
        imports = tuple(report["imports"])
        return replace(result, engine="unicorn-c-abi-model" if imports else "unicorn",
                       imports=imports)
    return replace(compare(job.case, proc.returncode, proc.stdout, proc.stderr,
                           windows_text=local and os.name == "nt"),
                   engine="native" if local else "qemu-user")


GNU_ERROR = re.compile(rb"^(.+?):(\d+):(?:\d+:)? (?:fatal )?error:", re.MULTILINE)


def negative_reference(case, process, phase, engine=""):
    """Separate acceptance from a diagnostic anchored on another source line."""
    info = {"expected_line": case.reference_line}
    if not process.returncode:
        info["match"] = "accepted"
        return Verdict("FAIL", phase, "reference accepted the negative case",
                       engine=engine, reference_diagnostic=info)
    if engine == "edg-frontend":
        pattern = edg.DIRECTIVE if process.returncode == 4 else edg.ERROR
        errors = pattern.findall(process.stderr)
    elif engine == "msvc":
        errors = msvc.ERROR.findall(msvc.diagnostics(process, case.path))
    else:
        if process.returncode != 1:
            return error(phase, f"reference exit {process.returncode} / " + excerpt(process.stderr))
        errors = [(path, line, b"") for path, line in GNU_ERROR.findall(process.stderr)]
    first = None
    for path, number, code in errors:
        location = {"file": Path(os.fsdecode(path)).name, "line": int(number)}
        same_file = Path(os.fsdecode(path)) == case.path if engine == "msvc" else path == bytes(case.path)
        if same_file and int(number) == case.reference_line:
            return Verdict("PASS", phase, code=code.decode(), engine=engine,
                           reference_diagnostic=dict(info, match="expected-line", **location))
        if first is None:
            kind = "different-line" if same_file else "different-file"
            first = dict(info, match=kind, **location)
    info = first or dict(info, match="no-location")
    detail = f"reference diagnostic {info['match']} (expected line {case.reference_line})"
    diagnostics = msvc.diagnostics(process, case.path) if engine == "msvc" else process.stderr
    return Verdict("FAIL", phase, detail + " / " + excerpt(diagnostics),
                   engine=engine, reference_diagnostic=info)


def edg_reference(job, tmp, timeout):
    case = job.case
    phase = "reference-translate"
    engine = "edg-frontend"
    if case.uses_modules:
        return Verdict("SKIP", phase, "EDG module mapping unavailable", engine=engine)
    flags = edg.flags(job.reference, case.year, job.reference_args)
    run = not job.translation_only and case.mode == "run"
    exe = tmp / "oracle"
    objects = []
    # EDG emits intermediate files into the working directory. A separate
    # directory per test isolates generated C, prelink metadata and objects.
    paths = [*case.extra_sources(), case.path]
    for i, path in enumerate(paths):
        primary = i + 1 == len(paths)
        if not run:
            args = [*edg.translation_flags(job.reference_args), path]
        elif primary:
            args = [path, *objects, "-o", exe]
        else:
            obj = tmp / f"unit{i}.o"
            objects.append(obj)
            args = ["-c", path, "-o", obj]
        p = limits.capture([*flags, *args], tmp, timeout)
        if p.returncode < 0 or any(fault in p.stderr for fault in edg.FAULTS):
            return Verdict("ERROR", phase, f"EDG terminated ({p.returncode}) / " +
                           excerpt(p.stderr), engine=engine)
        if p.returncode == 4 and (header := edg.unavailable_header(p.stderr)):
            return Verdict("SKIP", phase, "unavailable EDG header " + header, engine=engine)
        # EDG treats an active #error as a catastrophic source diagnostic.
        # All other catastrophic failures stay distinct from normal errors.
        directive = p.returncode == 4 and edg.DIRECTIVE.search(p.stderr)
        if primary and case.mode == "diagnose":
            if p.returncode not in (0, 2) and not directive:
                return Verdict("ERROR", phase, excerpt(p.stderr), engine=engine)
            return negative_reference(case, p, phase, engine)
        if p.returncode:
            rejected = directive or p.returncode == 2 or (run and p.returncode == 1)
            status = "FAIL" if rejected else "ERROR"
            return Verdict(status, phase, excerpt(p.stderr), engine=engine)
    if not run:
        return Verdict("PASS", phase, engine=engine)
    proc = limits.capture([exe], runtime_dir(tmp), timeout, case.input_bytes)
    return replace(compare(case, proc.returncode, proc.stdout, proc.stderr, "reference-execute"),
                   engine="edg-native")


def msvc_reference(job, tmp, timeout):
    phase, p, exe = msvc.compile_case(job, tmp, timeout)
    diagnostics = msvc.diagnostics(p, job.case.path)
    if phase == "reference-unit" or p.returncode not in (0, 2) or msvc.FAULT.search(diagnostics):
        return error(phase, f"cl exit {p.returncode} / " + excerpt(diagnostics))
    if job.case.mode == "diagnose":
        return negative_reference(job.case, p, phase, "msvc")
    if p.returncode:
        return failure(phase, excerpt(diagnostics))
    if not exe:
        return Verdict("PASS", "reference-translate", engine="msvc")
    run = limits.capture([exe], runtime_dir(tmp), timeout, job.case.input_bytes)
    return replace(compare(job.case, run.returncode, run.stdout, run.stderr, "reference-execute",
                           windows_text=True), engine="msvc")


def reference(job, tmp, timeout):
    case = job.case
    if case.mode in VM_MODES:
        raise ValueError("checked-only behavior cannot be sent to a reference compiler")
    # Repeated defaults can expand exponentially in external frontends.
    # Keep the full stress input in cfcpp's suite, including in strict runs.
    if case.id == "templates/dependent-value-recursive-default":
        return Verdict("SKIP", "reference", "cfcpp-only recursive default stress test")
    if job.reference_kind in ("edg", "edg-run"):
        return edg_reference(job, tmp, timeout)
    if job.reference_kind == "msvc":
        return msvc_reference(job, tmp, timeout)
    exe = tmp / "oracle"
    flags = [job.reference, *job.reference_args, f"-std=c++{case.year}", "-pedantic-errors"]
    objects = []
    clang = False
    if case.uses_modules:
        # Keep all reference BMIs and objects in the per-case directory.
        info = limits.capture([*flags, "-dM", "-E", "-x", "c++", "-"], tmp, timeout, b"")
        if info.returncode:
            return error("reference", excerpt(info.stderr))
        clang = b"#define __clang__ " in info.stdout
        if not clang and b"#define __GNUC__ " in info.stdout and "-fmodules-ts" not in flags:
            flags.append("-fmodules-ts")
    for index, path in enumerate(case.extra_sources()):
        obj = tmp / f"unit{index}.o"
        objects.append(obj)
        if clang and path.suffix == ".cppm":
            bmi = obj.with_suffix(".pcm")
            p = limits.capture([*flags, "-x", "c++-module", "--precompile", path, "-o", bmi],
                       tmp, timeout)
            if p.returncode:
                return error("reference-module", excerpt(p.stderr))
            p = limits.capture([*flags, "-c", bmi, "-o", obj], tmp, timeout)
            module = re.search(r"^(?:export +)?module +([A-Za-z0-9_.:]+)\s*;",
                               path.read_text(encoding="utf-8"), re.MULTILINE)
            if not module:
                return error("reference-module", f"cannot identify module in {path}")
            flags.append(f"-fmodule-file={module[1]}={bmi}")
        else:
            p = limits.capture([*flags, "-x", "c++", "-c", path, "-o", obj], tmp, timeout)
        if p.returncode:
            return error("reference-unit", excerpt(p.stderr))
    args = [*flags, case.path]
    execute = case.mode == "run" and not job.translation_only
    args += [*objects, "-O0", "-o", exe] if execute else ["-fsyntax-only"]
    p = limits.capture(args, tmp, timeout, env=dict(os.environ, LC_ALL="C"))
    if p.returncode < 0 or b"internal compiler error" in p.stderr:
        return error("reference", "reference compiler fault / " + excerpt(p.stderr))
    if case.mode == "diagnose":
        return negative_reference(case, p, "reference")
    if p.returncode:
        return failure("reference", excerpt(p.stderr))
    if not execute:
        return Verdict("PASS", "reference-translate")
    run = limits.capture([exe], runtime_dir(tmp), timeout, case.input_bytes)
    return compare(case, run.returncode, run.stdout, run.stderr, "reference-execute")


@dataclass
class Translation:
    """One verified, immutable CFIR input for an optimization-level sweep."""
    key: tuple = ()
    module: bytes | None = None
    digest: str = ""

    def bind(self, job, binary, args):
        # Never reuse a translation across distinct cases, snapshots, modes,
        # targets, sysroots or commands, even if scheduling changes.
        key = (replace(job, level=None), binary, tuple(args))
        if self.key and self.key != key:
            raise ValueError("incompatible front-end inputs in one sweep")
        self.key = key

    def accept(self, module):
        self.module = module
        self.digest = hashlib.sha256(module).hexdigest()


def run_one(job, binary, host, timeout, translation=None):
    case, target = job.case, job.target
    phase = "prepare"
    try:
        with TemporaryDirectory(prefix="cfcpp-case-") as work:
            tmp = Path(work)
            denied = None
            defines = []
            if case.filesystem_links and os.name == "nt" and runs_natively(host, target):
                denied = denied_links(tmp)
                defines = link_defines(denied)
            if job.reference:
                phase = "reference"
                if defines:
                    job = replace(job, reference_args=(*job.reference_args, *defines))
                return replace(reference(job, tmp, timeout), denied_links=denied)

            def tool(name, *args, input=None, cwd=tmp):
                return invoke([binary / f"cfcpp-{name}", "--json", *args], cwd, timeout, input)

            # The front end embeds runtime calls and __STDC_HOSTED__ in
            # the IR. Its environment must agree with the final link.
            flags = []
            if target != "vm" and case.mode == "run" and not case.hosted:
                flags.append("-ffreestanding")
            if job.sysroot:
                flags.append(f"--sysroot={job.sysroot}")
            # ODR checks cite the later definition and attach the earlier
            # one as a note. Keep the primary file as the diagnostic site.
            sources = ([*case.extra_sources(), case.path] if case.cross_unit else
                       [case.path, *case.extra_sources()])
            args = [*flags, *defines, f"--target={target}", f"-std={job.standard}", *sources]
            if case.mode == "diagnose":
                phase = "check"
                return diagnostic(tool("check", *args), phase, case, True)

            phase = "front"
            if translation is None:
                translation = Translation()
            translation.bind(job, binary, args)
            if translation.module is None:
                fe = tool("fe", *args)
                fail = diagnostic(fe, phase, case)
                if fail:
                    return fail
                if not job.check_module(json.loads(fe.stdout)):
                    return error(phase, "unexpected module metadata")
                phase = "verify"
                verification = tool("opt", "--verify", "-", input=fe.stdout)
                if verification.returncode or json.loads(verification.stdout) != {"valid": True}:
                    return error(phase, excerpt(verification.stderr))
                translation.accept(fe.stdout)
            if case.mode in {"constexpr", "accept"}:
                return Verdict("PASS", "verify")

            phase = "opt"
            optimized = tool("opt", f"-O{job.level}", "-", input=translation.module)
            if optimized.returncode:
                return error(phase, excerpt(optimized.stderr))
            if not job.check_module(json.loads(optimized.stdout)):
                return error(phase, "optimizer changed the module language or target")
            phase = "link"
            if target != "vm":
                if case.mode in VM_MODES:
                    return error(phase, "refusing native execution of checked-only case")
                if case.hosted and target.endswith("-linux") and target != host and not job.sysroot:
                    return Verdict("SKIP", phase, "hosted cross runtime unavailable")
                if not runs_natively(host, target):
                    if "-windows" in target:
                        ld = "link.exe" if "-windows" in host else "lld-link"
                    else:
                        ld = "ld64.lld" if target.endswith("-darwin") else "ld.lld"
                    if not shutil.which(ld):
                        return Verdict("SKIP", phase, f"missing linker {ld}")
            exe = tmp / ("test.cfvm" if target == "vm" else "test")
            binary_output = tool("codegen", "--link", *flags, "-o", exe, "-", input=optimized.stdout)
            if binary_output.returncode:
                # link.exe writes diagnostics to stdout, even when the
                # driver requests JSON diagnostics from its own stages.
                text = excerpt(binary_output.stderr or binary_output.stdout)
                return (error if binary_output.returncode < 0 else failure)(phase, text)
            phase = "execute"
            if target != "vm":
                result = native(job, exe, host, tmp, timeout, binary.parent / "models")
                return replace(result, denied_links=denied)
            # The linked VM image is a file. Pipe guest input separately
            # so zero bytes and newlines are preserved without argv limits.
            proc = tool("vm", exe, "--stdin=-", input=case.input_bytes, cwd=runtime_dir(tmp))
            verdict = diagnostic(proc, phase, case, case.mode in VM_MODES)
            if verdict:
                return replace(verdict, engine="cfcpp-vm")
            result = json.loads(proc.stdout)
            return replace(compare(case, result["result"], result["stdout"].encode(),
                                   result.get("stderr", "").encode()), engine="cfcpp-vm")
    except subprocess.TimeoutExpired:
        return error(phase, f"timeout after {timeout}s")
    except (OSError, KeyError, TypeError, ValueError) as exc:
        return error(phase, str(exc))
