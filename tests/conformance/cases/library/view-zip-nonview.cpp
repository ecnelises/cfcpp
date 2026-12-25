/* cf-test
purpose = "Each zip_view template argument must be an input view."
clauses = ["range.zip.view"]
mode = "diagnose"
code = "E.template"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
using Invalid = std::ranges::zip_view<int[4]>; // cf-fail
