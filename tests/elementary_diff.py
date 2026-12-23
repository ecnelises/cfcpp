#!/usr/bin/env python3
"""Measure binary64 elementary function error against a decimal oracle."""
from argparse import ArgumentParser
from decimal import Decimal, localcontext
from pathlib import Path
import random
import struct
import subprocess
from tempfile import TemporaryDirectory

SOURCE = Path(__file__).with_name("elementary-oracle.cpp")
FIELDS = ("exp", "exp2", "expm1", "log", "log2", "log10", "log1p")
SIGN = 1 << 63


def bits(value):
    return int.from_bytes(struct.pack(">d", value))


def number(raw):
    return struct.unpack(">d", raw.to_bytes(8, "big"))[0]


def ordinal(raw):
    return SIGN - (raw - SIGN) if raw & SIGN else SIGN + raw


def cases(seed, count):
    rng = random.Random(seed)
    for exponent in (-1074, -1022, -53, -1, 0, 1, 53, 1023):
        y = 2.0**exponent
        for delta in (-1, 0, 1):
            raw = max(1, bits(y) + delta)
            yield float(exponent), number(raw), number(raw)
    for x in (-745.13, -709.0, -1.0, -0.3466, -0.0, 0.0, 0.3466, 1.0, 709.78):
        for z in (-1 + 2.0**-53, -0.25, -2.0**-100, 2.0**-100, 0.375):
            yield x, 1 + z, z
    for i in range(count):
        x = rng.uniform(-745, 709.78)
        y = number(rng.randrange(1, 0x7ff0000000000000))
        z = rng.uniform(-1, 3) if i % 2 else y
        yield x, y, z


def reference(trial, ln2):
    x, y, z = map(Decimal, trial)
    ex = x.exp()
    log = y.ln()
    # For tiny arguments the discarded quadratic term is below half
    # a binary64 spacing. Adding one first could consume all precision.
    plus = z if abs(z) < Decimal("1e-30") else (1 + z).ln()
    minus = x if abs(x) < Decimal("1e-30") else ex - 1
    return tuple(bits(float(v)) for v in
                 (ex, Decimal(2)**x, minus, log, log / ln2, y.log10(), plus))


def arguments(description, reference=False, max_ulp=2):
    parser = ArgumentParser(description=description)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--count", type=int, default=1024)
    parser.add_argument("--seed", type=int, default=5050)
    parser.add_argument("--max-ulp", type=int, default=max_ulp)
    if reference:
        parser.add_argument("--reference", default="g++")
    args = parser.parse_args()
    if args.count < 0 or args.max_ulp < 0:
        parser.error("count and error tolerance must be nonnegative")
    return args


def encode(trials):
    return "".join(f"{bits(x):x} {bits(y):x} {bits(z):x}\n" for x, y, z in trials)


def compare(args, trials, expected, fields, *flags, signed_zero=True):
    data = encode(trials)
    worst = dict.fromkeys(fields, 0)
    failures = 0
    with TemporaryDirectory() as tmp:
        exe = Path(tmp) / "probe"
        for level in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++26", level, *flags, SOURCE, "-o", exe],
                           check=True, timeout=90)
            lines = subprocess.check_output([exe], input=data, text=True, timeout=90).splitlines()
            for trial, row, ref in zip(trials, lines, expected, strict=True):
                for field, text, want in zip(fields, row.split(), ref, strict=True):
                    got = int(text, 16)
                    distance = abs(ordinal(got) - ordinal(want))
                    worst[field] = max(worst[field], distance)
                    zero = signed_zero and not (want & (SIGN - 1))
                    nonfinite = max(got & (SIGN - 1), want & (SIGN - 1)) >= 0x7ff0000000000000
                    if distance > args.max_ulp or (got != want and (zero or nonfinite)):
                        if failures < 10:
                            print(level, field, trial, number(got), number(want), distance)
                        failures += 1
    print(f"seed={args.seed} triples={len(trials)} levels=2 max_ulp={worst} failures={failures}")
    return int(failures != 0)


def main():
    args = arguments(__doc__)
    trials = list(cases(args.seed, args.count))
    with localcontext() as ctx:
        ctx.prec = 90
        ln2 = Decimal(2).ln()
        expected = [reference(t, ln2) for t in trials]
    return compare(args, trials, expected, FIELDS)


if __name__ == "__main__":
    raise SystemExit(main())
