/* cf-test
purpose = "A non-common middle base still permits sized sentinel differences if every segment is measured."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <cstddef>
#include <iterator>
#include <ranges>
struct Stop {
  int *p;
  friend bool operator==(int *i, Stop s) { return i == s.p; }
  friend std::ptrdiff_t operator-(int *i, Stop s) { return i - s.p; }
  friend std::ptrdiff_t operator-(Stop s, int *i) { return s.p - i; }
};
static_assert(std::sized_sentinel_for<Stop, int *>);
int main() {
  int a[]{20}, b[]{7}, c[]{22};
  auto r = std::ranges::subrange(b, Stop{b+1});
  auto s = std::ranges::subrange(c, Stop{c+1});
  auto v = std::views::concat(a, r, s);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  auto i = v.begin();
  if (v.end() - i != 3 || i - v.end() != -3) return 1;
  int n = *i++;
  if (v.end() - i != 2 || *i++ != 7 || v.end() - i != 1) return 2;
  return n + *i;
}
