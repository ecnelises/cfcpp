/* cf-test
purpose = "Keep random access when only the final sentinel differs from the iterator type."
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
  int a[]{20}, b[]{11, 22};
  auto tail = std::ranges::subrange(b, Stop{b+2});
  auto v = std::views::concat(a, tail);
  static_assert(std::ranges::random_access_range<decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (v.end() - i != 3 || i - v.end() != -3) return 1;
  i += 3;
  if (i != v.end() || v.end() - i != 0) return 2;
  i -= 3;
  return *i + i[2];
}
