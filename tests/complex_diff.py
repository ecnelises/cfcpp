#!/usr/bin/env python3
"""Compare complex arithmetic and principal values to a binary128 oracle."""
import math
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

from elementary_diff import SIGN, arguments, bits, number, ordinal

SOURCE = Path(__file__).with_name("complex-oracle.cpp")
FUNCTIONS = ("multiply", "divide", "sqrt", "log", "exp", "sin", "cos", "tan",
             "sinh", "cosh", "tanh", "asin", "acos", "atan", "asinh", "acosh", "atanh")
FIELDS = [name + suffix for name in FUNCTIONS for suffix in (".real", ".imag")]


def cases(seed, count):
    rng = random.Random(seed)

    def sample():
        return number(rng.randrange(1, 0x7ff0000000000000)) * rng.choice((-1, 1))

    scales = [0., -0., 2.**-1074, 2.**-1060, 2.**-1022, 2.**-548,
              2.**-505, 2.**-53, .25, .5,
              math.nextafter(1., 0.), 1., math.nextafter(1., 2.), math.pi/2,
              2., 20., 370., 709., 710., 2.**499, 2.**510,
              2.**1023, number(0x7fefffffffffffff)]
    for a in scales:
        for b in scales:
            for x, y in ((a, b), (-a, -b)):
                yield x, y, b or 1., a or 2.
    for k in range(1, 54):
        near = 1. - 2.**-k
        for offset in (2.**-1074, 2.**-1050, 2.**-1000, 2.**-506, 2.**-k):
            yield near, offset, near, -offset
            yield offset, near, near, offset
            yield 2. - near, -offset, near, offset
    for i in range(count):
        if i % 4 == 0:
            yield sample(), sample(), sample(), sample()
        elif i % 4 == 1:
            theta = rng.uniform(-math.pi, math.pi)
            yield math.cos(theta), math.sin(theta), sample(), sample()
        elif i % 4 == 2:
            yield rng.uniform(-745, 745), rng.uniform(-745, 745), sample(), sample()
        else:
            yield tuple(rng.uniform(-4, 4) for _ in range(4))


def probe(exe, data):
    lines = subprocess.check_output([exe], input=data, text=True, timeout=120)
    return [[int(v, 16) for v in line.split()] for line in lines.splitlines()]


def main():
    args = arguments(__doc__, reference=True, max_ulp=6)
    trials = list(cases(args.seed, args.count))
    data = "".join(" ".join(f"{bits(v):x}" for v in t) + "\n" for t in trials)
    failures = {}
    worst = dict.fromkeys(FUNCTIONS, 0)
    with TemporaryDirectory() as tmp:
        exe = Path(tmp) / "probe"
        subprocess.run([args.reference, "-std=c++23", "-O2", "-DCF_QUAD_REFERENCE",
                        SOURCE, "-lquadmath", "-o", exe], check=True, timeout=90)
        expected = probe(exe, data)
        for level in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++26", level, SOURCE, "-o", exe],
                           check=True, timeout=90)
            for trial, row, ref in zip(trials, probe(exe, data), expected, strict=True):
                for field, got, want in zip(FIELDS, row, ref, strict=True):
                    op = field.split(".")[0]
                    distance = abs(ordinal(got) - ordinal(want))
                    worst[op] = max(worst[op], distance)
                    limit = min(1, args.max_ulp) if op in ("multiply", "divide") else args.max_ulp
                    exact = not (want & (SIGN - 1)) or max(want & (SIGN - 1),
                                                             got & (SIGN - 1)) >= bits(math.inf)
                    if distance > limit or (exact and got != want):
                        failures[field] = failures.get(field, 0) + 1
                        if failures[field] <= 2:
                            print(level, field, trial, number(got), number(want), distance)
    print(f"seed={args.seed} cases={len(trials)} levels=2 max_ulp={worst} failures={failures}")
    return int(bool(failures))


if __name__ == "__main__":
    raise SystemExit(main())
