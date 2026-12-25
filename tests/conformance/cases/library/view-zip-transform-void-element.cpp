/* cf-test
purpose = "A projection returning void cannot supply the transformed reference type."
clauses = ["range.zip.transform.view"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int a[2]; auto z = std::views::zip_transform([](int) {}, a); // cf-fail
