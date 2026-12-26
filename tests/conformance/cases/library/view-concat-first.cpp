/* cf-test
purpose = "A non-common prefix suppresses reverse traversal even when all input iterators support random access."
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
  int a[]{20}, b[]{22};
  auto first = std::ranges::subrange(a, Stop{a+1});
  auto v = std::views::concat(first, b);
  static_assert(std::ranges::common_range<decltype(v)>);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  auto i = v.begin();
  auto j = i++;
  return j < i && i < v.end() ? *i + *j : 0;
}
