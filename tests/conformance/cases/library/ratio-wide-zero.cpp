/* cf-test
purpose = "Reduce a difference of equal large fractions to zero over one."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_subtract<ratio<INTMAX_MAX, INTMAX_MAX - 1>,
                              ratio<INTMAX_MAX, INTMAX_MAX - 1>>;
static_assert(std::is_same_v<A, ratio<0>>);
