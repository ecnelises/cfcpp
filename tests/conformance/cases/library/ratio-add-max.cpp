/* cf-test
purpose = "Reduce an addition even when the unreduced numerator exceeds INTMAX_MAX."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<ratio<INTMAX_MAX, 2>, ratio<INTMAX_MAX, 2>>;
static_assert(std::is_same_v<A, ratio<INTMAX_MAX>>);
