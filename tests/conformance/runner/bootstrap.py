"""Translate the compiler and check native self-hosting stages serially."""
import json
from pathlib import Path
import platform
import shutil
import subprocess
from tempfile import mkdtemp

from .audit import check, invoke, object_verdict, verdict
from .plan import DRAFTS, require
from .snapshot import TOOLS, digest

LINUX = "x86_64-linux"
SMOKE = """template<class T> constexpr T plus_two(T n) { return n + 2; }
static_assert(plus_two(1) == 3);
int main() { return plus_two(40); }
"""


def native_host(options):
    return (platform.system() == "Linux" and platform.machine() == "x86_64"
            and options.sysroot == Path("/"))


def stage_directory(options, number=1):
    if options.sysroot is None:
        require(options.stages == 1, "additional stages need --bootstrap-sysroot /")
        return None
    require(options.suite == "bootstrap", "a bootstrap sysroot requires --suite bootstrap")
    root = options.sysroot.resolve(strict=True)
    require((root / "usr/include").is_dir(), "expected a Linux root with usr/include")
    options.sysroot = root
    if options.stages > 1:
        require(native_host(options) and not options.filter,
                "additional stages need an unfiltered x86-64 Linux build with --bootstrap-sysroot /")
    parent = options.json.resolve().parent
    parent.mkdir(parents=True, exist_ok=True)
    return Path(mkdtemp(prefix=f"stage{number}-", dir=parent))


def sources(binary, work, project, stage, options):
    src = work / "src"
    shutil.copytree(project / "src", src)
    flags = []
    target = "vm"
    if stage:
        # Preserve the exact inputs needed to reproduce a single failed
        # translation unit even if the working tree subsequently changes.
        shutil.copytree(src, stage / "src")
        target = LINUX
        flags = ["--sysroot=" + str(options.sysroot), "-D_POSIX_C_SOURCE=200809L",
                 "-D_DEFAULT_SOURCE=1"]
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


def executable(path):
    if not path.is_file():
        return False
    with path.open("rb") as stream:
        header = stream.read(20)
    return (len(header) == 20 and header.startswith(b"\x7fELF\x02\x01")
            and header[16:18] in (b"\x02\0", b"\x03\0") and header[18:20] == b"\x3e\0")


def link_stage(binary, work, stage, rows, options):
    if options.filter:
        return {"status": "SKIP", "phase": "link", "reason": "filtered translation units"}
    if not rows or any(r["status"] != "PASS" for r in rows):
        return {"status": "SKIP", "phase": "link", "reason": "missing objects"}
    objects = [stage / r["object"] for r in rows]
    for obj, row in zip(objects, rows):
        require(digest(obj) == row["object_sha256"], f"object changed before link: {obj}")
    output = stage / "bin/cfcpp"
    output.parent.mkdir()
    commands = [("link", [binary / "cfcpp", "--target=" + LINUX, "--sysroot=" + str(options.sysroot),
                          *objects, "-o", output])]
    native = native_host(options)
    if native:
        (stage / "smoke.cpp").write_text(SMOKE)
        commands.extend([
            ("smoke", [output, "--target=vm", "--run", "--json", "smoke.cpp"]),
            ("native-build", [output, "--target=" + LINUX, "--sysroot=/", "-std=c++23",
                              "smoke.cpp", "-o", stage / "smoke"]),
            ("native-run", [stage / "smoke"]),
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
            if not executable(output):
                return dict(result, status="ERROR", detail="expected an x86-64 Linux executable")
            result["binary_sha256"] = digest(output)
            for tool in TOOLS:
                if tool != "cfcpp":
                    (output.parent / tool).symlink_to("cfcpp")
            shutil.copytree(work / "lib/cfcpp", stage / "lib/cfcpp")
        elif phase == "native-build":
            if not executable(stage / "smoke"):
                return dict(result, status="ERROR", detail="invalid native smoke executable")
            result["native_sha256"] = digest(stage / "smoke")
        elif phase == "smoke":
            result["smoke_sha256"] = digest(stage / "smoke.cpp")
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
    for previous in rows:
        source = work / previous["id"]
        obj = stage / previous["object"]
        require(digest(source) == previous["source_sha256"], f"source changed: {source}")
        obj.parent.mkdir(exist_ok=True, parents=True)
        command = [binary / "cfcpp", "--json", "--target=" + LINUX, "-std=c++23",
                   *previous["flags"], "--resource-dir=lib/cfcpp",
                   "-Isrc", "-c", source.relative_to(work), "-o", obj]
        try:
            result = verdict("object", invoke(command, work, options), source, {}, work)
        except subprocess.TimeoutExpired:
            result = {"status": "ERROR", "phase": "object", "detail": "timeout"}
        except OSError as exc:
            result = {"status": "ERROR", "phase": "object", "detail": str(exc)}
        if result["status"] == "PASS":
            result = object_verdict(obj)
        if result["status"] == "PASS":
            fingerprint = digest(obj)
            result.update(object=previous["object"], object_sha256=fingerprint,
                          identical=fingerprint == previous["object_sha256"])
        yield {"suite": "bootstrap", "profile": f"stage{number}", "id": previous["id"],
               "standard": "c++23", "draft": DRAFTS[23], "target": LINUX,
               "flags": previous["flags"], "source_sha256": previous["source_sha256"], **result}
