/* cf-test
purpose = "Reject division by a ratio representing zero."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_divide<ratio<1>, ratio<0>>; // cf-fail
