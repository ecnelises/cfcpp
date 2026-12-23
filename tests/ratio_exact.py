#!/usr/bin/env python3
"""Generate ratio type and diagnostic checks with a Python Fraction oracle."""
from argparse import ArgumentParser
from collections import Counter
from fractions import Fraction
import hashlib
from itertools import product
import json
from operator import add, sub, mul, truediv, eq, ne, lt, le, gt, ge
from pathlib import Path
import random
import subprocess
from tempfile import TemporaryDirectory

LIMIT = 2 ** 63 - 1
PRELUDE = "#include <ratio>\n#include <type_traits>\n"
ARITHMETIC = dict(add=add, subtract=sub, multiply=mul, divide=truediv)
PREDICATES = dict(equal=eq, not_equal=ne, less=lt, less_equal=le, greater=gt, greater_equal=ge)


def pairs(rng, count):
    small = [(i, 2) for i in range(-3, 4)]
    yield from product(small, repeat=2)
    for sign in (1, -1):
        yield (sign * LIMIT, 15), (sign * (LIMIT - 10), 10)
        yield (LIMIT - 1, sign * LIMIT), (LIMIT - 2, sign * (LIMIT - 1))
        yield (LIMIT, sign * (LIMIT - 2)), (LIMIT - 2, sign * LIMIT)
    for i in range(count):
        def signed(maximum):
            return rng.randint(1, maximum) * rng.choice((-1, 1))
        if i % 4 == 0:
            yield (signed(LIMIT), signed(LIMIT)), (signed(LIMIT), signed(LIMIT))
        elif i % 4 == 1:
            a, b = signed(LIMIT), signed(LIMIT)
            yield (a, b), rng.choice(((a, -b), (b, a), (a, b)))
        elif i % 4 == 2:
            x = rng.randrange(10, LIMIT // 128)
            a, b = signed(100), signed(100)
            yield (signed(x), a * x), (signed(x), b * x)
        else:
            m = 2 ** rng.randint(2, 30) - 1
            yield (signed(m), signed(m)), (signed(m), signed(m))


def ratio(numerator, denominator):
    return f"std::ratio<{numerator}LL, {denominator}LL>"


def check(args, path, source, reject=False):
    path.write_text(source, encoding="ascii")
    cmd = [args.compiler, "--json", "-std=c++" + args.standard, "--target=" + args.target, path]
    p = subprocess.run(cmd, capture_output=True, timeout=args.timeout)
    try:
        response = json.loads(p.stderr if reject else p.stdout)
    except (ValueError, UnicodeError):
        response = {}
    if reject:
        where = response.get("location", {})
        if (p.returncode == 1 and response.get("code") == "E.static_assert" and
                where.get("file") == str(path) and where.get("line") == source.count("\n")):
            return
    elif (p.returncode == 0 and response.get("format") == "cfcpp.check/1" and
          response.get("standard") == "c++" + args.standard and
          response.get("target") == args.target and
          [s.get("status") for s in response.get("sources", [])] == ["accepted"]):
        return
    raise SystemExit(f"unexpected {'rejection check' if reject else 'acceptance check'}\n"
                     f"{source}\n{p.returncode}: {p.stderr[:1200]!r}\n{p.stdout[:600]!r}")


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, default=Path("build/bin/cfcpp-check"))
    parser.add_argument("--target", default="vm")
    parser.add_argument("--standard", choices=("20", "23", "26"), default="23")
    parser.add_argument("--count", type=int, default=128)
    parser.add_argument("--batch", type=int, default=8)
    parser.add_argument("--seed", type=int, default=314159)
    parser.add_argument("--timeout", type=int, default=120)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    if args.count < 0 or args.batch < 1 or args.timeout < 1:
        parser.error("expected a nonnegative count and positive batch size and timeout")
    inputs = list(pairs(random.Random(args.seed), args.count))
    counts = Counter()
    digest = hashlib.sha256()
    with TemporaryDirectory(prefix="cfcpp-ratio-") as directory:
        path = Path(directory) / "exact.cpp"
        for start in range(0, len(inputs), args.batch):
            lines = []
            for i, (left, right) in enumerate(inputs[start:start + args.batch], start):
                a, b = Fraction(*left), Fraction(*right)
                for name, raw, value in ((f"A{i}", left, a), (f"B{i}", right, b)):
                    lines.append(f"using {name} = {ratio(*raw)};")
                    lines.append(f"static_assert({name}::num == {value.numerator}LL && "
                                 f"{name}::den == {value.denominator}LL);")
                    counts["normalizations"] += 1
                for name, pred in PREDICATES.items():
                    expected = str(pred(a, b)).lower()
                    lines.append(f"static_assert(std::ratio_{name}_v<A{i}, B{i}> == {expected});")
                    counts["comparisons"] += 1
                for name, op in ARITHMETIC.items():
                    value = None if op == truediv and not b else op(a, b)
                    if (value is None or abs(value.numerator) > LIMIT or
                            value.denominator > LIMIT):
                        source = PRELUDE + f"using Bad = std::ratio_{name}<{ratio(*left)}, {ratio(*right)}>;\n"
                        check(args, path, source, reject=True)
                        digest.update(source.encode())
                        counts["division_by_zero" if value is None else "unrepresentable"] += 1
                        continue
                    expected = ratio(value.numerator, value.denominator)
                    lines.append(f"static_assert(std::is_same_v<std::ratio_{name}<A{i}, B{i}>, "
                                 f"{expected}>);")
                    counts["arithmetic"] += 1
            source = PRELUDE + "\n".join(lines) + "\n"
            check(args, path, source)
            digest.update(source.encode())
    summary = {"format": "cfcpp.ratio-tests/1", "target": args.target,
               "standard": "c++" + args.standard, "seed": args.seed,
               "generated_pairs": args.count, "pairs": len(inputs),
               "batch": args.batch, "checks": dict(counts), "source_sha256": digest.hexdigest(),
               "compiler_sha256": hashlib.sha256(args.compiler.read_bytes()).hexdigest()}
    print(json.dumps(summary, sort_keys=True))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
