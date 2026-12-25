/* cf-test
purpose = "Expose the lazy-split adaptor from C++23."
clauses = ["ranges.syn"]
mode = "constexpr"
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int values[]{1, 2, 3};
auto v = std::views::lazy_split(values, 2); // cf-fail
static_assert(std::ranges::view<decltype(v)>);
