/* cf-test
purpose = "Keep the decimal conversion bound and subnormal macros available to the preprocessor."
clauses = ["cfloat.syn"]
mode = "constexpr"
*/
#include <float.h>
#if !defined(DECIMAL_DIG) || !defined(FLT_DECIMAL_DIG) || \
    !defined(DBL_DECIMAL_DIG) || !defined(LDBL_DECIMAL_DIG)
#error missing decimal precision
#endif
#if DECIMAL_DIG < FLT_DECIMAL_DIG || DECIMAL_DIG < DBL_DECIMAL_DIG || \
    DECIMAL_DIG < LDBL_DECIMAL_DIG
#error insufficient decimal precision
#endif
#if FLT_HAS_SUBNORM != 1 || DBL_HAS_SUBNORM != 1 || LDBL_HAS_SUBNORM != 1
#error subnormal values unavailable
#endif
static_assert(FLT_TRUE_MIN < FLT_MIN && DBL_TRUE_MIN < DBL_MIN);
static_assert(LDBL_TRUE_MIN > 0 && LDBL_TRUE_MIN < LDBL_MIN);
static_assert(FLT_EVAL_METHOD >= -1);
