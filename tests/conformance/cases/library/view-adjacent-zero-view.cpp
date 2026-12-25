/* cf-test
purpose = "The underlying adjacent_view template rejects zero width."
clauses = ["range.adjacent.view"]
mode = "diagnose"
code = "E.template"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using Invalid = std::ranges::adjacent_view<std::ranges::empty_view<int>, 0>; // cf-fail
