#!/usr/bin/env python3
"""Compare lexical POSIX path operations with the host C++ library."""
from argparse import ArgumentParser
from itertools import product
from pathlib import Path
import random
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


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="g++")
    parser.add_argument("--count", type=int, default=4096)
    args = parser.parse_args()
    samples = list(pairs(args.count))
    data = "".join(f"{p}|{base}\n" for p, base in samples)
    source = Path(__file__).with_name("path-oracle.cpp")

    def run(compiler, opt, exe):
        subprocess.run([compiler, "-std=c++20", opt, source, "-o", exe], check=True, timeout=120)
        result = subprocess.run([exe], input=data, text=True, check=True, capture_output=True,
                                timeout=120)
        return result.stdout.splitlines()

    with TemporaryDirectory() as directory:
        exe = Path(directory) / "probe"
        expected = run(args.reference, "-O1", exe)
        for opt in ("-O0", "-O2"):
            got = run(args.compiler, opt, exe)
            for (p, base), actual, want in zip(samples, got, expected, strict=True):
                if actual != want:
                    raise SystemExit(f"{opt} path={p!r} base={base!r}\n"
                                     f"observed {actual}\nexpected {want}")
            print(f"{opt} checked {len(samples)} POSIX path pairs", flush=True)


if __name__ == "__main__":
    main()
