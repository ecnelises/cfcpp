/* cf-test
purpose = "Run bidirectional traversal through a delimiter in constant evaluation."
clauses = ["range.join.with.overview", "range.join.with.iterator"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
constexpr bool test() {
  int a[][2]{{1, 2}, {4, 5}};
  auto v = a | std::views::join_with(3);
  auto i = v.end();
  int n = 0;
  while (i != v.begin()) n = n * 10 + *--i;
  return n == 54321;
}
static_assert(test());
