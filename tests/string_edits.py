#!/usr/bin/env python3
"""Compare edits from an overlapping source with immutable byte slices."""
from argparse import ArgumentParser
from collections import Counter
import hashlib
from itertools import product
import json
from pathlib import Path
from random import Random
from tempfile import TemporaryDirectory

from row_checks import freeze, run_batch


def edits(rng, count):
    # Cover every pair of ranges, including the terminator, for short
    # strings. A second pass requests spare capacity before the edit.
    for n in range(5):
        s = b"A\0BC"[:n]
        for start, pos in product(range(n + 1), repeat=2):
            for end, stop in product(range(start, n + 2), range(pos, n + 1)):
                for spare in (0, 32):
                    yield s, start, end, pos, stop, spare
    for i in range(count):
        n = rng.choice([6, 14, 15, 16, 17, 29, 30, 31, 32, 63, rng.randint(1, 80)])
        s = rng.randbytes(n)
        start, pos = rng.randrange(n + 1), rng.randrange(n + 1)
        end, stop = rng.randint(start, n + 1), rng.randint(pos, n + 1)
        if i % 4 == 0:
            stop = pos
        elif i % 4 == 1:
            pos, stop = 0, n
        elif i % 4 == 2:
            pos = stop = n
        yield s, start, end, pos, stop, rng.choice([0, 2 * n + 2])


def literal(data):
    return '"' + ''.join(f'\\{x:03o}' for x in data) + '"'


SOURCE = r"""#include <string>
struct Edit {
  const char *input;
  std::size_t n, offset, count, position, removed, spare;
  const char *expected;
  std::size_t size;
};
constexpr bool check(Edit e) {
  std::string s(e.input, e.n);
  if (e.spare)
    s.reserve(e.spare);
  const char *src = s.data() + e.offset;
  auto *result = &s.replace(e.position, e.removed, src, e.count);
  if (result != &s || s.size() != e.size || s.capacity() < e.size)
    return false;
  for (std::size_t i = 0; i <= e.size; ++i)
    if (s.data()[i] != e.expected[i])
      return false;
  return true;
}
constexpr Edit edits[] = {
"""
MAIN = r"""int main() {
  int index = 1;
  for (auto e : edits) {
    if (!check(e))
      return index;
    ++index;
  }
  return 0;
}
"""


def example(case):
    s, first, last, pos, stop, spare = case
    want = s[:pos] + (s + b'\0')[first:last] + s[stop:]
    return ('  {' + f'{literal(s)}, {len(s)}, {first}, {last-first}, {pos}, '
            f'{stop-pos}, {spare}, {literal(want)}, {len(want)}' + '},')


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', type=Path, default=Path('build/bin/cfcpp'))
    parser.add_argument('--seed', type=int, default=16807)
    parser.add_argument('--count', type=int, default=512)
    parser.add_argument('--batch', type=int, default=96)
    parser.add_argument('--standard', choices=('20', '23', '26'), default='23')
    parser.add_argument('--native', action='store_true')
    parser.add_argument('--timeout', type=int, default=180)
    parser.add_argument('--json', type=Path)
    args = parser.parse_args()
    if not 0 < args.batch <= 200 or args.count < 0 or args.timeout < 1:
        parser.error('expected batch size in [1, 200], nonnegative count and positive timeout')
    cases = list(edits(Random(args.seed), args.count))
    digest = hashlib.sha256()
    stats = Counter()
    with TemporaryDirectory(prefix='cfcpp-string-') as directory:
        snapshot = freeze(args, Path(directory))
        path = Path(directory) / 'edit.cpp'
        for start in range(0, len(cases), args.batch):
            rows = [example(case) for case in cases[start:start + args.batch]]
            source = SOURCE + '\n'.join(rows) + '\n};\n' + MAIN
            digest.update(source.encode())
            run_batch(args, path, source, start, rows, stats)
    report = dict(format='cfcpp.string-edits/1', standard='c++' + args.standard,
                  seed=args.seed, batch=args.batch, random=args.count, edits=len(cases),
                  source_sha256=digest.hexdigest(), checks=dict(stats),
                  compiler_sha256=snapshot['tools']['cfcpp'], snapshot_sha256=snapshot)
    print(json.dumps(report, sort_keys=True))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')


if __name__ == '__main__':
    main()
