/* cf-test
purpose = "Keep the C23 version and special values out of cfloat before C++26."
clauses = ["cfloat.syn", "cmath.syn"]
mode = "constexpr"
years = [20, 23]
*/
#include <cfloat>
#if defined(__STDC_VERSION_FLOAT_H__) || defined(FLT_SNAN) || \
    defined(DBL_SNAN) || defined(LDBL_SNAN) || defined(INFINITY) || defined(NAN)
#error unexpected C23 macro
#endif
#include <cmath>
static_assert(INFINITY > FLT_MAX);
static_assert(NAN != NAN);
