/* cf-test
purpose = "The version header advertises join_with in C++23 and later."
clauses = ["ranges.syn"]
mode = "constexpr"
reference_requires = { __cpp_lib_ranges_join_with = 202202 }
[cxx20]
reference_requires = {}
*/
#include <version>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_ranges_join_with >= 202202L);
#elif defined(__cpp_lib_ranges_join_with)
#error unexpected join_with
#endif
