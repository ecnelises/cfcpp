/* cf-test
purpose = "A non-range does not satisfy the adaptor constraints."
clauses = ["range.zip.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
auto z = std::views::zip(42); // cf-fail
