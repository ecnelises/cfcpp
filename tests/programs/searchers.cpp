// Exhaust the binary alphabet for every pattern of length at most six
// against every text of length at most eight, including empty sequences.
// The oracle operates on the original bit fields, independent of iterators.
#include <cstdio>
#include <functional>

struct Collision {
  std::size_t operator()(int) const noexcept { return 0; }
};

int position(int text, int n, int pattern, int m) {
  int mask = (1 << m) - 1;
  for (int i = 0; i + m <= n; ++i)
    if (((text >> i) & mask) == pattern)
      return i;
  return n;
}

template <class Searcher>
bool agrees(const Searcher &searcher, int *text, int n, int offset, int m) {
  auto match = searcher(text, text + n);
  int end = offset == n ? n : offset + m;
  return match.first == text + offset && match.second == text + end;
}

int main() {
  int pattern[6]{}, text[8]{};
  int pairs = 0;
  for (int m = 0; m <= 6; ++m)
    for (int bits = 0; bits < (1 << m); ++bits) {
      for (int j = 0; j < m; ++j)
        pattern[j] = (bits >> j) & 1;
      std::default_searcher basic(pattern, pattern + m);
      std::boyer_moore_searcher bm(pattern, pattern + m);
      std::boyer_moore_horspool_searcher bmh(pattern, pattern + m);
      std::boyer_moore_searcher collision(pattern, pattern + m, Collision{});
      std::boyer_moore_horspool_searcher short_step(pattern, pattern + m,
                                                    Collision{});
      for (int n = 0; n <= 8; ++n)
        for (int word = 0; word < (1 << n); ++word) {
          for (int i = 0; i < n; ++i)
            text[i] = (word >> i) & 1;
          int offset = position(word, n, bits, m);
          if (!agrees(basic, text, n, offset, m) ||
              !agrees(bm, text, n, offset, m) ||
              !agrees(bmh, text, n, offset, m) ||
              !agrees(collision, text, n, offset, m) ||
              !agrees(short_step, text, n, offset, m)) {
            std::printf("text %d length %d pattern %d length %d expected %d\n",
                        word, n, bits, m, offset);
            return 1;
          }
          ++pairs;
        }
    }
  std::printf("%d pairs\n", pairs);
  return 0;
}
