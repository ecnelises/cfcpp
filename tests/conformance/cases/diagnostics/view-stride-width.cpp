/* cf-test
purpose = "A string is not convertible to the stride difference type."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
int a[]{1, 2};
auto bad = std::views::stride(a, "2"); // cf-fail
