/* cf-test
purpose = "Divide equal-magnitude fractions of opposite signs with full-width components."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_divide<ratio<INTMAX_MAX, INTMAX_MAX - 2>,
                            ratio<-INTMAX_MAX, INTMAX_MAX - 2>>;
static_assert(std::is_same_v<A, ratio<-1>>);
