/* cf-test
purpose = "A non-common sentinel measures the remaining number of elements."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator", "range.enumerate.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <cstddef>
#include <iterator>
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
struct Stop {
  P *p;
  friend bool operator==(P *i, Stop s) { return i == s.p; }
  friend std::ptrdiff_t operator-(P *i, Stop s) { return i - s.p; }
  friend std::ptrdiff_t operator-(Stop s, P *i) { return s.p - i; }
};
static_assert(std::sized_sentinel_for<Stop, P *>);
int main() {
  P a[]{{20, 0}, {21, 0}};
  auto v = std::ranges::subrange(a, Stop{a + 2}) | std::views::enumerate;
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (i - v.end() != -2 || v.end() - i != 2 || v.end().base().p != a + 2) return 1;
  int n = 0;
  for (; i != v.end(); ++i) {
    auto [k, x] = *i;
    n += x.first + k;
  }
  return i.index() == 2 ? n : 0;
}
