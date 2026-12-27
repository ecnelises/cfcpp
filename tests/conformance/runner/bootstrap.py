"""Translate the compiler and check native self-hosting stages serially."""
import json
from pathlib import Path
import platform
import shutil
import subprocess
from tempfile import mkdtemp

from .audit import DARWIN, LINUX, WINDOWS, check, invoke, native_header, object_verdict, verdict
from .plan import DRAFTS, require
from .snapshot import TOOLS, alias_tool, copy_inputs, digest

SMOKE = """template<class T> constexpr T plus_two(T n) { return n + 2; }
static_assert(plus_two(1) == 3);
int main() { return plus_two(40); }
"""


def native_host(options):
    if options.bootstrap_target in WINDOWS:
        return platform.system() == "Windows" and platform.machine().lower() in ("amd64", "x86_64")
    if options.bootstrap_target == DARWIN:
        return platform.system() == "Darwin" and platform.machine() == "arm64"
    return (platform.system() == "Linux" and platform.machine() == "x86_64"
            and options.sysroot == Path("/"))


def stage_directory(options, number=1):
    windows = options.bootstrap_target in WINDOWS
    if windows:
        require(options.sysroot is None, "Windows bootstrap uses the host toolchain")
        require(native_host(options), "Windows bootstrap requires an x64 Windows host")
    elif options.sysroot is None:
        require(options.stages == 1, "additional stages need --bootstrap-sysroot")
        require(options.bootstrap_target == LINUX, "a Darwin bootstrap needs --bootstrap-sysroot")
        return None
    require(options.suite == "bootstrap", "a bootstrap sysroot requires --suite bootstrap")
    if not windows:
        root = options.sysroot.resolve(strict=True)
        require((root / "usr/include").is_dir(), "expected a sysroot with usr/include")
        if options.bootstrap_target == DARWIN:
            require((root / "usr/lib/libSystem.tbd").is_file(), "expected a macOS SDK with libSystem")
        options.sysroot = root
    if options.stages > 1:
        require(native_host(options) and not options.filter,
                "additional stages need an unfiltered native build with a host-compatible sysroot")
    parent = options.json.resolve().parent
    parent.mkdir(parents=True, exist_ok=True)
    return Path(mkdtemp(prefix=f"stage{number}-", dir=parent))


def sources(binary, work, project, stage, options):
    src = work / "src"
    copy_inputs(project / "src", src)
    flags = []
    target = "vm"
    if stage:
        # Preserve the exact inputs needed to reproduce a single failed
        # translation unit even if the working tree subsequently changes.
        shutil.copytree(src, stage / "src")
        target = options.bootstrap_target
        if target not in WINDOWS:
            flags = ["--sysroot=" + str(options.sysroot), "-D_POSIX_C_SOURCE=200809L"]
        if target == DARWIN:
            # Only the compiler build uses the narrow Darwin ABI declarations.
            flags.append("-Ilib/cfcpp/runtime/darwin/bootstrap")
        elif target == LINUX:
            flags.append("-D_DEFAULT_SOURCE=1")
        elif target in WINDOWS:
            flags.append("-Ilib/cfcpp/runtime/windows/bootstrap")
    for path in sorted(src.rglob("*.cpp")):
        name = path.relative_to(work).as_posix()
        if not options.pattern.search(name):
            continue
        obj = stage / "obj" / Path(name).with_suffix(".o") if stage else None
        result = check(binary, work, path, 23, [src], {}, options, bootstrap=True,
                       target=target, extra=flags, object_file=obj)
        if obj and result["status"] == "PASS":
            result.update(object=obj.relative_to(stage).as_posix(), object_sha256=digest(obj))
        yield {"suite": "bootstrap", "profile": "native" if stage else "translation-unit",
               "id": name, "standard": "c++23", "draft": DRAFTS[23], "target": target,
               "flags": flags, "source_sha256": digest(path), **result}


