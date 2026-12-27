"""Freeze tool, header and source bytes before issuing any test jobs."""
from dataclasses import replace
from pathlib import Path
import hashlib
import os
import shutil

from .plan import BASE, require

TOOLS = ("cfcpp", "cfcpp-fe", "cfcpp-opt", "cfcpp-codegen", "cfcpp-vm", "cfcpp-check")


def tool_name(name):
    return name + ".exe" if os.name == "nt" else name


def alias_tool(driver, alias):
    """Expose a sibling tool without requiring Windows symlink privileges."""
    if os.name == "nt":
        shutil.copy(driver, alias)
    else:
        alias.symlink_to(driver.name)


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


def copy_inputs(source, destination):
    # copytree's default copy2 preserves old mtimes. A temporary-file
    # cleaner can then remove fresh inputs in the middle of a long run.
    # Keep the contents and permissions, giving each file a new timestamp.
    shutil.copytree(source, destination, copy_function=shutil.copy)


def verify_snapshot(root, artifacts):
    """Reject results if the private copy changed after the jobs started."""
    for name, expected in artifacts["tools"].items():
        require(digest(root / "bin" / tool_name(name)) == expected, f"snapshot tool changed: {name}")
    for key, directory in (("library", "lib/cfcpp"), ("cases", "cases"),
                           ("windows_imports", "bin/cfcpp-imports"),
                           ("emulator_models", "models")):
        if key in artifacts:
            require(tree_digest(root / directory) == artifacts[key],
                    f"snapshot inputs changed: {directory}")


def snapshot_tools(source, destination, base=BASE, driver=None):
    """Make every invocation in a batch use the same compiler and target library."""
    binary = destination / "bin"
    binary.mkdir()
    original = (driver or source / tool_name("cfcpp")).resolve(strict=True)
    prefix = original.parent.parent
    resources = next((path for path in (prefix / "lib/cfcpp", prefix.parent / "lib",
                                        base.parents[1] / "lib")
                      if (path / "c++/include").is_dir()), None)
    require(resources is not None, "compiler resources unavailable")
    library = destination / "lib/cfcpp"
    copy_inputs(resources, library)
    for name in TOOLS:
        path = original if name == "cfcpp" else source / tool_name(name)
        if name != "cfcpp" and path.resolve(strict=True) == original:
            alias_tool(binary / tool_name("cfcpp"), binary / tool_name(name))
        else:
            shutil.copy(path, binary / tool_name(name))
    artifacts = {"tools": {name: digest(binary / tool_name(name)) for name in TOOLS},
                 "library": tree_digest(library)}
    # The Windows driver checks each cached library against its adjacent
    # definition before use. Preserve both, including the stale-cache fallback.
    imports = original.parent / "cfcpp-imports"
    if imports.is_dir():
        frozen = binary / imports.name
        copy_inputs(imports, frozen)
        artifacts["windows_imports"] = tree_digest(frozen)
    return binary, artifacts


def snapshot(source, cases, destination, base=BASE):
    binary, artifacts = snapshot_tools(source, destination, base)
    models = destination / "models"
    models.mkdir()
    for name in ("emulate.py", "runtime_model.py", "stdio_model.py",
                 "filesystem_model.py", "thread_model.py"):
        shutil.copy(base.parent / name, models / name)
    frozen = destination / "cases"
    copy_inputs(base / "cases", frozen)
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
