/* cf-test
purpose = "A non-common inner range limits the joined iterator to forward traversal."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int a[]{1, 2}, b[]{3, 4};
  auto first = std::ranges::subrange(std::counted_iterator(a, 2), std::default_sentinel);
  auto second = std::ranges::subrange(std::counted_iterator(b, 2), std::default_sentinel);
  decltype(first) rows[]{first, second};
  auto v = rows | std::views::join_with(5);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  int n = 0;
  for (int x : v) n += x;
  return n == 15 ? 42 : 1;
}
