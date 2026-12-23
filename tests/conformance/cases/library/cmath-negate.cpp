/* cf-test
purpose = "Negate a non-finite constant without diagnosing arithmetic overflow."
clauses = ["expr.unary.op", "expr.const", "numeric.limits.members"]
mode = "run"
result = 42
hosted = true
*/
#include <limits>
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double minus = -infinity;
static_assert(minus < 0);
static_assert(-minus == infinity);
constexpr float nan = -std::numeric_limits<float>::quiet_NaN();
static_assert(nan != nan);
int main() { return 42; }
