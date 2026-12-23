/* cf-test
purpose = "Report mathematical feature-test macros through version."
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_constexpr_cmath >= 202306L);
#elif __cplusplus >= 202302L
static_assert(__cpp_lib_constexpr_cmath >= 202202L);
#endif
static_assert(__cpp_lib_hypot >= 201603L && __cpp_lib_interpolate >= 201902L);
static_assert(__cpp_lib_math_constants >= 201907L);
int main() { return 42; }
