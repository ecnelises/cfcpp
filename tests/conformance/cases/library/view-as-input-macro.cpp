/* cf-test
purpose = "Check availability through the ranges feature macro."
clauses = ["range.as.input.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
static_assert(__cpp_lib_ranges_as_input >= 202502L);
int main() { return 42; }
