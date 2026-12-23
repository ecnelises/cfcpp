#!/usr/bin/env python3
"""Compare binary32 and binary64 math results, including the sign of zero."""
from argparse import ArgumentParser
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

from float_diff import samples

SOURCE = Path(__file__).with_name("math-oracle.cpp")
FIELDS = ("sqrt", "floor", "ceil", "round", "trunc", "nextafter", "copysign",
          "scalbn", "fmod", "remainder", "remquo", "quotient", "modf",
          "integral", "frexp", "exponent", "nearbyint", "rint", "fma", "residual")


def cases(seed, count):
    rng = random.Random(seed)
    patterns = list(samples(seed, count))
    for width, bias, precision in ((32, 127, 24), (64, 1023, 53)):
        values = [bits for w, bits in patterns if w == width]
        partners = rng.sample(values, len(values))
        addends = rng.sample(values, len(values))
        for index, (a, b, c) in enumerate(zip(values, partners, addends)):
            exp = ((a >> (precision - 1)) & (bias * 2 + 1)) - bias
            shifts = (-1, 1, -exp - bias, -exp - bias - precision + 1,
                      bias - exp + 1, rng.randint(-2 * bias, 2 * bias))
            yield width, a, b, c, shifts[index % len(shifts)]


def observe(compiler, level, path, data):
    subprocess.run([compiler, "-std=c++23", level, SOURCE, "-o", path],
                   timeout=90, check=True)
    return subprocess.check_output([path], input=data, text=True, timeout=180).splitlines()


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--reference", default="g++")
    parser.add_argument("--seed", type=int, default=5050)
    parser.add_argument("--count", type=int, default=4096)
    args = parser.parse_args()
    if args.count < 0:
        parser.error("negative sample count")
    trials = list(cases(args.seed, args.count))
    data = "".join(f"{w} {a:x} {b:x} {c:x} {shift}\n" for w, a, b, c, shift in trials)
    failures = 0
    with TemporaryDirectory() as tmp:
        path = Path(tmp) / "math"
        reference = observe(args.reference, "-O2", path, data)
        for level in ("-O0", "-O2"):
            result = observe(args.compiler, level, path, data)
            for case, row, expected in zip(trials, result, reference, strict=True):
                for field, lhs, rhs in zip(FIELDS, row.split(), expected.split(), strict=True):
                    if lhs != rhs:
                        if failures < 12:
                            w, a, b, c, shift = case
                            print(f"{level} binary{w} {a:#x} {b:#x} {c:#x} {shift} {field}: {lhs} vs {rhs}")
                        failures += 1
    print(f"seed={args.seed} triples={len(trials)} fields={len(FIELDS)} "
          f"levels=2 differences={failures}")
    return int(failures != 0)


if __name__ == "__main__":
    raise SystemExit(main())
