/* cf-test
purpose = "Compare two negative ratios in increasing numerical order."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(!std::ratio_greater_v<ratio<-2, 5>, ratio<-1, 4>>);
