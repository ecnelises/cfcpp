#!/usr/bin/env python3
"""Check gamma and error functions against a binary128 host reference."""
import math
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

from elementary_diff import SOURCE, arguments, compare, encode, number

FIELDS = ("erf", "erfc", "tgamma", "lgamma", "lgamma-wide")


def cases(seed, count):
    rng = random.Random(seed)
    for x in (-0., 0., 2.0**-1074, 2.0**-28, 0.5, 1., 1.5, 2., 4., 6., 8.,
              12., 26., 26.6, 27.2, 27.3, 28., 100.):
        for v in (math.nextafter(x, -math.inf), x, math.nextafter(x, math.inf)):
            yield v, v + 0.5, math.ldexp(1., int(x)*10)
            yield -v, v, v
    for k in range(-190, 175):
        for sign in (-1, 1):
            y = math.nextafter(float(k), sign*math.inf)
            yield k/7, y, y
    for u in (-2.4570247382208006, -2.7476826467274127, -3.14358088834998,
              -3.955294284858598, -4.039361839740536, -4.991544640560048,
              1., 2., 171.6243769563027):
        for v in (u, math.nextafter(u, -math.inf), math.nextafter(u, math.inf)):
            yield v, v, v
    for i in range(count):
        x = rng.uniform(-1.5, 1.5) if i % 3 == 0 else rng.uniform(-6., 27.3)
        y = rng.uniform(-12, 12) if i % 2 else rng.uniform(-185, 172)
        z = number(rng.randrange(1, 0x7ff0000000000000))
        if i % 7 == 0:
            y = rng.choice((-z, z)) if z < 1 else z
        yield x, y, z


def main():
    args = arguments(__doc__, reference=True)
    trials = list(cases(args.seed, args.count))
    with TemporaryDirectory() as tmp:
        probe = Path(tmp) / "quad"
        subprocess.run([args.reference, "-std=c++23", "-O2", "-DCF_QUAD_REFERENCE",
                        SOURCE, "-lquadmath", "-o", probe], check=True, timeout=90)
        lines = subprocess.check_output([probe], input=encode(trials), text=True, timeout=90)
    expected = [[int(x, 16) for x in row.split()] for row in lines.splitlines()]
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_GAMMA")


if __name__ == "__main__":
    raise SystemExit(main())
