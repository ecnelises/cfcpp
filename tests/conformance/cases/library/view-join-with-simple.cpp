/* cf-test
purpose = "Const and mutable begin are identical for simple base and pattern views."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int a[][2]{{1, 2}, {4, 5}};
int p[]{3};
using V = decltype(std::views::join_with(a, p));
static_assert(std::same_as<std::ranges::iterator_t<V>, std::ranges::iterator_t<const V>>);
static_assert(std::same_as<std::ranges::sentinel_t<V>, std::ranges::sentinel_t<const V>>);
