/* cf-test
purpose = "With no ranges the adaptor produces an empty view of empty tuples."
clauses = ["range.zip.overview", "ranges.syn"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using Z = decltype(std::views::zip());
static_assert(std::same_as<Z, std::ranges::empty_view<std::tuple<>>>);
static_assert(std::views::zip().empty());
static_assert(std::ranges::borrowed_range<Z>);
