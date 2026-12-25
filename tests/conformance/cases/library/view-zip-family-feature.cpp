/* cf-test
purpose = "Report the zip and adjacent family and Cartesian product feature macros in both standard headers."
clauses = ["ranges.syn", "version.syn"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110, __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <version>
static_assert(__cpp_lib_ranges_zip == 202110L);
static_assert(__cpp_lib_ranges_cartesian_product == 202207L);
#include <ranges>
static_assert(__cpp_lib_ranges_zip == 202110L);
static_assert(__cpp_lib_ranges_cartesian_product == 202207L);
