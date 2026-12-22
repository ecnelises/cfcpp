/* cf-test
purpose = "The version header advertises expected and the monadic API starting in C++23."
clauses = ["version.syn"]
mode = "constexpr"
*/
#include <version>
#if __cplusplus >= 202302L
static_assert(__cpp_lib_expected >= 202211L);
#else
#ifdef __cpp_lib_expected
static_assert(false);
#endif
static_assert(true);
#endif
