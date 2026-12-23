#include <cstdio>
#include <valarray>

using std::size_t;
using std::valarray;

unsigned seed = 4950;
unsigned draw(unsigned limit) {
  seed = seed * 1664525u + 1013904223u;
  return (seed >> 8) % limit;
}

bool check(unsigned round) {
  constexpr size_t count = 192;
  valarray<int> a(count);
  int expected[count];
  for (size_t i = 0; i < count; ++i)
    a[i] = expected[i] = int(draw(1000));
  size_t first = draw(8);
  size_t u = 1 + draw(4), v = 1 + draw(4), w = 1 + draw(4);
  size_t i_step = 1, j_step = 6, k_step = 42;
  if (round & 1)
    std::swap(i_step, k_step);
  if (round & 2)
    std::swap(j_step, i_step);
  std::gslice g(first, {u, v, w}, {i_step, j_step, k_step});
  const auto &source = a;
  valarray<int> selected = source[g];
  if (selected.size() != u * v * w)
    return false;
  size_t n = 0;
  valarray<size_t> reverse(selected.size());
  for (size_t i = 0; i < u; ++i)
    for (size_t j = 0; j < v; ++j)
      for (size_t k = 0; k < w; ++k) {
        size_t pos = first + i * i_step + j * j_step + k * k_step;
        if (selected[n] != expected[pos])
          return false;
        reverse[selected.size() - 1 - n] = pos;
        expected[pos] += int(n);
        selected[n] = int(n);
        ++n;
      }
  a[g] += selected;
  auto proxy = a[reverse];
  valarray<int> reversed = proxy;
  for (size_t i = 0; i < n; ++i) {
    if (reversed[i] != expected[reverse[i]])
      return false;
    expected[reverse[i]] -= int(i);
  }
  proxy -= selected;
  int threshold = int(draw(1000));
  valarray<bool> mask = a < threshold;
  a[mask] *= valarray<int>(2, valarray<int>(a[mask]).size());
  int offset = int(draw(2049)) - 1024;
  valarray<int> rotation = a.cshift(offset);
  for (size_t i = 0; i < count; ++i) {
    if (expected[i] < threshold)
      expected[i] *= 2;
    if (a[i] != expected[i])
      return false;
    int shifted = (int(i) - offset + 6 * int(count)) % int(count);
    if (rotation[shifted] != expected[i])
      return false;
  }
  return true;
}

int main() {
  for (unsigned i = 0; i < 2048; ++i)
    if (!check(i)) {
      std::printf("failed at selection %u\n", i);
      return 1;
    }
  std::puts("2048 array selections");
}
