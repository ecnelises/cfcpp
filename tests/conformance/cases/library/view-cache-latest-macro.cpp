/* cf-test
purpose = "Expose the feature test macro in the ranges header."
clauses = ["range.cache.latest.overview"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
static_assert(__cpp_lib_ranges_cache_latest >= 202411L);
int main() { return 42; }
