/* cf-test
purpose = "Avoid overflowing the sum at the floating maximum and retain fractional halves."
clauses = ["numeric.ops.midpoint"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
using L = std::numeric_limits<double>;
static_assert(std::midpoint(L::max(), L::max()) == L::max());
static_assert(std::midpoint(L::min(), L::min()) == L::min());
static_assert(std::midpoint(1.25, 2.25) == 1.75);
int main() { return std::midpoint(1.5, 82.5); }
