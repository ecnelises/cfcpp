/* cf-test
purpose = "With no inputs the Cartesian product contains exactly one empty tuple."
clauses = ["range.cartesian.overview"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
static_assert(std::same_as<decltype(std::views::cartesian_product()),
                           std::ranges::single_view<std::tuple<>>>);
static_assert(std::views::cartesian_product().size() == 1);
static_assert(std::views::cartesian_product().front() == std::tuple<>{});
