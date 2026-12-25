/* cf-test
purpose = "Make the zip adaptor available starting with C++23."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_zip = 202110 }
[cxx20]
mode = "diagnose"
code = "E.lookup.name"
reference_requires = {}
*/
#include <ranges>
static_assert(std::views::zip().size() == 0); // cf-fail
