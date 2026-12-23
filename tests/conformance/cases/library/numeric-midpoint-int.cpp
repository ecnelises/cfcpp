/* cf-test
purpose = "Round full-width integer midpoints toward the first argument."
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
using L = std::numeric_limits<long long>;
static_assert(std::midpoint(L::min(), L::max()) == -1);
static_assert(std::midpoint(L::max(), L::min()) == 0);
static_assert(std::midpoint<signed char>(-128, 127) == -1);
int main() { return std::midpoint(84, 0); }
