/* cf-test
purpose = "Normalize the result type of an addition."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<ratio<1, 3>, ratio<1, 6>>;
static_assert(std::is_same_v<A, ratio<1, 2>>);
