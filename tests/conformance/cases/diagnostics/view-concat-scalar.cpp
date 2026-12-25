/* cf-test
purpose = "Reject a non-range among the arguments."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
int a[]{1};
auto v = std::views::concat(a, 7); // cf-fail
