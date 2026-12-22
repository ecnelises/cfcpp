/* cf-test
purpose = "Floating limits expose the precision, exponent range and subnormal spacing of IEEE binary32 and binary64."
clauses = ["numeric.limits.members"]
mode = "constexpr"
*/
#include <limits>
#include <cfloat>
using F = std::numeric_limits<float>;
using D = std::numeric_limits<double>;
static_assert(F::digits == FLT_MANT_DIG && D::digits == DBL_MANT_DIG);
static_assert(F::max() == FLT_MAX && D::min() == DBL_MIN);
static_assert(F::max_exponent == FLT_MAX_EXP && D::min_exponent == DBL_MIN_EXP);
static_assert(F::denorm_min() > 0 && F::denorm_min() < F::min());
static_assert(D::epsilon() == 0x1p-52 && D::lowest() == -DBL_MAX);
static_assert(D::round_style == std::round_to_nearest);
static_assert(D::infinity() > D::max());
