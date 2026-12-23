/* cf-test
purpose = "Preserve equal subnormals, large opposite signs, and the sign of two negative zeros."
clauses = ["numeric.ops.midpoint","bit.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <bit>
using L = std::numeric_limits<double>;
constexpr double tiny = L::denorm_min();
constexpr double big = L::max();
static_assert(std::midpoint(tiny, tiny) == tiny);
static_assert(std::midpoint(-big, big) == 0);
static_assert(std::midpoint(big, tiny) == big / 2);
static_assert(std::midpoint(-tiny, big) == big / 2);
int main() {
  double zero = -0.0;
  return std::bit_cast<unsigned long long>(std::midpoint(zero, zero)) ==
                 (1ull << 63)
             ? 42
             : 1;
}
