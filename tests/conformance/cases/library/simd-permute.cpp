/* cf-test
purpose = "Reorder elements statically and dynamically and compress and expand selected lanes in order."
clauses = ["simd.permute.static", "simd.permute.dynamic", "simd.permute.mask"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 5>;
constexpr V x([](int i) { return i + 1; });
constexpr auto y = s::permute(x, [](int i, int n) { return n - 1 - i; });
static_assert(y[1] == 4 && y[4] == 1);
constexpr auto z = s::permute<7>(x, [](int i) {
  return i == 0 ? s::uninit_element : i == 6 ? s::zero_element : i - 1;
});
static_assert(z[1] == 1 && z[5] == 5 && z[6] == 0);
constexpr auto k = (x % 2) == 1;
constexpr auto a = s::compress(x, k, -1);
static_assert(a[0] == 1 && a[1] == 3 && a[2] == 5 && a[3] == -1);
constexpr auto b = s::expand(a, k, V(7));
static_assert(b[1] == 7 && b[2] == 3);
constexpr auto m = s::compress(x > 3, k);
static_assert(m.to_ullong() == 4);
static_assert(s::expand(m, k).to_ullong() == 16);
constexpr auto c = s::permute<3>(k, [](int i) { return i + 1; });
static_assert(c.to_ullong() == 2);
int main() { return s::permute(b, x - 1)[3] * 6; }
