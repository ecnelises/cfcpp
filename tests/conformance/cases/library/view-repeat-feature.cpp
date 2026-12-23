/* cf-test
purpose = "The ranges header advertises the repeat feature test macro"
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#if __cpp_lib_ranges_repeat != 202207L
#error missing repeat support
#endif
int main() { return 42; }
