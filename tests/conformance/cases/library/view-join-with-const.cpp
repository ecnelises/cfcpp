/* cf-test
purpose = "Convert iterators at the inner and delimiter positions to the const view."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  int rows[][1]{{1}, {3}};
  auto v = rows | std::views::join_with(2);
  const auto &cv = v;
  using C = decltype(cv.begin());
  static_assert(std::same_as<std::ranges::range_reference_t<decltype(cv)>, const int &>);
  auto i = v.begin();
  C first(i);
  ++i;
  C gap = i;
  return *first == 1 && *gap == 2 && *++gap == 3 && ++gap == cv.end() ? 42 : 1;
}
