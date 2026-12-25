/* cf-test
purpose = "Reject a non-range argument."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
*/
#include <ranges>
auto v = std::views::enumerate(2); // cf-fail
