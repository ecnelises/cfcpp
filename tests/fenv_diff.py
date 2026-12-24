#!/usr/bin/env python3
"""Check directed rounding and status flags against a native C++ implementation."""
from argparse import ArgumentParser
from pathlib import Path
import subprocess
import struct
from tempfile import TemporaryDirectory

from math_diff import cases

SOURCE = Path(__file__).with_name("fenv-oracle.cpp")
MODES = ("nearest", "downward", "upward", "towardzero")
FIELDS = ("add", "sub", "mul", "div", "sqrt", "narrow", "nearbyint", "rint", "scalbn", "fma")


def run(compiler, flags, directory, data, output):
    exe = directory / "probe"
    subprocess.run([compiler, "-std=c++23", *flags, SOURCE, "-o", exe],
                   check=True, timeout=120)
    with output.open("w") as result:
        subprocess.run([exe], input=data, text=True, stdout=result,
                       check=True, timeout=180)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="g++")
    parser.add_argument("--seed", type=int, default=5237)
    parser.add_argument("--count", type=int, default=2048)
    args = parser.parse_args()
    if args.count < 0:
        parser.error("negative sample count")
    samples = list(cases(args.seed, args.count))
    # Products on either side of the full-precision and subnormal
    # halfway points exercise tininess detection at the normal boundary.
    for width, unit, fmt in ((32, 1 << 23, "f"), (64, 1 << 52, "d")):
        sign = 1 << (width - 1)
        for i in range(1, 9):
            fraction = int.from_bytes(struct.pack("<" + fmt, i / 8), "little")
            samples.extend(((width, sign | 1, fraction, unit, -1),
                            (width, 1, fraction, sign | unit, -1)))
    data = "".join(f"{w} {x:x} {y:x} {z:x} {k}\n" for w, x, y, z, k in samples)
    errors = 0
    with TemporaryDirectory() as tmp:
        root = Path(tmp)
        expected, actual = root / "expected", root / "actual"
        run(args.reference, ["-O0", "-frounding-math", "-ffp-contract=off", "-fno-builtin"],
            root, data, expected)
        for opt in ("-O0", "-O2"):
            run(args.compiler, [opt], root, data, actual)
            with expected.open() as reference, actual.open() as observed:
                trials = ((sample, mode) for sample in samples for mode in MODES)
                for (sample, mode), want, got in zip(trials, reference, observed, strict=True):
                    if got == want:
                        continue
                    for func, lhs, rhs in zip(FIELDS, got.split(), want.split(), strict=True):
                        if lhs != rhs:
                            if errors < 16:
                                w, x, y, z, shift = sample
                                print(f"{opt} binary{w} {x:#x} {y:#x} {z:#x} {shift} "
                                      f"{mode} {func} result/flags {lhs} vs {rhs}")
                            errors += 1
    print(f"seed={args.seed} triples={len(samples)} modes={len(MODES)} "
          f"fields={len(FIELDS)} levels=2 differences={errors}")
    return int(errors != 0)


if __name__ == "__main__":
    raise SystemExit(main())
