/* cf-test
purpose = "Use the normalized type of one operation in another."
clauses = ["ratio.arithmetic"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using A = std::ratio_add<std::milli, std::micro>;
using B = std::ratio_divide<A, std::nano>;
static_assert(std::is_same_v<B, ratio<1001000>>);
