/* cf-test
purpose = "A scalar element is not an inner input range."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
template<class R> concept Join = requires(R &r) {
  std::views::join_with(r, 1);
};
static_assert(!Join<int[2]>);
static_assert(Join<int[2][1]>);
