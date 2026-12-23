/* cf-test
purpose = "Diagnose a sum whose canonical numerator exceeds intmax_t."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_add<ratio<INTMAX_MAX>, ratio<1>>; // cf-fail
