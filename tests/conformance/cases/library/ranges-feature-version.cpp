/* cf-test
purpose = "The version header exposes the ranges feature-test value of the selected edition and the C++26 reserve hint."
clauses = ["support.limits.general", "ranges.syn"]
mode = "constexpr"
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_ranges == 202406L);
#elif __cplusplus >= 202302L
static_assert(__cpp_lib_ranges == 202302L);
#else
static_assert(__cpp_lib_ranges == 201911L);
#endif
#if __cplusplus >= 202603L
static_assert(__cpp_lib_ranges_reserve_hint == 202502L);
#elif defined(__cpp_lib_ranges_reserve_hint)
#error unexpected reserve hint feature
#endif
