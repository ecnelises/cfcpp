/* cf-test
purpose = "Expose the specified integer and character pointer observer types."
clauses = ["support.srcloc.obs"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#include <cstdint>
#include <type_traits>
static_assert(std::is_same_v<decltype(L{}.line()), std::uint_least32_t>);
static_assert(std::is_same_v<decltype(L{}.column()), std::uint_least32_t>);
static_assert(std::is_same_v<decltype(L{}.file_name()), const char *>);
static_assert(std::is_same_v<decltype(L{}.function_name()), const char *>);
int main() { return 42; }
