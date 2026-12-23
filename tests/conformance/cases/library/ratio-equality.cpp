/* cf-test
purpose = "Compare numerically equal noncanonical ratio types."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_equal_v<ratio<10, 15>, ratio<-2, -3>>);
