/* cf-test
purpose = "Restore the negative sign after dividing a wide intermediate."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<ratio<-INTMAX_MAX, 15>, ratio<10 - INTMAX_MAX, 10>>;
static_assert(std::is_same_v<A, ratio<6 - INTMAX_MAX, 6>>);
