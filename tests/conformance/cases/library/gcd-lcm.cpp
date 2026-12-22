/* cf-test
purpose = "Gcd and lcm use absolute values and specify results for zero operands."
clauses = ["numeric.ops.gcd","numeric.ops.lcm"]
mode = "constexpr"
*/
#include <numeric>
static_assert(std::gcd(0, 0) == 0);
static_assert(std::gcd(-15, 10) == 5);
static_assert(std::lcm(-15, 10) == 30);
static_assert(std::lcm(42, 0) == 0);
