/* cf-test
purpose = "Compare a distinct outer sentinel to both const and non-const iterators."
clauses = ["range.join.with.overview", "range.join.with.sentinel"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <iterator>
int main() {
  int a[][2]{{1, 2}, {3, 4}};
  auto rows = std::ranges::subrange(std::counted_iterator(a, 2), std::default_sentinel);
  auto v = rows | std::views::join_with(9);
  static_assert(!std::ranges::common_range<decltype(v)>);
  const auto &cv = v;
  decltype(cv.end()) last = v.end();
  auto i = v.begin();
  int n = 0;
  while (i != last) n += *i++;
  return n == 19 && last == i ? 42 : 1;
}
