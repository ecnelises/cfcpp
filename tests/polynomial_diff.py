#!/usr/bin/env python3
"""Check orthogonal polynomial recurrences against explicit Decimal sums."""
from decimal import Decimal, localcontext
import math
import random

from elementary_diff import arguments, bits, compare, number
from trig_diff import circular, pi

FIELDS = ("hermite", "laguerre", "assoc_laguerre", "legendre", "assoc_legendre", "sph_legendre")
FAC = tuple(math.factorial(i) for i in range(255))


def cases(seed, count):
    rng = random.Random(seed)
    for n in (0, 1, 2, 3, 4, 5, 10, 32, 63, 64, 100, 126, 127):
        for m in sorted({0, min(1, n), n//2, n}):
            for x in (0., 2.**-1074, 2.**-90, 0.25, 0.5, 1., -1., math.nextafter(1., 0.),
                      math.pi/2, -math.pi, 25., 350., 2.**181, 2.**510, 2.**1023):
                yield n, m, x
    for i in range(count):
        n = rng.randrange(128)
        m = rng.randrange(n + 1)
        x = rng.uniform(-1, 1)
        if i % 4 == 0:
            x = rng.uniform(-450, 450)
        elif i % 4 == 1:
            x = number(rng.randrange(1, 0x7ff0000000000000))
        yield n, m, x


def hermite(n, x):
    s = Decimal(0)
    for k in range(n//2 + 1):
        coeff = FAC[n] // (FAC[k] * FAC[n - 2*k])
        s = s * (4*x*x) + (-coeff if k % 2 else coeff)
    return s * (2*x) if n % 2 else s


def laguerre(n, m, x):
    s = Decimal(0)
    for k in range(n, -1, -1):
        # Multiply all coefficients by n! to make the sum integral.
        s = math.comb(n + m, n - k) * (FAC[n] // FAC[k]) - s * x
    return s / FAC[n]


def legendre(n, m, x, sine):
    s = Decimal(0)
    for k in range((n - m)//2 + 1):
        coeff = FAC[2*(n-k)] // (FAC[k] * FAC[n-k] * FAC[n-2*k-m])
        s = s * (x*x) + (-coeff if k % 2 else coeff)
    if (n-m) % 2:
        s *= x
    if m:
        s *= sine**m
    return s / (1 << n)


def reference(trial, circle, half):
    n, m, z = trial
    x = Decimal(z)
    t = x if abs(x) <= 1 else Decimal(1)
    u = (1 - t*t).sqrt()
    sine, cosine = circular(x, half)
    norm = Decimal((2*n+1)*FAC[n-m]) / (4*circle*FAC[n+m])
    sph = legendre(n, m, cosine, abs(sine)) * norm.sqrt()
    return tuple(bits(float(r)) for r in (
        hermite(n, x), laguerre(n, 0, abs(x)), laguerre(n, m, abs(x)),
        legendre(n, 0, t, u), legendre(n, m, t, u), -sph if m % 2 else sph))


def main():
    args = arguments(__doc__, max_ulp=1)
    trials = list(cases(args.seed, args.count))
    with localcontext() as ctx:
        ctx.prec = 465
        circle = pi()
        half = circle/2
        ctx.prec = 180
        expected = []
        for trial in trials:
            # At a rounding midpoint the cubic term can decide which
            # neighbor is closer even for a subnormal odd argument.
            ctx.prec = max(180, 90 - 2 * Decimal(trial[2]).adjusted())
            expected.append(reference(trial, circle, half))
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_POLYNOMIAL", signed_zero=False)


if __name__ == "__main__":
    raise SystemExit(main())
