#!/usr/bin/env python3
"""Check full-range trigonometric reduction and the inverse functions with Decimal."""
from decimal import Decimal, localcontext
import math
from pathlib import Path
import random
import re

from elementary_diff import arguments, bits, compare, number

FIELDS = ("sin", "cos", "tan", "atan", "atan2", "asin", "acos")
TABLE = Path(__file__).resolve().parents[1] / "lib/c++/include/__cf/math_trig"


def pi():
    a = Decimal(1)
    b = Decimal("0.5").sqrt()
    t = Decimal("0.25")
    for i in range(10):
        mean = (a + b) / 2
        t -= (1 << i) * (a - mean)**2
        a, b = mean, (a * b).sqrt()
    return (a + b)**2 / (4 * t)


def check_table(value):
    digits = TABLE.read_text().split("two_over_pi[42]", 1)[1].split("}", 1)[0]
    limbs = [int(x, 16) for x in re.findall(r"0x([0-9a-f]{8})u", digits)]
    if len(limbs) != 42 or sum(x << (32*i) for i, x in enumerate(limbs)) != int((1 << 1345) / value):
        raise ValueError("incorrect binary expansion of 2/pi")


def circular(x, half):
    if not x:
        return x, Decimal(1)
    # Use at least 130 decimal digits beyond the integer part of the
    # quotient, including for the largest finite binary64 inputs.
    with localcontext() as ctx:
        ctx.prec = 465
        n = (x / half).to_integral_value()
        t = x - n * half
    sine = s = t
    cosine = c = Decimal(1)
    square = -t*t
    for i in range(2, 66, 2):
        s *= square / (i * (i + 1))
        c *= square / (i * (i - 1))
        sine += s
        cosine += c
    for _ in range(int(n) % 4):
        sine, cosine = cosine, -sine
    return sine, cosine


def angle(y, x, half):
    a, b = abs(x), abs(y)
    if not b:
        value = Decimal(0)
    else:
        t = min(a, b) / max(a, b)
        # Three half-angle steps give |t| <= tan(pi/32).
        for _ in range(3):
            t /= 1 + (1 + t*t).sqrt()
        term = value = t
        for k in range(3, 85, 2):
            term *= -t*t
            value += term / k
        value *= 8
        if a < b:
            value = half - value
    if x.is_signed():
        value = 2 * half - value
    return value.copy_sign(y)


def reference(trial, half):
    x, y, z = map(Decimal, trial)
    s, c = circular(x, half)
    adjacent = (1 - z*z).sqrt()
    return tuple(bits(float(value)) for value in
                 (s, c, s/c, angle(x, Decimal(1), half), angle(y, x, half),
                  angle(z, adjacent, half), angle(adjacent, z, half)))


def cases(seed, count):
    rng = random.Random(seed)
    for x in (-0.0, 0., -1., 1., 2.0**-1074, 2.0**-1022, 2.0**-28, 2.0**19,
              math.nextafter(math.inf, 0.)):
        for y in (0., -0., 1., -1.):
            yield x, y, y
    for multiple in (0.5, 1, 2, 3, 101, 333772, 333773, 2**31, 2**54, 2**128, 2**512, 2**1023):
        for sign in (1, -1):
            center = float(multiple) * (sign * math.pi / 2)
            for i in range(-3, 4):
                yield number(bits(center) + i), sign, math.nextafter(float(sign), 0.)
    for i in range(count):
        x = number(rng.randrange(1, 0x7ff0000000000000)) * rng.choice((-1, 1))
        y = number(rng.randrange(1, 0x7ff0000000000000)) * rng.choice((-1, 1))
        if i % 4 == 0:
            x, y = rng.uniform(-2, 2), rng.uniform(-2, 2)
        z = rng.uniform(-1, 1) if i % 5 else math.ldexp(rng.uniform(-1, 1), -rng.randrange(1075))
        yield x, y, z


def main():
    args = arguments(__doc__)
    trials = list(cases(args.seed, args.count))
    with localcontext() as ctx:
        ctx.prec = 465
        value = pi()
        check_table(value)
        half = value / 2
        ctx.prec = 85
        expected = [reference(t, half) for t in trials]
    return compare(args, trials, expected, FIELDS, "-DCF_TEST_TRIG")


if __name__ == "__main__":
    raise SystemExit(main())
