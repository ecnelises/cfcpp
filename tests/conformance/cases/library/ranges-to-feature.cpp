/* cf-test
purpose = "Expose the ranges container conversion feature in the ranges header."
clauses = ["range.utility.conv.to"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_to_container = 202202}
*/
#include <ranges>
#include <vector>
#include <type_traits>
static_assert(__cpp_lib_ranges_to_container >= 202202L);
int main() { return 42; }
