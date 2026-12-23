#!/usr/bin/env python3
"""Check Carlson duplication against direct binary128 quadrature."""
import math
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

from elementary_diff import arguments, compare, encode

FIELDS = ("K", "E", "Pi", "F(phi)", "E(phi)", "Pi(phi)")


def cases(seed, count):
    rng = random.Random(seed)
    one = math.nextafter(1., 0.)
    for k in (0., .5, -.75, .99, -one, one):
        for nu in (-1e300, -1.e6, -5., -1., 0., .5, .999, one):
            for phi in (0., 1.e-140, .1, 1.1, math.pi/2, math.nextafter(math.pi/2, 2),
                        -math.pi, 3*math.pi/2, 1.e10):
                yield k, nu, phi
    for k in (.5, one):
        for phi in (1.5707963291795528, 1.5707963277874588, 2.**52, 2.**53, 2.**54, 2.**512):
            yield k, 0.75, phi
    for i in range(count):
        k = rng.uniform(-1, 1)
        nu = rng.uniform(-4., 1.)
        phi = rng.uniform(-1.6, 1.6)
        if i % 3 == 1:
            phi = rng.uniform(-1000, 1000)
        elif i % 3 == 2:
            k = 1 - 2.**-rng.randrange(1, 54)
            nu = 1 - 2.**-rng.randrange(1, 54)
            phi = math.pi/2 + rng.uniform(-1.e-8, 1.e-8)
        yield k, nu, phi


def main():
    args = arguments(__doc__, reference=True, max_ulp=6)
    trials = list(cases(args.seed, args.count))
    with TemporaryDirectory() as tmp:
        probe = Path(tmp) / "integrate"
        src = Path(__file__).with_name("elliptic-oracle.cpp")
        subprocess.run([args.reference, "-std=c++23", "-O2", src, "-lquadmath",
                        "-o", probe], check=True, timeout=90)
        rows = subprocess.check_output([probe], input=encode(trials), text=True, timeout=240)
    expected = [[int(v, 16) for v in row.split()] for row in rows.splitlines()]
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_ELLIPTIC")


if __name__ == "__main__":
    raise SystemExit(main())
