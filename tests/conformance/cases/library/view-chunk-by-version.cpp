/* cf-test
purpose = "Restrict chunk_by to C++23 and later."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
int a[]{1, 3, 2};
auto v = std::views::chunk_by(a, [](int x, int y) { return x < y; }); // cf-fail

static_assert(std::ranges::view<decltype(v)>);
