/* cf-test
purpose = "Enumerate all positions of short sequences, then walk backward from each end."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
#include <tuple>
int main() {
  int a[]{11, 12, 13, 14, 15, 16, 17};
  for (int n = 0; n <= 7; ++n) {
    auto v = std::ranges::subrange(a, a+n) | std::views::enumerate;
    auto e = v.end();
    auto start = v.begin();
    if (e.index() != n || e - start != n) return 1;
    for (int i = 0; i < n; ++i) {
      auto [k, x] = start[i];
      if (k != i || &x != a+i || (e - i).index() != n-i) return 2;
    }
    for (int i = n; i > 0; --i) {
      auto [k, x] = *--e;
      if (k != i-1 || x != i+10 || e.index() != k) return 3;
    }
    if (e != start) return 4;
  }
  return 42;
}
