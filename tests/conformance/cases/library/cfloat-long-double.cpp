/* cf-test
purpose = "Match long double limits, exponent bounds and precision to numeric_limits."
clauses = ["cfloat.syn", "numeric.limits.members"]
mode = "constexpr"
*/
#include <cfloat>
#include <limits>
#include <type_traits>
using L = std::numeric_limits<long double>;
static_assert(FLT_RADIX == L::radix && LDBL_MANT_DIG == L::digits);
static_assert(LDBL_DIG == L::digits10 && LDBL_DECIMAL_DIG == L::max_digits10);
static_assert(LDBL_MIN_EXP == L::min_exponent &&
              LDBL_MAX_EXP == L::max_exponent);
static_assert(LDBL_MIN_10_EXP == L::min_exponent10 &&
              LDBL_MAX_10_EXP == L::max_exponent10);
static_assert(LDBL_MIN == L::min() && LDBL_MAX == L::max());
static_assert(LDBL_EPSILON == L::epsilon() && LDBL_TRUE_MIN == L::denorm_min());
static_assert(std::is_same_v<decltype(LDBL_MIN), long double>);
static_assert(std::is_same_v<decltype(LDBL_MAX), long double>);
static_assert(std::is_same_v<decltype(LDBL_EPSILON), long double>);
static_assert(std::is_same_v<decltype(LDBL_TRUE_MIN), long double>);
