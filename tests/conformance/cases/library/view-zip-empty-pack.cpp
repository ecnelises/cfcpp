/* cf-test
purpose = "The zip_view type itself requires at least one view."
clauses = ["range.zip.view", "range.zip.overview"]
mode = "diagnose"
code = "E.template"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using Invalid = std::ranges::zip_view<>; // cf-fail
