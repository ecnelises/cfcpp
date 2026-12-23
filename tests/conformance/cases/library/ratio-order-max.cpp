/* cf-test
purpose = "Compare two fractions whose cross products would exceed intmax_t."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_greater_v<ratio<INTMAX_MAX, INTMAX_MAX - 1>,
                                   ratio<INTMAX_MAX - 1, INTMAX_MAX>>);
