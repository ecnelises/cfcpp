/* cf-test
purpose = "Reduce a zero product without retaining large denominators."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_multiply<ratio<0>, ratio<-INTMAX_MAX, INTMAX_MAX - 1>>;
static_assert(std::is_same_v<A, ratio<0>>);
