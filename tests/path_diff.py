#!/usr/bin/env python3
"""Compare lexical path operations with the host C++ library."""
from argparse import ArgumentParser
from itertools import product
from pathlib import Path
import os
import random
import re
import subprocess
from tempfile import TemporaryDirectory


def pairs(count):
    pieces = ("", ".", "..", "a", "b", "file.txt", ".git", "a.", ".a.b", "...")
    bases = ("", ".", "..", "/", "a", "a/b/", "../a", "/a/b/c")
    for length in range(1, 4):
        for parts in product(pieces, repeat=length):
            for base in bases:
                yield "/".join(parts), base
    rng = random.Random(170350)
    for _ in range(count):
        def sample():
            return rng.choice(("", "/", "//")) + rng.choice(("/", "//")).join(
                rng.choices(pieces, k=rng.randrange(1, 12))
            )
        yield sample(), sample()


def windows_pairs(count):
    # Include the systematic POSIX corpus with Windows parsing rules.
    yield from pairs(0)
    pieces = ("", ".", "..", "a", "b", "file.txt", ".git", "a.", ".a.b", "...",
              "树", "📂", "alpha.beta")
    bases = ("", ".", "..", "/", "a", "a/b/", "../a", "/a/b/c", "c:", "c:/",
             "C:\\", "c:sub", "\\\\server\\share\\")
    roots = ("", "/", "\\", "//", "//box", "\\\\host", "\\\\host\\share\\",
             "C:", "c:", "C:/", "c:\\", "D:\\", "\\\\?\\C:\\", "\\\\.\\pipe\\")
    names = pieces + ("data.txt:stream", "file:stream.txt", "file.txt:foo.log",
                      "file:ads", "..:a", ":stream", "a/.", "a/..", "..\\tree",
                      "a\\b\\", "a/b////", "c:a", "c:\\a", "c:/a", "C:/b",
                      "///x", "a//b", "\\", "/", "\\??\\C:\\", "\\\\.", "//host",
                      "\\\\?\\", "\\\\?\\UNC\\s\\")
    for root, name, base in product(roots, names, bases):
        yield root + name, base
    # A bare NT prefix can end with one separator. A further slash
    # prevents the first component from being a device root name.
    for prefix in ("\\??\\", "/??/", "\\\\?\\", "\\\\.\\"):
        for suffix, base in product(("", "\\", "//", "C:\\dir", "\\C:\\dir", "\\.."),
                                    ("", ".", "C:\\dir", prefix, prefix + "C:\\other")):
            yield prefix + suffix, base
    rng = random.Random(9808)

    def sample():
        sep = rng.choice(("/", "\\", "\\\\", "//"))
        return rng.choice(roots) + sep.join(rng.choices(pieces, k=rng.randrange(1, 7)))

    for _ in range(count):
        yield sample(), sample()


def generic_windows(p):
    # cfcpp collapses separator runs in the generic string. Preserve
    # the two initial separators of a network or device root name.
    s = p.replace("\\", "/")
    start = 2 if len(s) > 2 and s.startswith("//") and s[2] != "/" else 0
    return s[:start] + re.sub("/+", "/", s[start:])


def main():
    parser = ArgumentParser(description=__doc__)
    windows = os.name == "nt"
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="cl" if windows else "g++")
    parser.add_argument("--count", type=int, default=4096)
    args = parser.parse_args()
    if args.count < 0:
        parser.error("--count must be nonnegative")
    samples = list(windows_pairs(args.count) if windows else pairs(args.count))
    data = "".join(f"{p}|{base}\n" for p, base in samples).encode("utf-8")
    source = Path(__file__).resolve().with_name("path-oracle.cpp")

    def run(command, exe):
        subprocess.run(command, check=True, timeout=120)
        result = subprocess.run([exe], input=data, check=True, capture_output=True, timeout=120)
        return result.stdout.decode("utf-8").splitlines()

    targets = ("x86_64-windows-gnu", "x86_64-windows-msvc") if windows else (None,)
    with TemporaryDirectory() as directory:
        exe = Path(directory) / ("probe.exe" if windows else "probe")
        if windows and Path(args.reference).stem.lower() in ("cl", "clang-cl"):
            reference = [args.reference, "/nologo", "/std:c++20", "/EHsc", "/utf-8",
                         "/O1", "/MD", "/permissive-", source, f"/Fo{exe.with_suffix('.obj')}",
                         f"/Fe{exe}"]
        else:
            reference = [args.reference, "-std=c++20", "-O1", source, "-o", exe]
        expected = run(reference, exe)
        for target, opt in product(targets, ("-O0", "-O2")):
            flags = [f"--target={target}"] if target else []
            got = run([args.compiler, "-std=c++20", *flags, opt, source, "-o", exe], exe)
            different = 0
            label = f"{target or 'POSIX'} {opt}"
            for (p, base), actual, want in zip(samples, got, expected, strict=True):
                if windows:
                    actual, generic = actual.split("\t")
                    want, reference_generic = want.split("\t")
                    goal = generic_windows(p)
                    if generic != goal:
                        raise SystemExit(f"{label} path={p!r} generic={generic!r} expected={goal!r}")
                    if reference_generic not in (goal, p.replace("\\", "/")):
                        raise SystemExit(f"{label} path={p!r} unexpected reference generic="
                                         f"{reference_generic!r}")
                    different += generic != reference_generic
                if actual != want:
                    raise SystemExit(f"{label} path={p!r} base={base!r}\n"
                                     f"observed {actual}\nexpected {want}")
            note = f", {different} generic spellings differ from reference" if windows else ""
            print(f"{label} checked {len(samples)} path pairs{note}", flush=True)


if __name__ == "__main__":
    main()
