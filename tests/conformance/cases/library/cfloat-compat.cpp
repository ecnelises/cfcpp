/* cf-test
purpose = "Keep the legacy macros visible with cmath first and the C compatibility headers last."
clauses = ["cfloat.syn", "depr.c.macros", "cmath.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cmath>
constexpr auto positive = INFINITY;
constexpr auto quiet = NAN;
#include <cfloat>
#include <math.h>
#include <float.h>
static_assert(FLT_HAS_SUBNORM && DBL_HAS_SUBNORM && LDBL_HAS_SUBNORM);
static_assert(DECIMAL_DIG >= LDBL_DECIMAL_DIG);
int main() {
  if (positive != INFINITY || !std::isnan(quiet) || !std::isnan(NAN))
    return 1;
  if (!std::isnan(FLT_SNAN) || !std::isnan(DBL_SNAN) || !std::isnan(LDBL_SNAN))
    return 2;
  return 42;
}
