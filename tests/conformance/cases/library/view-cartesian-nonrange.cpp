/* cf-test
purpose = "The first argument of the product adaptor must be an input range."
clauses = ["range.cartesian.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
auto bad = std::views::cartesian_product(1); // cf-fail
