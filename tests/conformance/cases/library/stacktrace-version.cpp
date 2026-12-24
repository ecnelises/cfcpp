/* cf-test
purpose = "Publish stacktrace, formatter and hardening macros in their respective language editions."
clauses = ["stacktrace.syn", "version.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <stacktrace>
static_assert(__cpp_lib_stacktrace == 202011L &&
              __cpp_lib_formatters == 202302L);
#if __cplusplus >= 202603L
static_assert(__cpp_lib_hardened_basic_stacktrace == 202506L);
#elif defined(__cpp_lib_hardened_basic_stacktrace)
#error premature hardening feature macro
#endif
int main() { return 42; }
