#include <algorithm>
#include <cstdio>

// Compare each possible order statistic with independent integer
// histograms. Also check both partition inequalities and preservation
// of every occurrence, without relying on incidental element order.
unsigned state = 0x77ac125du;
int sample(int mode, int i, int n) {
  state = state * 1664525u + 1013904223u;
  switch (mode) {
  case 0:
    return i;
  case 1:
    return n - i;
  case 2:
    return (i + n / 3) % n;
  case 3:
    return (state >> 9) % 5;
  default:
    return (state >> 9) % 257;
  }
}
bool verify(const int *source, int n, int rank, int expected) {
  int work[128];
  int counts[257]{};
  for (int i = 0; i < n; ++i) {
    work[i] = source[i];
    ++counts[work[i]];
  }
  auto p = std::ranges::nth_element(work, work + rank, work + n);
  if (p != work + n || work[rank] != expected)
    return false;
  for (int i = 0; i < n; ++i) {
    if (i < rank && work[i] > expected)
      return false;
    if (i > rank && work[i] < expected)
      return false;
    if (work[i] < 0 || work[i] > 256 || --counts[work[i]] < 0)
      return false;
  }
  return true;
}
int main() {
  int source[128];
  int total = 0;
  for (int n = 1; n <= 128; ++n) {
    for (int mode = 0; mode < 5; ++mode) {
      int frequency[257]{};
      for (int i = 0; i < n; ++i) {
        source[i] = sample(mode, i, n);
        ++frequency[source[i]];
      }
      int rank = 0;
      for (int value = 0; value < 257; ++value) {
        for (int k = 0; k < frequency[value]; ++k) {
          if (!verify(source, n, rank, value)) {
            std::printf("selection mismatch: %d %d %d\n", n, mode, rank);
            return 1;
          }
          ++rank;
          ++total;
        }
      }
    }
  }
  std::printf("%d selections\n", total);
}
