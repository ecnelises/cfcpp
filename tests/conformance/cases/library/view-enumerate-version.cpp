/* cf-test
purpose = "Expose the enumerate adaptor from C++23."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int values[]{1, 2, 3};
auto v = std::views::enumerate(values); // cf-fail
static_assert(std::ranges::view<decltype(v)>);
