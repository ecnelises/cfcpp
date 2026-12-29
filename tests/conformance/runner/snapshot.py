"""Freeze tool, header and source bytes before issuing any test jobs."""
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from pathlib import Path
import hashlib
import os
import shutil

from .parallel import bounded_map
from .plan import BASE, require

TOOLS = ("cfcpp", "cfcpp-fe", "cfcpp-opt", "cfcpp-codegen", "cfcpp-vm", "cfcpp-check")
# These threads only copy or read files. All finish before starting any
# compiler processes. Avoid scheduling one future per file in the corpus.
IO_WORKERS = 4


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


def _file_digest(path):
    return digest(path) if path.is_file() else None


def _tree_entries(paths):
    if os.name == "nt" and len(paths) > IO_WORKERS:
        with ThreadPoolExecutor(max_workers=IO_WORKERS) as pool:
            yield from bounded_map(pool, _file_digest, paths, 2 * IO_WORKERS)
    else:
        yield from map(_file_digest, paths)


def tree_digest(root, *, file_hashes=None):
    # Keep the historical Path ordering even when reads finish out of
    # order. Only the caller updates the tree and the per-file index.
    paths = sorted(root.rglob("*"))
    tree = hashlib.sha256()
    for path, value in zip(paths, _tree_entries(paths), strict=True):
        if value is not None:
            tree.update(path.relative_to(root).as_posix().encode() + b"\0")
            tree.update(bytes.fromhex(value))
            if file_hashes is not None:
                file_hashes[path] = value
    return tree.hexdigest()


def _copy_directory(source, destination, pool):
    destination.mkdir(parents=True)
    directories, files = [], []
    with os.scandir(source) as entries:
        for entry in entries:
            (directories if entry.is_dir() else files).append(entry.name)

    def copy(name):
        shutil.copy(source / name, destination / name)

    for _ in bounded_map(pool, copy, files, 2 * IO_WORKERS):
        pass
    for name in directories:
        _copy_directory(source / name, destination / name, pool)
    shutil.copystat(source, destination)


def copy_inputs(source, destination):
    # copytree's default copy2 preserves old mtimes. A temporary-file
    # cleaner can then remove fresh inputs in the middle of a long run.
    # Keep the contents and permissions, giving each file a new timestamp.
    if os.name == "nt":
        with ThreadPoolExecutor(max_workers=IO_WORKERS) as pool:
            _copy_directory(source, destination, pool)
    else:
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
    # Compare metadata and the whole tree against one read of the private
    # files. verify_snapshot independently rereads every file after the run.
    hashes = {}
    cases_digest = tree_digest(frozen, file_hashes=hashes)
    for case in cases:
        require(hashes.get(files[case.path]) == case.sha256, f"source changed during setup: {case.id}")
        for name, expected in case.units:
            require(hashes.get(files[case.path].parent / name) == expected,
                    f"translation unit changed during setup: {case.id} / {name}")
    artifacts.update(cases=cases_digest, emulator_models=tree_digest(models),
                     clause_index=digest(base / "clauses.tsv"), known_gaps=digest(base / "gaps.toml"))
    return binary, [replace(case, path=files[case.path]) for case in cases], artifacts
