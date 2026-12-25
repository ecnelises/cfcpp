/* cf-test
purpose = "Expose the concat adaptor from C++26."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_concat = 202403 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
[cxx23]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int values[]{1, 2, 3};
auto v = std::views::concat(values, values); // cf-fail
static_assert(std::ranges::view<decltype(v)>);
