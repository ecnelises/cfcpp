/* cf-test
purpose = "Preserve forward iteration over a non-common inner range."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <iterator>
int main() {
  int a[]{1, 2}, b[]{3, 4};
  auto x = std::ranges::subrange(std::counted_iterator(a, 2), std::default_sentinel);
  auto y = std::ranges::subrange(std::counted_iterator(b, 2), std::default_sentinel);
  decltype(x) rows[]{x, y};
  auto v = std::views::join(rows);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  int n = 0;
  for (int i : v) n = 10 * n + i;
  return n == 1234 ? 42 : 1;
}
