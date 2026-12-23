/* cf-test
purpose = "Obtain a negative reduced difference."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_subtract<ratio<1, 3>, ratio<5, 6>>;
static_assert(A::num == -1 && A::den == 2);
