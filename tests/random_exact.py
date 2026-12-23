#!/usr/bin/env python3
"""Check C++26 random number operations against unbounded integer arithmetic."""
from argparse import ArgumentParser
import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory

MASK = 2**64 - 1
RADICES = [2, 3, 6, 13, 257, 65537, 2**31 - 2, 2**32, 2**40 - 7,
           2**52 + 1, 2**53 - 1, 2**53, 2**63 + 1, MASK, MASK + 1]
WIDTHS = [3, 16, 31, 32, 33, 42, 53, 63, 64]
PRELUDE = """#include <bit>
#include <cstdio>
#include <random>
using U = unsigned long long;
template <U Last> struct Source {
  U state = 5050;
  unsigned calls = 0;
  static constexpr U min() { return 0; }
  static constexpr U max() { return Last; }
  U operator()() {
    ++calls;
    state = 6364136223846793005ull * state + 1442695040888963407ull;
    if constexpr (Last == ~0ull)
      return state;
    else
      return state % (Last + 1);
  }
};
template <U Last, unsigned Bits> void canonical(int count) {
  Source<Last> gen;
  for (int i = 0; i < count; ++i) {
    double result = std::generate_canonical<double, Bits>(gen);
    std::printf("%llu %u\\n", std::bit_cast<U>(result), gen.calls);
  }
}
template <unsigned Width> void blocks(int count) {
  using Engine = std::philox_engine<U, Width, 4, 7, 0xca5a826395121157ull,
      0x9e3779b97f4a7c15ull, 0xd2e7470ee14c6c93ull, 0xbb67ae8584caa73bull>;
  Engine engine(5050);
  engine.set_counter({3, 2, 1, ~0ull});
  for (int i = 0; i < count; ++i) {
    engine.discard(1234567890123456789ull);
    std::printf("%llu\\n", engine());
  }
}
int main() {
"""


def canonical(radix, bits, count):
    target = 1 << min(bits, 53)
    total = 1
    while total < target:
        total *= radix
    group = total // target
    state = 5050
    calls = 0
    for _ in range(count):
        while True:
            sample = 0
            weight = 1
            while weight < total:
                state = (6364136223846793005 * state + 1442695040888963407) & MASK
                sample += weight * (state % radix)
                calls += 1
                weight *= radix
            if sample < group * target:
                break
        value = (sample // group) / target
        raw = int.from_bytes(struct.pack('>d', value))
        yield f'{raw} {calls}'


def blocks(width, count):
    radix = 1 << width
    start = 3 * radix**3 + 2 * radix**2 + radix + radix - 1
    for i in range(1, count + 1):
        block, index = divmod(i * 1234567890123456790 - 1, 4)
        a, b, c, d = ((start + block) // radix**j % radix for j in range(4))
        for r in range(7):
            high1, low1 = divmod(c * (0xca5a826395121157 % radix), radix)
            high2, low2 = divmod(a * (0xd2e7470ee14c6c93 % radix), radix)
            a = (high1 ^ b ^ (5050 + r * 0x9e3779b97f4a7c15)) % radix
            c = (high2 ^ d ^ (r * 0xbb67ae8584caa73b)) % radix
            b, d = low1, low2
        yield str((a, b, c, d)[index])


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', default='build/bin/cfcpp')
    parser.add_argument('--count', type=int, default=32)
    parser.add_argument('--json', type=Path)
    args = parser.parse_args()
    if args.count < 1:
        parser.error('count must be positive')
    cases = {}
    for radix in RADICES:
        for bits in (0, 7, 24, 53, 64):
            cases[f'canonical<{radix - 1}ull, {bits}>'] = canonical(radix, bits, args.count)
    for width in WIDTHS:
        cases[f'blocks<{width}>'] = blocks(width, args.count)
    source = PRELUDE + ''.join(f'  {case}({args.count});\n' for case in cases) + '}\n'
    expected = [line for sequence in cases.values() for line in sequence]
    with TemporaryDirectory() as tmp:
        path = Path(tmp) / 'random.cpp'
        path.write_text(source, encoding='ascii')
        exe = Path(tmp) / 'random'
        for level in ('-O0', '-O2'):
            subprocess.run([args.compiler, '-std=c++26', level, path, '-o', exe],
                           check=True, timeout=90)
            actual = subprocess.check_output([exe], text=True, timeout=30).splitlines()
            if len(actual) != len(expected):
                raise SystemExit(f'{level}: expected {len(expected)} lines, got {len(actual)}')
            for i, (ref, got) in enumerate(zip(expected, actual)):
                if ref != got:
                    case, offset = divmod(i, args.count)
                    raise SystemExit(f'{level} {list(cases)[case]} sample {offset}: {ref} != {got}')
    report = dict(cases=len(cases), samples=len(expected), levels=[0, 2], seed=5050)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + '\n', encoding='ascii')
    print(f'{len(expected)} random results per optimization level')


if __name__ == '__main__':
    main()
