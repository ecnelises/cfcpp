#include <cstdio>
#include <map>
#include <set>
#include <utility>

namespace {
struct Less {
  static inline int comparisons;
  bool operator()(int x, int y) const {
    ++comparisons;
    return x < y;
  }
};
constexpr int size = 4096;
int values[size];
std::pair<int, int> pairs[size];
} // namespace

// Implementation regression bounds, deliberately stronger than the
// standard's asymptotic complexity requirements. Count calls instead of
// timing a run, so the test is independent of host speed and CPU load.
int main() {
  for (int i = 0; i < size; ++i) {
    values[i] = 2 * i;
    pairs[i] = {i / 4, i};
  }
  Less::comparisons = 0;
  std::set<int, Less> keys(values, values + size);
  if (keys.size() != size || Less::comparisons > 3 * size)
    return 1;
  Less::comparisons = 0;
  std::multimap<int, int, Less> groups(pairs, pairs + size);
  if (groups.size() != size || Less::comparisons > 3 * size)
    return 2;
  Less::comparisons = 0;
  auto copy = keys;
  if (copy.size() != size || Less::comparisons > 3 * size)
    return 3;
  Less::comparisons = 0;
  for (int i = 0; i < size; ++i)
    keys.emplace_hint(keys.begin(), -i - 1);
  if (keys.size() != 2 * size || Less::comparisons > 4 * size)
    return 4;
  for (int i = 0; i < 2 * size; ++i) {
    Less::comparisons = 0;
    if (keys.contains(i) != (i % 2 == 0) || Less::comparisons > 64)
      return 5;
    Less::comparisons = 0;
    auto range = groups.equal_range(i / 8);
    if (range.first == groups.end() || range.first->second != 4 * (i / 8) ||
        Less::comparisons > 64)
      return 6;
  }
  std::puts("4096 sorted inputs and 8192 bound queries");
}
