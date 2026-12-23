/* cf-test
purpose = "Check both operands of a ratio comparison trait."
clauses = ["ratio.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
struct F {
  static constexpr int num = 1, den = 2;
};
static_assert(std::ratio_less_v<F, ratio<1>>); // cf-fail
