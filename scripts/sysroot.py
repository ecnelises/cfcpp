#!/usr/bin/env python3
"""Stage a verified Debian glibc prefix without installing host packages."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import NamedTemporaryFile, TemporaryDirectory
from urllib.request import urlopen

# Debian trixie main/binary-amd64/Packages.xz, authenticated via InRelease
# dated 2026-11-21. Only libc, its development files, and kernel UAPI.
MIRROR = "https://deb.debian.org/debian/"
PACKAGES = {
    "aarch64-linux": [
        ("pool/main/c/cross-toolchain-base/libc6-arm64-cross_2.41-11cross1_all.deb",
         1168128, "82cd3a0c6754d36cb5a7acbd9fa64c38080a681608c41165736dc88438acfc71"),
        ("pool/main/c/cross-toolchain-base/libc6-dev-arm64-cross_2.41-11cross1_all.deb",
         1616752, "61e0b87dec4929abc9fb345ef324139498bf23ddbf0b10ca3a743b59c8ddf8bb"),
        ("pool/main/c/cross-toolchain-base/linux-libc-dev-arm64-cross_6.12.38-1cross1_all.deb",
         2445712, "fd77c13fedf057038732ef1c4fc06edd753d08092fd5f92c4629551f1f69870f"),
    ],
    "x86_64-linux": [
        ("pool/main/c/cross-toolchain-base/libc6-amd64-cross_2.41-11cross1_all.deb",
         1560032, "b0e7cce4eb4029b5f23a67c439f0e13b5b8418be949390fd22ebc67e30a659aa"),
        ("pool/main/c/cross-toolchain-base/libc6-dev-amd64-cross_2.41-11cross1_all.deb",
         1991624, "54ef8425cbc7c45888981e6ef23529df4d056688a6c71a415fcc95a404522b9f"),
        ("pool/main/c/cross-toolchain-base/linux-libc-dev-amd64-cross_6.12.38-1cross1_all.deb",
         2469744, "da463ddd3ee96b37c33f16da99c47b03b4e514888d3d853e73253ee73bd0d7d8"),
    ],
    "riscv64-linux": [
        ("pool/main/c/cross-toolchain-base/libc6-dev-riscv64-cross_2.41-11cross1_all.deb",
         3121272, "b76e06ca31dba05b94f0b648c4896c0e74bf6c50dc35a2fe4328fd7971dc802f"),
        ("pool/main/c/cross-toolchain-base/libc6-riscv64-cross_2.41-11cross1_all.deb",
         1170268, "d91109b719920cb503ec5146abd2cc4ba838da5bac4c8c84f698b86b779613eb"),
        ("pool/main/c/cross-toolchain-base/linux-libc-dev-riscv64-cross_6.12.38-1cross1_all.deb",
         2440048, "e8683a94aad15e044efdd862e6da7e417e80747a6636bd8d19011dc220b9e825"),
    ],
}

ID = "cfcpp.sysroot/1"
STAMP = ".cfcpp-sysroot.json"


def checked_archive(entry, cache, offline):
    name, size, expected = entry
    dest = cache / Path(name).name
    if not dest.exists():
        if offline:
            raise ValueError("archive missing from offline cache: " + dest.name)
        cache.mkdir(parents=True, exist_ok=True)
        with urlopen(MIRROR + name, timeout=60) as response:
            data = response.read(size + 1)
        if len(data) != size or hashlib.sha256(data).hexdigest() != expected:
            raise ValueError("download failed integrity check: " + name)
        with NamedTemporaryFile(dir=cache, delete=False) as temp:
            temp.write(data)
        Path(temp.name).replace(dest)
    if dest.stat().st_size != size or hashlib.sha256(dest.read_bytes()).hexdigest() != expected:
        raise ValueError("archive failed integrity check: " + dest.name)
    return dest


def tree_digest(root):
    # Include link targets by name. Never follow a link outside the staging area.
    digest = hashlib.sha256()
    for path in sorted(root.rglob("*")):
        if path == root / STAMP:
            continue
        if path.is_symlink():
            content = b"L" + os.fsencode(os.readlink(path))
        elif path.is_file():
            content = b"F" + hashlib.sha256(path.read_bytes()).digest()
        else:
            continue
        digest.update(os.fsencode(path.relative_to(root)) + b"\0" + content + b"\0")
    return digest.hexdigest()


def describe(target):
    return {"format": ID, "target": target,
            "archives": [{"url": MIRROR + name, "size": size, "sha256": digest}
                         for name, size, digest in PACKAGES[target]]}


def verify(target, root):
    saved = json.loads((root / STAMP).read_text())
    current = describe(target)
    current["tree_sha256"] = tree_digest(root)
    if current != saved:
        raise ValueError("root does not match recorded tree and package selection")
    return current


def stage(target, root, cache, offline):
    if root.exists() or root.is_symlink():
        raise ValueError("output already exists, use --verify or choose a new directory")
    root.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=root.parent, prefix=".cfstage-") as tmp:
        work = Path(tmp) / "root"
        for entry in PACKAGES[target]:
            archive = checked_archive(entry, cache, offline)
            subprocess.run(["dpkg-deb", "--extract", archive, work], check=True, timeout=120)
        prefix = work / "usr" / (target + "-gnu")
        for item in ("lib/libc.so.6", "lib/crt1.o", "include/stdio.h", "include/linux/types.h"):
            if not (prefix / item).is_file():
                raise ValueError("incomplete sysroot, missing " + item)
        metadata = describe(target)
        metadata["tree_sha256"] = tree_digest(work)
        (work / STAMP).write_text(json.dumps(metadata, indent=2) + "\n")
        work.rename(root)
    return metadata


def main():
    parser = argparse.ArgumentParser(description=__doc__, prog="cfcpp-sysroot")
    parser.add_argument("--target", choices=PACKAGES)
    parser.add_argument("-o", "--output", type=Path, help="new sysroot directory")
    parser.add_argument("--cache", type=Path, default=Path.home() / ".cache/cfcpp/archives")
    parser.add_argument("--offline", action="store_true", help="only read the archive cache")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--list", action="store_true", help="list supported targets and pins")
    action.add_argument("--verify", action="store_true", help="check previously staged files")
    args = parser.parse_args()
    if args.list:
        print(json.dumps([describe(t) for t in PACKAGES]))
        return
    if not args.target or not args.output:
        parser.error("--target and --output are required for staging and verification")
    root = args.output.absolute()
    data = (verify(args.target, root) if args.verify else
            stage(args.target, root, args.cache.absolute(), args.offline))
    print(json.dumps({**data, "sysroot": str(root), "qemu_prefix": str(
        root / "usr" / (args.target + "-gnu"))}))


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as ex:
        print(json.dumps({"format": ID, "error": str(ex)}), file=sys.stderr)
        sys.exit(1)
