#!/usr/bin/env python3
"""Compare the VM with sibling permutations of nested calls, then replay one path per tree."""
import argparse
import functools
from itertools import combinations, count, islice, permutations, product
import json
from pathlib import Path
import random
import subprocess


BOUND = 16
SOURCE = """int seen;
int mark(int n){seen = seen*10+n; return n;}
int f(int a,int b){return a+b;}
int f(int a,int b,int c){return a+b+c;}
int f(int a,int b,int c,int d){return a+b+c+d;}
"""


@functools.cache
def trees(n):
    """All ordered tree shapes with n leaves and two to four children per internal node."""
    if n == 1:
        return (None,)
    result = []
    for arity in range(2, min(n, 4) + 1):
        for cuts in combinations(range(1, n), arity - 1):
            widths = (b - a for a, b in zip((0, *cuts), (*cuts, n)))
            result.extend(product(*(trees(k) for k in widths)))
    return tuple(result)


def oracle(tree, counter):
    if tree is None:
        digit = next(counter)
        return f"mark({digit})", [str(digit)]
    children = [oracle(child, counter) for child in tree]
    expr = "f(" + ",".join(arg for arg, _ in children) + ")"
    # For each visit order, every child has its own set of possible strings.
    # The extra string tells us whether exploration should hit the path cap.
    def results():
        for order in permutations(children):
            for digits in product(*(values for _, values in order)):
                yield "".join(digits)

    return expr, list(islice(results(), BOUND + 1))


def submit(binary, source, analysis):
    project = {"roots": ["a.cpp"], "files": [{"path": "a.cpp", "utf8": source}]}
    job = {"schema": "cfcpp.request/1", "operation": "run", "id": "orders",
           "project": project, "analysis": analysis}
    out = subprocess.run([binary, "--request"], check=True, input=json.dumps(job), text=True,
                         capture_output=True, timeout=30)
    result = json.loads(out.stdout)
    assert result["job"] == "completed" and "analysis" in result, result["diagnostics"]
    return result["analysis"]


def check(binary, tree, rng):
    expr, expected = oracle(tree, count(1))
    source = SOURCE + "int main(){" + expr + ";return seen;}"
    info = submit(binary, source, dict(mode="explore", max_paths=BOUND))
    values = [p["execution"]["return"]["decimal"] for p in info["paths"]]
    assert values == expected[:BOUND], (expr, values, expected)
    assert info["modeled_orders_exhausted"] == (len(expected) <= BOUND), expr
    assert bool(info["remaining_branches"]) == (len(expected) > BOUND), expr
    assert not info["excluded_sites"], expr
    selected = rng.choice(info["paths"])
    replay = submit(binary, source, dict(mode="replay", choices=selected["choices"]))
    assert replay["paths"] == [selected], (expr, replay, selected)
    return len(values)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bin", type=Path, default=Path("build/bin"))
    options = parser.parse_args()
    rng = random.Random(421)
    paths = cases = 0
    for leaves in range(2, 9):
        shapes = trees(leaves)
        for tree in (shapes if leaves <= 6 else rng.sample(shapes, 128)):
            paths += check(options.bin / "cfcpp", tree, rng)
            cases += 1
    print(f"{cases} trees, {paths} paths and {cases} replays passed")


if __name__ == "__main__":
    main()
