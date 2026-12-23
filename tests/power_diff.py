#!/usr/bin/env python3
"""Check real powers, cube roots and hyperbolic functions against Decimal."""
from decimal import Decimal, localcontext
import math
import random

from elementary_diff import arguments, bits, compare, number

FIELDS = ("pow", "cbrt", "sinh", "cosh", "tanh", "asinh", "acosh", "atanh")


def cases(seed, count):
    rng = random.Random(seed)
    angles = (0., -0., 2.0**-1074, -2.0**-1022, 2.0**-28, 0.125, 1., 20.,
              709.78, 710., 710.4758600739439, -710.48, math.nextafter(1., 0.))
    for x in (2., 3., 0.5, 1., math.nextafter(1., 2.), math.nextafter(1., 0.)):
        for i, y in enumerate((-1075., -1074., -1022., -3., -0.5, 0.125, 0.5,
                               3., 1023., 1024., 2.0**52, -2.0**53, 2.0**64)):
            yield x, y, angles[i]
    for x in (2.0**-1074, 2.0**-1022, 1., 3., 27., 2.0**1023, math.nextafter(math.inf, 0.)):
        for i, y in enumerate((-3., -2., -1., 0., 1., 2., 3.)):
            yield -x, y, angles[i]
    for i in range(count):
        x = number(rng.randrange(1, 0x7ff0000000000000))
        if i % 4 == 0:
            x = math.ldexp(rng.uniform(1, 2), rng.randint(-52, -2)) * rng.choice((-1, 1)) + 1.
        if i % 4 == 1:
            x, y = -x, float(rng.randint(-5, 5))
        else:
            y = rng.uniform(-748, 712) / math.log(x) if x != 1. else rng.uniform(-1, 1)
        z = rng.uniform(-1, 1)
        if i % 3 == 0:
            z *= 711
        elif i % 3 == 1:
            z = math.ldexp(z, rng.randint(-1074, 5))
        yield x, y, z


def reference(trial):
    x, y, z = trial
    a = Decimal(abs(x))
    b = Decimal(y)
    log = a.ln()
    if b * log >= 711:
        power = Decimal("Infinity")
    elif b * log < -746:
        power = Decimal(0)
    else:
        with localcontext() as ctx:
            # Resolve exact half-way subnormal results such as 2^(-1075).
            if b * log < -708 and b == int(b) and abs(b) < 2000:
                ctx.prec = 1200
            power = a ** b
    if x < 0 and int(b) % 2:
        power = power.copy_negate()
    cube = (log / 3).exp().copy_sign(Decimal(x))
    t = Decimal(abs(z))
    if t < Decimal("1e-30"):
        sinh = tanh = asinh = Decimal(z)
        cosh = Decimal(1)
    else:
        exp = t.exp()
        sinh = ((exp - 1 / exp) / 2).copy_sign(Decimal(z))
        cosh = (exp + 1 / exp) / 2
        tanh = sinh / cosh
        asinh = (t + (t*t + 1).sqrt()).ln().copy_sign(Decimal(z))
    u = Decimal(abs(x) if abs(x) >= 1 else abs(x) + 1)
    acosh = (u + (u*u - 1).sqrt()).ln()
    v = Decimal(z if abs(z) < 1 else z / (1 + abs(z)))
    atanh = v if abs(v) < Decimal("1e-30") else ((1 + v) / (1 - v)).ln() / 2
    return tuple(bits(float(value)) for value in
                 (power, cube, sinh, cosh, tanh, asinh, acosh, atanh))


def main():
    args = arguments(__doc__)
    trials = list(cases(args.seed, args.count))
    with localcontext() as ctx:
        ctx.prec = 90
        expected = [reference(t) for t in trials]
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_POWER")


if __name__ == "__main__":
    raise SystemExit(main())
