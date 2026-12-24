/* cf-test
purpose = "Reduce selected lanes with standard and user operations and handle empty selections."
clauses = ["simd.reductions", "simd.mask.reductions"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 5>;
using M = V::mask_type;
constexpr V x([](int i) { return i + 1; });
constexpr M m = x < 4;
static_assert(s::reduce(x) == 15);
static_assert(s::reduce(x, m) == 6);
static_assert(s::reduce(x, std::multiplies<>()) == 120);
static_assert(s::reduce(x, m, std::multiplies<>()) == 6);
static_assert(s::reduce(x, M(false), std::bit_and<>()) == -1);
static_assert(s::reduce_min(x, !m) == 4);
static_assert(s::reduce_max(x, m) == 3);
static_assert(s::reduce_min(x, M(false)) == std::numeric_limits<int>::max());
static_assert(s::reduce(13, false) == 0);
static_assert(s::reduce_max(1, false) == std::numeric_limits<int>::lowest());
static_assert(s::reduce(2, std::multiplies<>()) == 2);
int main() {
  return 7 * s::reduce(x, m, [](auto a, auto b) { return a + b; }, 0);
}
