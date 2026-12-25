/* cf-test
purpose = "Restrict views::join_with to C++23 and later."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int a[][1]{{1}, {2}};
auto v = std::views::join_with(a, 0); // cf-fail
static_assert(std::ranges::input_range<decltype(v)>);
