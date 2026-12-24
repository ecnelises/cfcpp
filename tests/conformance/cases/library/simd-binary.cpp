/* cf-test
purpose = "Broadcast scalars into arithmetic, comparison and compound assignment operators."
clauses = ["simd.overview", "simd.ctor", "simd.binary", "simd.cassign", "simd.comparison", "simd.subscr"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
using M = V::mask_type;
static_assert(V::size() == 4);
static_assert(std::is_trivially_copyable_v<V>);
static_assert(std::same_as<M, s::mask<int, 4>>);
constexpr V v([](auto i) { return int(i) + 1; });
static_assert(v[2] == 3);
static_assert((v + 2)[0] == 3);
static_assert((v * 2 == 4).to_ullong() == 2);
int main() {
  V x = v * 2 + 1;
  x += 3;
  x <<= 1;
  return x[0] + x[2] + x[1] - 6;
}
