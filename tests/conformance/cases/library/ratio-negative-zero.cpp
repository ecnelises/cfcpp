/* cf-test
purpose = "Compare a negative value and zero in both directions."
clauses = ["ratio.comparison"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::ratio_less<ratio<-1>, ratio<0>>{}());
static_assert(std::ratio_greater<ratio<0>, ratio<-1>>::value);
