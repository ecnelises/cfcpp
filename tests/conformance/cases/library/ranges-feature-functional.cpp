/* cf-test
purpose = "The functional header exposes the ranges feature-test value of the selected edition."
clauses = ["support.limits.general", "ranges.syn"]
mode = "constexpr"
*/
#include <functional>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_ranges == 202406L);
#elif __cplusplus >= 202302L
static_assert(__cpp_lib_ranges == 202302L);
#else
static_assert(__cpp_lib_ranges == 201911L);
#endif
