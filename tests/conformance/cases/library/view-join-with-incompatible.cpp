/* cf-test
purpose = "Reject patterns with no common value type or common reference with the inner range."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
struct Item {};
template<class P> concept Join = requires(int (&a)[2][1], P &p) {
  std::views::join_with(a, p);
};
static_assert(!Join<Item> && !Join<Item[2]>);
static_assert(Join<short[1]>);
