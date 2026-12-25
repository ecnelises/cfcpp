/* cf-test
purpose = "A chunk width must be convertible to the difference type."
clauses = ["range.chunk.overview", "range.chunk.view.fwd"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
*/
#include <ranges>
int a[]{1,2};
auto bad = std::views::chunk(a, nullptr); // cf-fail