def link_stage(binary, work, stage, rows, options):
    if options.filter:
        return {"status": "SKIP", "phase": "link", "reason": "filtered translation units"}
    if not rows or any(r["status"] != "PASS" for r in rows):
        return {"status": "SKIP", "phase": "link", "reason": "missing objects"}
    objects = [stage / r["object"] for r in rows]
    for obj, row in zip(objects, rows):
        require(digest(obj) == row["object_sha256"], f"object changed before link: {obj}")
    target = options.bootstrap_target
    suffix = ".exe" if target in WINDOWS else ""
    output = stage / ("bin/cfcpp" + suffix)
    smoke = stage / ("smoke" + suffix)
    output.parent.mkdir()
    flags = ["--target=" + target]
    if options.sysroot is not None:
        flags.append("--sysroot=" + str(options.sysroot))
    link_args = []
    source = "smoke.cpp"
    if target in WINDOWS:
        # Match the CMake build of the compiler, including its UTF-8 argv.
        # These options belong to the driver, not to the program it builds.
        manifest = work / "src/tools/cfcpp.manifest"
        link_args = ["--stack-reserve=33554432", f"--windows-manifest={manifest}", "bcrypt.lib"]
        source = "smoke \u6e90-\U0001f6a2.cpp"
    commands = [("link", [binary / "cfcpp", *flags, *objects, *link_args, "-o", output])]
    native = native_host(options)
    if native:
        (stage / source).write_text(SMOKE)
        commands.extend([
            ("smoke", [output, "--target=vm", "--run", "--json", source]),
            ("native-build", [output, *flags, "-std=c++23",
                              source, "-o", smoke]),
            ("native-run", [smoke]),
        ])
    result = {}
    for phase, command in commands:
        result["phase"] = phase
        try:
            status, out, err = invoke(command, stage, options, file_mib=512 if phase == "link" else 64)
        except subprocess.TimeoutExpired:
            return dict(result, status="ERROR", detail="timeout")
        except OSError as exc:
            return dict(result, status="ERROR", detail=str(exc))
        if phase == "native-run":
            result["native_exit"] = status
            if status != 42 or out or err:
                return dict(result, status="ERROR" if status < 0 else "DIFF",
                            stdout=out[:800].decode(errors="replace"),
                            stderr=err[:800].decode(errors="replace"))
            continue
        if status:
            return dict(result, status="DIFF" if status == 1 else "ERROR", exit=status,
                        detail=err[:4000].decode(errors="replace"))
        if phase == "link":
            if not native_header(output, target, executable=True):
                return dict(result, status="ERROR", detail=f"expected a {target} executable")
            result["binary_sha256"] = digest(output)
            for tool in TOOLS:
                if tool != "cfcpp":
                    alias_tool(output, output.parent / (tool + suffix))
            shutil.copytree(work / "lib/cfcpp", stage / "lib/cfcpp")
        elif phase == "native-build":
            if not native_header(smoke, target, executable=True):
                return dict(result, status="ERROR", detail="invalid native smoke executable")
            result["native_sha256"] = digest(smoke)
        elif phase == "smoke":
            result["smoke_sha256"] = digest(stage / source)
            try:
                run = json.loads(out)
                if (run["standard"] != "c++23" or type(run["result"]) is not int or
                        run["result"] != 42 or run["stdout"] != "" or run["stderr"] != ""):
                    return dict(result, status="DIFF", execution=run)
            except (KeyError, TypeError, ValueError, UnicodeDecodeError):
                return dict(result, status="ERROR", detail="invalid smoke result")
            result["execution"] = run
    return dict(result, status="PASS", smoke="ran" if native else "not run on this host")

def rebuild(binary, work, stage, rows, options, number):
    """Use the previous stage's driver on the original immutable inputs."""
    shutil.copytree(work / "src", stage / "src")
    target = options.bootstrap_target
    for previous in rows:
        source = work / previous["id"]
        obj = stage / previous["object"]
        require(digest(source) == previous["source_sha256"], f"source changed: {source}")
        obj.parent.mkdir(exist_ok=True, parents=True)
        command = [binary / "cfcpp", "--json", "--target=" + target, "-std=c++23",
                   *previous["flags"], "--resource-dir=lib/cfcpp",
                   "-Isrc", "-c", source.relative_to(work), "-o", obj]
        try:
            result = verdict("object", invoke(command, work, options), source, {}, work)
        except subprocess.TimeoutExpired:
            result = {"status": "ERROR", "phase": "object", "detail": "timeout"}
        except OSError as exc:
            result = {"status": "ERROR", "phase": "object", "detail": str(exc)}
        if result["status"] == "PASS":
            result = object_verdict(obj, target)
        if result["status"] == "PASS":
            fingerprint = digest(obj)
            result.update(object=previous["object"], object_sha256=fingerprint,
                          identical=fingerprint == previous["object_sha256"])
        yield {"suite": "bootstrap", "profile": f"stage{number}", "id": previous["id"],
               "standard": "c++23", "draft": DRAFTS[23], "target": target,
               "flags": previous["flags"], "source_sha256": previous["source_sha256"], **result}
