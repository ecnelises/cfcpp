#!/usr/bin/env python3
"""Build a set of C++ source units in import order and reuse unchanged objects."""

import argparse
import hashlib
import json
import os
import subprocess
import sys
import tempfile
import time
from graphlib import CycleError, TopologicalSorter
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
FORMAT = "cfcpp.module-build/1"


class BuildError(Exception):
    pass


def publish(src, dest):
    # A previous executable or a freshly linked file can still have
    # an open Windows handle without delete sharing. Keep the old
    # file until atomic replacement succeeds. Bound the wait even if
    # access was permanently denied.
    for delay in (0.01, 0.02, 0.04, 0.08, 0.16, 0.32):
        try:
            return os.replace(src, dest)
        except OSError as error:
            if getattr(error, "winerror", None) not in (5, 32, 33):
                raise
            time.sleep(delay)
    os.replace(src, dest)


def digest(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def fingerprint(value):
    encoded = json.dumps(value, sort_keys=True, separators=(",", ":")).encode()
    return hashlib.sha256(encoded).hexdigest()


def standard_headers(directory):
    # The compiler synthesizes the standard modules from the draft manifest.
    # Their private transitive includes are outside this unit's preprocessor.
    root = Path(directory)
    files = [root / "drafts.json"]
    for name in ("c++/include", "runtime/include"):
        files.extend(sorted(p for p in (root / name).rglob("*") if p.is_file()))
    return fingerprint([(str(p.relative_to(root)), digest(p)) for p in files])


def dependencies(rule):
    return [d["logical-name"] for d in rule.get("requires", []) if "lookup-method" not in d]


def schedule(rules, external):
    providers = {}
    for source, rule in rules.items():
        for item in rule.get("provides", []):
            name = item["logical-name"]
            if name in providers or name in external:
                raise BuildError(f"duplicate provider for {name}")
            providers[name] = source
    graph = TopologicalSorter()
    for source, rule in rules.items():
        for name in dependencies(rule):
            if name not in providers and name not in external and name not in ("std", "std.compat"):
                raise BuildError(f"{source} imports {name} without a provider")
        graph.add(source, *(providers[n] for n in dependencies(rule) if n in providers))
    try:
        return list(graph.static_order())
    except CycleError as error:
        raise BuildError("cyclic module imports through " + " -> ".join(error.args[1])) from error


def read_state(path):
    if path.is_file():
        try:
            data = json.loads(path.read_text())
            if (isinstance(data, dict) and data.get("format") == FORMAT and
                    isinstance(data.get("units"), dict)):
                return data["units"]
        except ValueError:
            pass
    return {}


def changed(previous, inputs, artifacts):
    if not isinstance(previous, dict) or not isinstance(previous.get("inputs"), dict):
        return ["new"]
    reasons = [k for k, v in inputs.items() if previous["inputs"].get(k) != v]
    if reasons:
        return reasons
    saved = previous.get("artifacts")
    if not isinstance(saved, dict):
        return ["untracked"]
    return [k for k, p in artifacts.items() if not p.is_file() or digest(p) != saved.get(k)]


class Build:
    def __init__(self, options):
        self.options = options
        self.compiler = (options.bin / ("cfcpp.exe" if os.name == "nt" else "cfcpp")).resolve(strict=True)
        self.directory = options.build_dir.resolve()
        self.sources = [p.as_posix() for p in options.sources]
        if len({p.resolve() for p in options.sources}) != len(self.sources):
            raise BuildError("a source file was given more than once")
        self.flags = ["-std=" + options.std, "-O" + options.O, *options.cppflags]
        for key in ("target", "sysroot", "resource_dir"):
            value = getattr(options, key)
            if value:
                self.flags.append("--" + key.replace("_", "-") + "=" + value)
        self.flags.extend("--proposal=" + p for p in options.proposal)
        self.flags.extend("--resolution=" + r for r in options.resolution)
        self.external = {}
        for entry in options.module_file:
            name, sep, path = entry.partition("=")
            if not sep or not path or not name or name in self.external:
                raise BuildError(f"expected a unique --module-file NAME=PATH, got {entry!r}")
            self.external[name] = Path(path).resolve(strict=True)
        # Keep date and time macros consistent between scanning and compilation.
        self.env = os.environ.copy()
        self.env.setdefault("SOURCE_DATE_EPOCH", str(int(time.time())))

    def run(self, *args, capture=False):
        command = [self.compiler, *self.flags, *args]
        return subprocess.run(command, check=True, env=self.env,
                              stdout=subprocess.PIPE if capture else sys.stderr).stdout

    def scan(self):
        data = json.loads(self.run("--scan-deps", "--format=full", *self.sources, capture=True))
        if data.get("format") != "cfcpp.deps/1":
            raise BuildError("unsupported dependency scan")
        rules = {r["source"]: r for r in data["rules"]}
        if list(rules) != self.sources:
            raise BuildError("the dependency scan did not return all source units in order")
        provided = {d["logical-name"] for rule in rules.values() for d in rule.get("provides", [])}
        unknown = set(self.options.semantic_module) - provided
        if unknown:
            raise BuildError("no source provider for --semantic-module " + min(unknown))
        available = provided.union(self.external)
        compiler = digest(self.compiler)
        flags = fingerprint([str(Path.cwd()), self.flags, str(self.compiler)])
        external = {name: digest(path) for name, path in self.external.items()}
        files, inputs, library = {}, {}, None
        for source, rule in rules.items():
            if "queries" not in rule or "header-units" not in rule:
                raise BuildError("rebuild cfcpp to scan conditional inputs and header units")
            for file in rule["files"]:
                if file not in files:
                    files[file] = digest(file)
            inputs[source] = dict(compiler=compiler, options=flags, scan=fingerprint(rule),
                                  files=fingerprint([(f, files[f]) for f in rule["files"]]))
            if any(n not in available and n in ("std", "std.compat") for n in dependencies(rule)):
                if library is None:
                    library = standard_headers(data["resource-dir"])
                inputs[source]["library"] = library
        return rules, inputs, external

    def build(self, staging, link_output=None):
        state = self.directory / "units.json"
        previous = read_state(state)
        snapshot = self.scan()
        rules, base, external = snapshot
        order = schedule(rules, self.external)
        interfaces = {n: (path, external[n]) for n, path in self.external.items()}
        entries, reports, objects, indexes, pending = {}, [], {}, {}, []
        protected = {Path(f).resolve() for rule in rules.values() for f in rule["files"]}
        protected.update([self.compiler, *self.external.values()])
        if self.options.output:
            destination = self.options.output.resolve()
            if destination in protected:
                raise BuildError("executable would overwrite a build input")
            protected.add(destination)
        if state.resolve() in protected:
            raise BuildError("the build manifest would overwrite an input or output")
        for source in order:
            rule = rules[source]
            supplied = rule.get("provides", [])
            if len(supplied) > 1:
                raise BuildError(f"multiple modules in {source}")
            name = supplied[0]["logical-name"] if supplied else None
            unit = Path(source).stem[:72] + "-" + fingerprint(source)[:16]
            suffix = Path(rule["primary-output"]).suffix
            final = {"object": self.directory / (unit + suffix),
                     "definitions": self.directory / (unit + ".cfodr")}
            if name:
                final["interface"] = self.directory / (unit + ".cfmi")
            if any(p.resolve() in protected for p in final.values()):
                raise BuildError(f"artifact for {source} would overwrite another file")
            imports = {n: interfaces[n] for n in dependencies(rule) if n in interfaces}
            inputs = dict(base[source], imports={n: value[1] for n, value in imports.items()})
            if name:
                selected = name in self.options.semantic_module
                inputs["image"] = "--module-semantic-only" if selected else "--module-import-only"
            reasons = changed(previous.get(source), inputs, final)
            outputs = final
            if reasons:
                outputs = {k: staging / p.name for k, p in final.items()}
                flags = [f"--module-file={n}={p}" for n, (p, _) in imports.items()]
                if name:
                    flags.extend(["--module-output", outputs["interface"], inputs["image"]])
                self.run(*flags, "--odr-output", outputs["definitions"],
                         "-c", source, "-o", outputs["object"])
                pending.extend((outputs[k], path) for k, path in final.items())
            hashes = {k: digest(p) for k, p in outputs.items()}
            objects[source] = outputs["object"]
            indexes[source] = outputs["definitions"]
            if name:
                interfaces[name] = outputs["interface"], hashes["interface"]
            entries[source] = dict(inputs=inputs, artifacts=hashes)
            reports.append(dict(source=source, module=name, action="built" if reasons else "reused",
                                reasons=reasons, **{k: str(p) for k, p in final.items()}))

        # Compare the staged definitions with all reused units before
        # publication. A requested native link checks them in the same job.
        evidence = [indexes[s] for s in self.sources]
        if link_output:
            self.run(*(objects[s] for s in self.sources), *evidence, "-o", link_output)
        else:
            self.run("-fsyntax-only", *evidence)
        if (pending or link_output) and self.scan() != snapshot:
            raise BuildError("inputs changed during the build, discarding staged artifacts")
        if pending or previous != entries:
            manifest = staging / state.name
            manifest.write_text(json.dumps(dict(format=FORMAT, units=entries), indent=2) + "\n")
            for src, dest in pending:
                publish(src, dest)
            publish(manifest, state)
        if link_output:
            publish(link_output, self.options.output)
        return dict(format=FORMAT, units=reports, built=sum(r["action"] == "built" for r in reports),
                    reused=sum(r["action"] == "reused" for r in reports),
                    output=str(self.options.output) if link_output else None)

    def execute(self):
        self.directory.mkdir(exist_ok=True, parents=True)
        # Serialize publishers that share this directory. Both locks are
        # released on close, including when a compiler command fails.
        lockfile = self.directory / ".lock"
        output = self.options.output
        if output is not None:
            if output.resolve() == lockfile.resolve():
                raise BuildError("executable would overwrite the build lock")
            if output.exists() and not output.is_file():
                raise BuildError("expected an executable file path")
        with lockfile.open("ab") as lock, tempfile.TemporaryDirectory(dir=self.directory) as tmp:
            if os.name == "posix":
                import fcntl
                fcntl.flock(lock, fcntl.LOCK_EX)
            elif os.name == "nt":
                import msvcrt
                lock.seek(0)
                msvcrt.locking(lock.fileno(), msvcrt.LK_LOCK, 1)
            if output is None:
                return self.build(Path(tmp))
            output.parent.mkdir(exist_ok=True, parents=True)
            with tempfile.TemporaryDirectory(dir=output.parent) as link:
                return self.build(Path(tmp), Path(link) / output.name)


class PreprocessingFlag(argparse.Action):
    def __call__(self, parser, namespace, values, option_string=None):
        namespace.cppflags.append(option_string + values)


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument("--bin", type=Path, default=ROOT / "build/bin", help="directory containing cfcpp")
    parser.add_argument("--build-dir", type=Path, default=Path("build/modules"))
    parser.add_argument("-o", "--output", type=Path, help="also link these objects into an executable")
    parser.add_argument("-std", "--std", default="c++23")
    parser.add_argument("-O", default="0", choices=("0", "1", "2", "3"))
    parser.add_argument("--target")
    parser.add_argument("--sysroot")
    parser.add_argument("--resource-dir")
    parser.add_argument("--proposal", action="append", default=[])
    parser.add_argument("--resolution", action="append", default=[])
    parser.add_argument("--module-file", action="append", default=[], metavar="NAME=PATH",
                        help="prebuilt provider for a required module")
    parser.add_argument("--semantic-module", action="append", default=[], metavar="NAME",
                        help="emit a declaration-only interface for this local module (repeatable)")
    parser.set_defaults(cppflags=[])
    for flag, name in (("-I", "DIRECTORY"), ("-D", "DEFINITION"), ("-U", "NAME")):
        parser.add_argument(flag, action=PreprocessingFlag, metavar=name)
    parser.add_argument("--json", action="store_true")
    parser.add_argument("sources", type=Path, nargs="+")
    options = parser.parse_args()
    try:
        result = Build(options).execute()
    except subprocess.CalledProcessError as error:
        return error.returncode if error.returncode > 0 else 1
    except (OSError, BuildError, ValueError) as error:
        print(f"build_modules.py: {error}", file=sys.stderr)
        return 1
    if options.json:
        print(json.dumps(result, indent=2))
    else:
        for unit in result["units"]:
            reason = " (" + ", ".join(unit["reasons"]) + ")" if unit["reasons"] else ""
            print(unit["action"], unit["source"] + reason)
        if result["output"]:
            print("linked", result["output"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
