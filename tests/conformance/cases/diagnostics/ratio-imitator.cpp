/* cf-test
purpose = "Require a ratio specialization even for a class with num and den."
clauses = ["ratio.general"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <ratio>
#include <type_traits>
#include <cstdint>
using std::ratio;
struct F {
  static constexpr int num = 1, den = 1;
};
using R = std::ratio_add<ratio<1>, F>; // cf-fail
