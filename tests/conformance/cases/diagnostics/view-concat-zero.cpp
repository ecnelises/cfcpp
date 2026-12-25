/* cf-test
purpose = "Reject a concatenation with no base ranges."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
auto v = std::views::concat(); // cf-fail
