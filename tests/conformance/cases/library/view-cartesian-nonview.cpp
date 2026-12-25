/* cf-test
purpose = "The product view template requires a view for its first argument."
clauses = ["range.cartesian.view"]
mode = "diagnose"
code = "E.template"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
using Bad = std::ranges::cartesian_product_view<int[2]>; // cf-fail
