/* cf-test
purpose = "Reject a join_with call on a flat array."
clauses = ["range.join.with.overview", "range.join.with.view"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
*/
#include <ranges>
int a[]{1, 2};
auto v = std::views::join_with(a, 0); // cf-fail
