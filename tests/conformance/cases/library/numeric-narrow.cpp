/* cf-test
purpose = "Keep the narrow integer common type and avoid negating the smaller input type."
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
static_assert(
    std::is_same_v<decltype(std::lcm((unsigned char)6, (unsigned char)14)),
                   unsigned char>);
static_assert(std::gcd(-2147483648ll, (unsigned long long)42) == 2);
int main() { return std::lcm<signed char, signed char>(-6, 14); }
