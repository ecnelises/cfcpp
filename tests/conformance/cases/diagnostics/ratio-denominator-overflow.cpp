/* cf-test
purpose = "Reject addition when the canonical denominator cannot be represented."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_add<ratio<1, INTMAX_MAX>, ratio<1, INTMAX_MAX - 1>>; // cf-fail
