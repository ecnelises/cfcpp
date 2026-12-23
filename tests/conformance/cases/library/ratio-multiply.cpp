/* cf-test
purpose = "Reduce a product by cancellation."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_multiply<ratio<1, 3>, ratio<3, 2>>;
static_assert(A::den == 2 && A::num == 1);
