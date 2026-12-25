/* cf-test
purpose = "The repeating delimiter must be at least a forward range."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
#include <sstream>
template<class P> concept Join = requires(int (&a)[2][1], P &p) {
  std::views::join_with(a, p);
};
static_assert(!Join<std::ranges::istream_view<int>>);
static_assert(Join<int[1]>);
