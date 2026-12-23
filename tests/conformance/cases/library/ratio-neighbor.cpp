/* cf-test
purpose = "Order fractions whose cross products differ by exactly one."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less_v<ratio<INTMAX_MAX - 2, INTMAX_MAX - 1>,
                                ratio<INTMAX_MAX - 1, INTMAX_MAX>>);
