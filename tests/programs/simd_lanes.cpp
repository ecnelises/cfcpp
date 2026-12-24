#include <cstdio>
#include <simd>

namespace s = std::simd;
using V = s::vec<unsigned, 8>;
using I = s::vec<int, 8>;
using M = V::mask_type;

unsigned state = 5050;
unsigned sample() {
  state = state * 1664525u + 1013904223u;
  return state;
}

bool trial(int rep) {
  unsigned a[8], b[8], expected[8];
  int shift[8], indices[8];
  for (int i = 0; i < 8; ++i) {
    a[i] = sample();
    b[i] = sample();
    shift[i] = int(sample() >> 24) - 128;
    indices[i] = (i * 5 + rep) % 8;
  }
  M chosen(unsigned(rep) & 255u);
  auto x = s::unchecked_load<V>(a, 8);
  auto y = s::unchecked_load<V>(b);
  auto v = std::rotl((V(x[0]) ^ x) + y * 3u, I(shift));
  auto counts = std::popcount(v);
  auto comparison = (v < y) != chosen;
  unsigned sum = 0;
  int selected = 0;
  auto packed = s::compress(v, chosen, 17u);
  auto expanded = s::expand(packed, chosen, y);
  for (int i = 0; i < 8; ++i) {
    unsigned raw = (a[0] ^ a[i]) + b[i] * 3u;
    unsigned n = unsigned(shift[i]) & 31;
    unsigned value = n ? (raw << n) | (raw >> (32 - n)) : raw;
    int count = 0;
    for (auto bits = value; bits; bits &= bits - 1)
      ++count;
    bool take = (rep >> i) & 1;
    if (v[i] != value || counts[i] != count ||
        comparison[i] != ((value < b[i]) != take))
      return false;
    if (take) {
      if (packed[selected++] != value)
        return false;
      sum += value;
    }
    expected[i] = take ? value : b[i];
    if (expanded[i] != expected[i])
      return false;
  }
  if (s::reduce_count(chosen) != selected || s::reduce(v, chosen) != sum)
    return false;
  for (int i = selected; i < 8; ++i)
    if (packed[i] != 17)
      return false;

  unsigned output[10]{};
  int length = (rep / 256) % 9;
  s::partial_store(expanded, output + 1, length);
  if (output[0] || output[9])
    return false;
  auto tail = s::partial_load<V>(output + 1, output + 1 + length);
  auto permutation = s::permute(expanded, I(indices));
  auto gathered = s::unchecked_gather_from(expected, I(indices));
  s::unchecked_scatter_to(gathered, b, I(indices));
  for (int i = 0; i < 8; ++i)
    if (tail[i] != (i < length ? expected[i] : 0) || output[i + 1] != tail[i] ||
        permutation[i] != expected[indices[i]] || b[i] != expected[i])
      return false;
  return true;
}

int main() {
  for (int i = 0; i < 9216; ++i)
    if (!trial(i))
      return 1;
  std::puts("9216 SIMD lane selections");
}
