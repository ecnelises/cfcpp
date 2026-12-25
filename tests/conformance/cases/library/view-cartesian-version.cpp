/* cf-test
purpose = "The Cartesian product and its feature macro become available in C++23."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
static_assert(std::views::cartesian_product().size() == 1); // cf-fail
static_assert(__cpp_lib_ranges_cartesian_product == 202207L);
