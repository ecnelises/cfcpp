/* cf-test
purpose = "Default-initialized empty base and default-initialized single delimiter yield an empty view."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
using Rows = std::ranges::empty_view<std::ranges::single_view<int>>;
using Sep = std::ranges::single_view<int>;
using V = std::ranges::join_with_view<Rows, Sep>;
static_assert(std::default_initializable<V>);
static_assert(V{}.empty());
