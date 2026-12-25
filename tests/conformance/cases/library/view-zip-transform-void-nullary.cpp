/* cf-test
purpose = "A nullary projection returning void cannot supply an empty view element type."
clauses = ["range.zip.transform.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
auto z = std::views::zip_transform([] {}); // cf-fail
