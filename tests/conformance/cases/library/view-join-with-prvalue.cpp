/* cf-test
purpose = "Each prvalue inner range is cached until its last element has been read."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <array>
int main() {
  int rows[]{1, 3, 5};
  int calls = 0;
  auto produce = [&](int i) { ++calls; return std::array<int, 2>{i, i+1}; };
  auto v = rows | std::views::transform(produce) | std::views::join_with(9);
  static_assert(!std::ranges::range<const decltype(v)>);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  auto i = v.begin();
  if (calls != 1 || *i != 1 || *i != 1) return 1;
  int n = 0;
  for (; i != v.end(); ++i) n = 10 * n + *i;
  return calls == 3 && n == 12934956 ? 42 : 2;
}
