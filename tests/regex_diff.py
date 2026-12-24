#!/usr/bin/env python3
"""Check capture ranges in the common ASCII subset of ECMAScript and Python."""
from argparse import ArgumentParser
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory


def patterns():
    # Each repeated atom consumes input. Captures within a single iteration
    # either always participate or never recur, so retention rules agree.
    for atom, quantifier, tail in product(
        ("a", "[^b]", "[a-b]", "(ab|a)", "(?:a|bb)", r"\w", "."),
        ("", "?", "*", "+?", "{1,3}", "{0,2}?"),
        ("", "(b|aa)", "a$", "(?!b)"),
    ):
        yield f"({atom}{quantifier}){tail}"
    yield from (
        "", "^", "$", "^$", r"\b", r"\b\w+\b", r"\d+", r"\s+",
        r"(.+)\1", r"(.+?)\1", r"([ab])(?:a|b)*?\1", r"(a|b)+\1",
        r"(?=(a+))a*b\1", r"(?=(..))", r"(?!(a))(\w)", r"(a)|(b)",
        r"(?:|a)", r"ba|b", r"(a*?)b?", r"(ba(b)?|bb)", r"(?:a{2,}|b)*",
    )


def span(match):
    if match is None:
        return "/"
    return "/" + "".join(
        "--" if a < 0 else chr(65 + a) + chr(65 + b) for a, b in match.regs
    )


def rows(programs, inputs):
    for source in programs:
        pattern = re.compile(source, re.ASCII)
        for text in inputs:
            full = span(pattern.fullmatch(text))
            rest = "".join(span(m) for m in pattern.finditer(text))
            yield source, text, full + rest


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="build/bin/cfcpp")
    parser.add_argument("--length", type=int, default=7, choices=range(1, 11))
    args = parser.parse_args()
    inputs = ["".join(s) for n in range(args.length + 1) for s in product("ab", repeat=n)]
    inputs.extend([" a", "b  ", "a1_b", "aaa!ba", "123", "a\t3", "baaabac"])
    programs = list(dict.fromkeys(patterns()))
    data = "\n".join([*inputs, "#", *programs, ""])
    source = Path(__file__).with_name("regex-oracle.cpp")
    with TemporaryDirectory() as directory:
        exe = Path(directory) / "probe"
        for opt in ("-O0", "-O2"):
            subprocess.run([args.compiler, "-std=c++20", opt, source, "-o", exe],
                           check=True, timeout=120)
            result = subprocess.run([exe], input=data, capture_output=True, text=True,
                                    check=True, timeout=120)
            found = result.stdout.splitlines()
            for got, (pattern, text, expected) in zip(found, rows(programs, inputs), strict=True):
                if got != expected:
                    raise SystemExit(f"{opt} {pattern!r} on {text!r} got {got!r}, expected {expected!r}")
            print(f"{opt} checked {len(found)} full matches and all search results "
                  f"over {len(programs)} expressions", flush=True)


if __name__ == "__main__":
    main()
