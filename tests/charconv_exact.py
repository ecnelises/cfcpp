#!/usr/bin/env python3
"""Test binary32/64 conversions against exact rationals at both sides of ties."""
from argparse import ArgumentParser
from fractions import Fraction
from pathlib import Path
import random
import re
import subprocess
from tempfile import TemporaryDirectory

SOURCE = Path(__file__).with_name("charconv-oracle.cpp")
# The expected value is computed by a binary search over *representations*.
# No host floating-point arithmetic, strtod or reference compiler is needed.
FORMATS = {32: (23, 127, 0x42280000), 64: (52, 1023, 0x4045000000000000)}
MANT = r"(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)"
HEXMANT = MANT.replace("0-9", "0-9a-fA-F")
POWER = r"(?:[eE][+-]?[0-9]+)"
PATTERNS = {mode: re.compile("-?" + pattern) for mode, pattern in {
    "g": MANT + POWER + "?", "e": MANT + POWER, "f": MANT,
    "a": HEXMANT + POWER.replace("eE", "pP") + "?"
}.items()}


def dyadic(bits, fraction, bias):
    """One past the greatest finite pattern denotes the next ideal power of 2."""
    exponent, significand = divmod(bits, 1 << fraction)
    if exponent:
        significand |= 1 << fraction
    scale = max(exponent, 1) - bias - fraction
    return Fraction(significand << max(0, scale), 1 << max(0, -scale))


def nearest(magnitude, fraction, bias):
    if not magnitude:
        return 0
    end = (2 * bias + 1) << fraction
    lo, hi = 0, end
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if dyadic(mid, fraction, bias) > magnitude:
            hi = mid
        else:
            lo = mid
    midpoint = (dyadic(lo, fraction, bias) + dyadic(hi, fraction, bias)) / 2
    bits = hi if magnitude > midpoint or (magnitude == midpoint and hi % 2 == 0) else lo
    return bits if 0 < bits < end else None


def expected(width, mode, text):
    fraction, bias, original = FORMATS[width]
    match = PATTERNS[mode].match(text)
    if not match:
        return "I", 0, original
    negative = text.startswith("-")
    string = match[0].lstrip("-").lower()
    if mode == "a":
        mantissa, _, power = string.partition("p")
        whole, _, part = mantissa.partition(".")
        scale = int(power or 0) - 4 * len(part)
        mag = int(whole + part, 16) * Fraction(2) ** scale
    else:
        mag = Fraction(string)
    bits = nearest(mag, fraction, bias)
    if bits is None:
        return "R", match.end(), original
    return "Y", match.end(), bits | (negative << (width - 1))


def cases(seed, count):
    rng = random.Random(seed)
    for width, (frac, bias, _) in FORMATS.items():
        for text in ("-", ".", ".25z", "+1", "0x123", "-0", "0.e5", "1.20E-3?", "2e",
                     "2e+", "8.1e-5000", "2.3e+5000", "-1a.8P+3z", "ab.p-4", "1p+2048"):
            for mode in "aefg":
                yield width, mode, text
        top = (2 * bias + 1) << frac
        patterns = {0, 1, 2, 3, top - 1, top - 2}
        for exponent in (1, 2, 3, bias - 1, bias, bias + 1, bias + frac, 2 * bias):
            for delta in (-2, -1, 0, 1, 2):
                patterns.add((exponent << frac) + delta)
        patterns.update(rng.randrange(top) for _ in range(count))
        for pattern in sorted(patterns):
            x = (dyadic(pattern, frac, bias) + dyadic(pattern + 1, frac, bias)) / 2
            p = x.denominator.bit_length() - 1
            # Move the final decimal perturbation beyond 800 significant digits
            # on selected ties. The parser must distinguish an exact tie from
            # a nonzero discarded tail without storing unbounded coefficients.
            tail = 820 if pattern in (0, 1 << frac, bias << frac, top - 1) else 1
            coefficient = x.numerator * (5 ** p) * (10 ** tail)
            for delta in (-1, 0, 1):
                sign = "-" if rng.getrandbits(1) else ""
                yield width, "g", f"{sign}{coefficient + delta}e-{p + tail}!"
                num = (x.numerator << 7) + delta
                yield width, "a", f"{sign}{num:x}p-{p + 7}!"
        for _ in range(4 * count):
            digits = rng.randrange(1, 130)
            coefficient = rng.randrange(1, 10 ** digits)
            shift = rng.randrange(-345, 319) if width == 64 else rng.randrange(-52, 45)
            yield width, "e", f"{coefficient}e{shift - digits}"


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--seed", type=int, default=271828)
    parser.add_argument("--count", type=int, default=256)
    parser.add_argument("--extended", action="store_true", help="test the fixed-width types in <stdfloat>")
    args = parser.parse_args()
    if args.count < 0:
        parser.error("--count must be nonnegative")
    inputs = list(cases(args.seed, args.count))
    data = "".join(f"{w} {fmt} {s}\n" for w, fmt, s in inputs)
    truth = [expected(*case) for case in inputs]
    failures = 0
    flags = ["-DCFCPP_EXTENDED"] if args.extended else []
    with TemporaryDirectory() as work:
        exe = Path(work) / "probe"
        for level in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++23", level, *flags, SOURCE, "-o", exe],
                           timeout=90, check=True)
            p = subprocess.run([exe], input=data, text=True, capture_output=True,
                               timeout=180, check=True)
            if p.stderr:
                raise ValueError(p.stderr[:1000])
            for row, case, want in zip(p.stdout.splitlines(), inputs, truth, strict=True):
                status, consumed, bits = row.split()
                got = status, int(consumed), int(bits, 16)
                if got != want:
                    if failures < 10:
                        w, fmt, text = case
                        print(f"{level} binary{w} {fmt} {text[:60]}...{text[-15:]} {got} vs {want}")
                    failures += 1
    print(f"seed={args.seed} inputs={len(inputs)} levels=2 differences={failures}")
    return int(failures != 0)


if __name__ == "__main__":
    raise SystemExit(main())
