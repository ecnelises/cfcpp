/* cf-test
purpose = "Move the denominator sign when dividing by a negative fraction."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_divide<ratio<1, 3>, ratio<-2, 3>>;
static_assert(std::is_same_v<A, ratio<-1, 2>>);
