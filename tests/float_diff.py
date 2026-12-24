#!/usr/bin/env python3
"""Reproducible native differential checks. Differences need manual review."""
import argparse
from pathlib import Path
import random
import subprocess
import tempfile

SOURCE = Path(__file__).with_name("fp-oracle.cpp")
FIELDS = ("{}", "{:#}", "{:g}", "{:#.3g}", "{:a}", "{:.1a}", "{:.0f}", "{:.9e}",
          "{:.17G}", "{:+025.5f}")


def samples(seed, count):
    rng = random.Random(seed)
    for width, fraction, bias in ((32, 23, 127), (64, 52, 1023)):
        top = (2 * bias + 1) << fraction
        # Normal/binade boundaries, subnormals, signed zero, and extrema.
        values = {0, 1, 2, 3, 5, 7, top - 1}
        for exponent in (1, 2, bias - 14, bias - 1, bias, bias + 1, bias + 10,
                         bias + fraction, 2 * bias - 1, 2 * bias):
            for delta in (-2, -1, 0, 1, 2, 1 << (fraction - 1)):
                values.add((exponent << fraction) + delta)
        for bits in sorted(values):
            yield width, bits
            yield width, (1 << (width - 1)) | bits
        for i in range(count):
            magnitude = rng.randrange((1 << fraction) if i % 8 == 0 else top)
            yield width, magnitude | rng.getrandbits(1) << (width - 1)


def observe(compiler, level, data, destination, extended=False):
    flags = ["-DCFCPP_EXTENDED"] if extended else []
    subprocess.run([compiler, "-std=c++23", level, *flags, SOURCE, "-o", destination],
                   timeout=90, check=True)
    return subprocess.run([destination], input=data, text=True, stdout=subprocess.PIPE,
                          timeout=180, check=True).stdout.splitlines()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="g++")
    parser.add_argument("--seed", type=int, default=314159)
    parser.add_argument("--count", type=int, default=2048)
    parser.add_argument("--extended", action="store_true", help="compare <stdfloat> with standard types")
    args = parser.parse_args()
    trials = list(samples(args.seed, args.count))
    data = "".join(f"{width} {bits:x}\n" for width, bits in trials)
    failures = 0
    with tempfile.TemporaryDirectory() as work:
        exe = Path(work) / "probe"
        ref = observe(args.reference, "-O2", data, exe)
        for level in ("-O0", "-O2"):
            actual = observe(args.compiler, level, data, exe, args.extended)
            for pattern, got, expected in zip(trials, actual, ref, strict=True):
                width, bits = pattern
                for field, lhs, rhs in zip(FIELDS, got.split("|"), expected.split("|"), strict=True):
                    if lhs != rhs:
                        if failures < 12:
                            print(f"{level} binary{width} {bits:#x} {field}: {lhs} vs {rhs}")
                        failures += 1
    print(f"seed={args.seed} patterns={len(trials)} fields={len(FIELDS)} levels=2 "
          f"differences={failures}")
    return int(failures != 0)


if __name__ == "__main__":
    raise SystemExit(main())
