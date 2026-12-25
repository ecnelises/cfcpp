/* cf-test
purpose = "A zero-width projection needs an object result after decay."
clauses = ["range.adjacent.transform.overview"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
int a[]{1}; auto z = std::views::adjacent_transform<0>(a, []{}); // cf-fail
