"""Freeze tool, header and source bytes before issuing any test jobs."""
from dataclasses import replace
from pathlib import Path
import hashlib
import shutil

from .plan import BASE, require

TOOLS = ("cfcpp", "cfcpp-fe", "cfcpp-opt", "cfcpp-codegen", "cfcpp-vm", "cfcpp-check")


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def tree_digest(root):
    tree = hashlib.sha256()
    for path in sorted(root.rglob("*")):
        if path.is_file():
            tree.update(path.relative_to(root).as_posix().encode() + b"\0")
            tree.update(bytes.fromhex(digest(path)))
    return tree.hexdigest()


def snapshot_tools(source, destination, base=BASE, driver=None):
    """Make every invocation in a batch use the same compiler and target library."""
    binary = destination / "bin"
    binary.mkdir()
    original = (driver or source / "cfcpp").resolve(strict=True)
    prefix = original.parent.parent
    resources = next((path for path in (prefix / "lib/cfcpp", prefix.parent / "lib",
                                        base.parents[1] / "lib")
                      if (path / "c++/include").is_dir()), None)
    require(resources is not None, "compiler resources unavailable")
    library = destination / "lib/cfcpp"
    shutil.copytree(resources, library)
    for name in TOOLS:
        path = original if name == "cfcpp" else source / name
        if name != "cfcpp" and path.resolve(strict=True) == original:
            (binary / name).symlink_to("cfcpp")
        else:
            shutil.copy2(path, binary / name)
    artifacts = {"tools": {name: digest(binary / name) for name in TOOLS},
                 "library": tree_digest(library)}
    return binary, artifacts


def snapshot(source, cases, destination, base=BASE):
    binary, artifacts = snapshot_tools(source, destination, base)
    models = destination / "models"
    models.mkdir()
    for name in ("emulate.py", "runtime_model.py", "stdio_model.py",
                 "filesystem_model.py", "thread_model.py"):
        shutil.copy2(base.parent / name, models / name)
    frozen = destination / "cases"
    shutil.copytree(base / "cases", frozen)
    files = {case.path: frozen / case.path.relative_to(base / "cases") for case in cases}
    helpers = {files[c.path].parent / name for c in cases for name, _ in c.units}
    hashes = {file: digest(file) for file in set(files.values()) | helpers}
    for case in cases:
        require(hashes[files[case.path]] == case.sha256, f"source changed during setup: {case.id}")
        for name, expected in case.units:
            require(hashes[files[case.path].parent / name] == expected,
                    f"translation unit changed during setup: {case.id} / {name}")
    artifacts.update(cases=tree_digest(frozen), emulator_models=tree_digest(models),
                     clause_index=digest(base / "clauses.tsv"), known_gaps=digest(base / "gaps.toml"))
    return binary, [replace(case, path=files[case.path]) for case in cases], artifacts
