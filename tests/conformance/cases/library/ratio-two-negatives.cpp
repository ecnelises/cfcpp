/* cf-test
purpose = "Remove a common negative sign and reduce the ratio type."
clauses = ["ratio.ratio"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = ratio<-14, -21>;
static_assert(std::is_same_v<A::type, ratio<2, 3>>);
