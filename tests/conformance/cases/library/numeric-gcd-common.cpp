/* cf-test
purpose = "Preserve a narrow common type and take magnitudes before mixed-sign conversion."
clauses = ["numeric.ops.gcd","numeric.ops.lcm"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
static_assert(std::is_same_v<decltype(std::gcd((short)6, (short)5)), short>);
static_assert(std::gcd(-35, 14u) == 7);
int main() { return std::lcm(-6, 21u); }
