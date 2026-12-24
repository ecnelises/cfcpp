/* cf-test
purpose = "Report the supported debugging facilities in each edition without including their headers."
clauses = ["version.syn"]
mode = "run"
result = 42
*/
#include <version>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_stacktrace == 202011L &&
              __cpp_lib_formatters == 202302L);
#elif defined(__cpp_lib_stacktrace) || defined(__cpp_lib_formatters)
#error premature stacktrace features
#endif
#if __cplusplus >= 202603L
static_assert(__cpp_lib_debugging == 202403L &&
              __cpp_lib_hardened_basic_stacktrace == 202506L);
#elif defined(__cpp_lib_debugging) ||                                          \
    defined(__cpp_lib_hardened_basic_stacktrace)
#error premature debugging features
#endif
int main() { return 42; }
