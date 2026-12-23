/* cf-test
purpose = "Keep the orientation when halving a gap wider than the signed result type."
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
using L = std::numeric_limits<unsigned long long>;
static_assert(std::midpoint(0ull, L::max()) == L::max() / 2);
static_assert(std::midpoint(L::max(), 0ull) == L::max() / 2 + 1);
static_assert(std::midpoint<short>(32767, -32768) == 0);
int main() { return std::midpoint(45u, 38u); }
