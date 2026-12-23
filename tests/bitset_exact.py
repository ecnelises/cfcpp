#!/usr/bin/env python3
"""Check fixed-width bit sequences against Python's arbitrary-precision integers."""
from argparse import ArgumentParser
from collections import Counter
import hashlib
import json
from pathlib import Path
from random import Random
from subprocess import TimeoutExpired
from tempfile import TemporaryDirectory

from row_checks import freeze, run_batch


WIDTHS = [0, 1, 7, 31, 32, 33, 63, 64, 65, 127, 128, 129, 191, 192, 193, 255, 256, 257, 513]
SIZE_MAX = (1 << 64) - 1
SOURCE = r"""#include <bitset>
constexpr std::size_t width = @width;
constexpr std::size_t limbs = @limbs;
using Bits = std::bitset<width>;
struct Expected {
  unsigned long long word[limbs];
  bool bit(std::size_t i) const {
    return (word[i / 64] >> (i % 64)) & 1;
  }
};
struct Sample {
  std::size_t shift;
  std::size_t count;
  Expected a, b, both, either, diff, inv, left, right;
};
Bits make(const Expected &x) {
  Bits b;
  for (std::size_t i = 0; i < width; ++i)
    b.set(i, x.bit(i));
  return b;
}
bool equal(const Bits &bits, const Expected &x) {
  for (std::size_t i = 0; i < width; ++i)
    if (bits[i] != x.bit(i))
      return false;
  return true;
}
bool trial(const Sample &s) {
  const Bits a = make(s.a), b = make(s.b);
  if (a.count() != s.count || a.none() != (s.count == 0) ||
      a.any() != (s.count != 0) || a.all() != (s.count == width))
    return false;
  return equal(a & b, s.both) && equal(a | b, s.either) &&
         equal(a ^ b, s.diff) && equal(~a, s.inv) &&
         equal(a << s.shift, s.left) && equal(a >> s.shift, s.right) &&
         equal(a, s.a) && equal(b, s.b);
}
constexpr Sample samples[] = {
"""
MAIN = r"""};
int main() {
  int index = 1;
  for (const auto &s : samples) {
    if (!trial(s))
      return index;
    ++index;
  }
  return 0;
}
"""


def values(width, count, rng):
    mask = (1 << width) - 1
    shifts = {0, 1, width, width + 1, SIZE_MAX}
    for p in [32, 64, 128, 192, 256, 512, width]:
        if 0 < p <= width + 1:
            shifts.update([p - 1, p, p + 1])
    for p in sorted(shifts):
        yield mask, 0, p
        yield rng.getrandbits(width), rng.getrandbits(width), p
    yield 0, mask, 0
    for _ in range(count):
        yield rng.getrandbits(width), rng.getrandbits(width), rng.randrange(width + 2)


def row(width, limbs, a, b, shift):
    mask = (1 << width) - 1
    left = (a << shift) & mask if shift < width else 0
    right = a >> shift if shift < width else 0

    def words(n):
        return '{{' + ', '.join(f'0x{(n >> (64*i)) & SIZE_MAX:x}ULL'
                                 for i in range(limbs)) + '}}'

    fields = [f'{shift}ULL', str(a.bit_count())]
    fields.extend(words(x) for x in [a, b, a & b, a | b, a ^ b, ~a & mask, left, right])
    return '  {' + ', '.join(fields) + '},'


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', type=Path, default=Path('build/bin/cfcpp'))
    parser.add_argument('--seed', type=int, default=8675309)
    parser.add_argument('--count', type=int, default=16, help='extra random samples per width')
    parser.add_argument('--widths', nargs='+', type=int, default=WIDTHS)
    parser.add_argument('--standard', choices=('20', '23', '26'), default='23')
    parser.add_argument('--native', action='store_true')
    parser.add_argument('--timeout', type=int, default=240)
    parser.add_argument('--json', type=Path)
    args = parser.parse_args()
    if not 0 <= args.count <= 256 or args.timeout < 1:
        parser.error('expected count in [0, 256] and a positive timeout')
    if len(set(args.widths)) != len(args.widths) or not all(0 <= n <= 1024 for n in args.widths):
        parser.error('widths must be distinct integers in [0, 1024]')
    digest = hashlib.sha256()
    stats = Counter()
    totals = {}
    with TemporaryDirectory(prefix='cfcpp-bitset-') as directory:
        snapshot = freeze(args, Path(directory))
        path = Path(directory) / 'trial.cpp'
        for width in args.widths:
            limbs = max(1, (width + 63) // 64)
            prefix = SOURCE.replace('@width', str(width)).replace('@limbs', str(limbs))
            cases = [row(width, limbs, *sample)
                     for sample in values(width, args.count, Random(args.seed + width))]
            totals[width] = len(cases)
            batch = min(160, 32768 // max(width, 1))
            for start in range(0, len(cases), batch):
                rows = cases[start:start + batch]
                source = prefix + '\n'.join(rows) + '\n' + MAIN
                digest.update(source.encode())
                try:
                    run_batch(args, path, source, start, rows, stats, steps=64000000)
                except (SystemExit, TimeoutExpired) as error:
                    raise SystemExit(f'bitset<{width}>: {error}') from error
    report = dict(format='cfcpp.bitset/1', standard='c++' + args.standard,
                  seed=args.seed, random_per_width=args.count, samples=totals,
                  source_sha256=digest.hexdigest(), checks=dict(stats),
                  compiler_sha256=snapshot['tools']['cfcpp'], snapshot_sha256=snapshot)
    print(json.dumps(report, sort_keys=True))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')


if __name__ == '__main__':
    main()
