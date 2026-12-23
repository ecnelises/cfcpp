/* cf-test
purpose = "Use the const intmax_t type for static ratio members."
clauses = ["ratio.ratio"]
mode = "constexpr"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
static_assert(std::is_same_v<decltype(ratio<3>::num), const std::intmax_t>);
