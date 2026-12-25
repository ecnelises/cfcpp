/* cf-test
purpose = "A void binary predicate cannot be passed to the chunk adaptor."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int a[]{1, 2};
auto v = std::views::chunk_by(a, [](int, int) {}); // cf-fail
