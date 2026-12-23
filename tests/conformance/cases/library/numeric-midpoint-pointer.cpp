/* cf-test
purpose = "Round an odd displacement in both directions with a past-the-end pointer."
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
constexpr int a[5] = {1, 2, 42, 4, 5};
static_assert(std::midpoint(a + 5, a) == a + 3);
static_assert(std::midpoint(a, a + 5) == a + 2);
int main() { return *std::midpoint(a, a + 5); }
