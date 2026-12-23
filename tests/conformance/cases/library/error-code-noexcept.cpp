/* cf-test
purpose = "Default and explicit value construction have non-throwing specifications."
clauses = ["syserr.errcode.constructors","syserr.errcondition.constructors"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
#include <type_traits>
static_assert(std::is_nothrow_default_constructible_v<std::error_code>);
static_assert(std::is_nothrow_default_constructible_v<std::error_condition>);
static_assert(std::is_nothrow_constructible_v<std::error_code, int,
                                              const std::error_category &>);
int main() { return 42; }
