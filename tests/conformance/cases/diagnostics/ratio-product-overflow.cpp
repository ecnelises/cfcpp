/* cf-test
purpose = "Reject a product with an irreducible overflowing numerator."
clauses = ["ratio.arithmetic"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
using R = std::ratio_multiply<ratio<INTMAX_MAX>, ratio<2>>; // cf-fail
