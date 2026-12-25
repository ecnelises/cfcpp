/* cf-test
purpose = "Expose the slide adaptor from C++23."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_slide = 202202 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int values[]{1, 2, 3};
auto v = std::views::slide(values, 2); // cf-fail
static_assert(std::ranges::view<decltype(v)>);
