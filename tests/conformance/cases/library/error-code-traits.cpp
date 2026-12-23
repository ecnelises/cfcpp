/* cf-test
purpose = "Only the condition conversion trait is enabled for errc."
clauses = ["system.error.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <type_traits>
static_assert(std::is_error_condition_enum_v<std::errc>);
static_assert(!std::is_error_code_enum_v<std::errc>);
static_assert(!std::is_error_condition_enum_v<int>);
static_assert(!std::is_convertible_v<std::errc, std::error_code>);
static_assert(std::is_convertible_v<std::errc, std::error_condition>);
int main() { return 42; }
