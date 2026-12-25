/* cf-test
purpose = "Different value types with a common value yield a value on dereference."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int main() {
  short rows[][1]{{1}, {2}};
  int p[]{9};
  auto v = std::views::join_with(rows, p);
  static_assert(std::same_as<std::ranges::range_reference_t<decltype(v)>, int>);
  using It = decltype(v.begin());
  static_assert(std::same_as<typename It::iterator_category, std::input_iterator_tag>);
  int n = 0;
  for (int i : v) n += i;
  return n == 12 ? 42 : 1;
}
