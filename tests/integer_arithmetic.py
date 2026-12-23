#!/usr/bin/env python3
"""Check saturated and checked integer operations against unbounded Python ints."""
from argparse import ArgumentParser
from itertools import product
import json
from math import gcd, lcm
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

SOURCE = Path(__file__).with_name("programs") / "integer_arithmetic.cpp"
MASK = (1 << 64) - 1


def pairs(count, seed):
    values = {0}
    for bit in (0, 7, 8, 15, 16, 31, 32, 33, 47, 48, 62, 63, 64):
        for sign, delta in product((-1, 1), (-1, 0, 1)):
            values.add((sign * (1 << bit) + delta) & MASK)
    yield from product(sorted(values), repeat=2)
    rng = random.Random(seed)
    for i in range(count):
        a = rng.getrandbits(64)
        if i % 3 == 0:
            # Products on either side of the unsigned carry boundary.
            b = MASK // max(1, a) + rng.choice((-1, 0, 1))
        elif i % 3 == 1:
            # Near cancellation with both choices of signedness.
            b = -a + rng.choice((-1, 0, 1))
        else:
            b = rng.getrandbits(64)
        yield a, b & MASK


def narrow(x, width, signed):
    low = -(1 << (width - 1)) if signed else 0
    return (x - low) % (1 << width) + low


def clamp(x, width, signed):
    low = -(1 << (width - 1)) if signed else 0
    return min(max(x, low), low + (1 << width) - 1)


def reference(a, b):
    values = {}

    def saturate(x, y, signed):
        tag = "signed" if signed else "unsigned"
        q = abs(x) // abs(y) if y else 0  # The driver skips division by zero.
        if (x < 0) != (y < 0):
            q = -q
        for op, v in zip(("add", "sub", "mul", "div"), (x+y, x-y, x*y, q)):
            values[f"{tag}.{op}"] = clamp(v, 64, signed)
        values[f"{tag}.midpoint"] = (x + y + int(x > y)) // 2

    def check(tag, x, y, width, signed):
        overflow = 0
        for flag, op, v in zip((1, 2, 4), ("add", "sub", "mul"), (x+y, x-y, x*y)):
            result = narrow(v, width, signed)
            values[f"{tag}.ckd_{op}"] = result
            if result != v:
                overflow |= flag
        values[f"{tag}.overflow"] = overflow

    x, y = narrow(a, 64, True), narrow(b, 64, True)
    saturate(a, b, False)
    saturate(x, y, True)
    check("ss.s64", x, y, 64, True)
    check("uu.u64", a, b, 64, False)
    check("su.s64", x, b, 64, True)
    check("us.u64", a, y, 64, False)
    check("su.s16", x, b, 16, True)
    check("us.u32", a, y, 32, False)
    values["cast.s64"] = clamp(a, 64, True)
    values["cast.u64"] = clamp(x, 64, False)
    values["cast.s32"] = clamp(y, 32, True)
    values["cast.u8"] = clamp(b, 8, False)
    values["gcd"] = gcd(x, b)
    values["lcm"] = lcm(narrow(x, 32, True), narrow(b, 32, False))
    return values


def main():
    p = ArgumentParser(description=__doc__)
    p.add_argument("--compiler", default="build/bin/cfcpp")
    p.add_argument("--seed", type=int, default=5050)
    p.add_argument("--count", type=int, default=4096)
    p.add_argument("--json", type=Path)
    args = p.parse_args()
    if args.count < 0:
        p.error("--count must be nonnegative")
    inputs = list(pairs(args.count, args.seed))
    data = "".join(f"{a:x} {b:x}\n" for a, b in inputs)
    fields = len(reference(0, 0))
    report = dict(seed=args.seed, random=args.count, pairs=len(inputs), fields=fields,
                  levels={}, examples=[])
    with TemporaryDirectory() as directory:
        exe = Path(directory) / "arithmetic"
        for level in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++26", level, SOURCE, "-o", exe],
                           timeout=180, check=True)
            run = subprocess.run([exe], input=data, text=True, stdout=subprocess.PIPE,
                                 timeout=180, check=True)
            mismatches = 0
            for (a, b), row in zip(inputs, run.stdout.splitlines(), strict=True):
                output = (int(cell, 16) for cell in row.split())
                for (name, expected), actual in zip(reference(a, b).items(), output, strict=True):
                    if actual != expected & MASK:
                        mismatches += 1
                        if len(report["examples"]) < 8:
                            report["examples"].append(dict(level=level, a=hex(a), b=hex(b),
                                                           field=name, expected=hex(expected & MASK),
                                                           actual=hex(actual)))
            report["levels"][level] = mismatches
    encoded = json.dumps(report, indent=2)
    if args.json:
        args.json.write_text(encoded + "\n")
    print(encoded)
    return int(any(report["levels"].values()))


if __name__ == "__main__":
    raise SystemExit(main())
