/* cf-test
purpose = "Divide zero by a large nonzero negative value."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_divide<ratio<0>, ratio<-INTMAX_MAX, INTMAX_MAX - 1>>;
static_assert(std::is_same_v<A, ratio<0>>);
