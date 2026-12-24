/* cf-test
purpose = "Keep bit 63 and the highest lane of a mask and expose the supported widths through traits."
clauses = ["simd.mask.ctor", "simd.mask.reductions", "simd.traits", "simd.overview", "simd.mask.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<unsigned, 64>;
using M = V::mask_type;
static_assert(std::is_trivially_copyable_v<M> &&
              std::is_trivially_copyable_v<V>);
static_assert(!std::is_default_constructible_v<s::vec<int, 0>>);
static_assert(!std::is_default_constructible_v<s::vec<int, 65>>);
static_assert(!std::is_destructible_v<s::vec<bool, 4>>);
static_assert(!std::is_default_constructible_v<s::vec<const int, 1>>);
static_assert(!std::is_default_constructible_v<s::vec<long double, 3>>);
static_assert(V::size == 64 && M::size() == 64);
static_assert(s::alignment_v<V> >= alignof(unsigned));
constexpr M k(0x8000000000000020ULL);
static_assert(k[5] && k[63] && !k[62]);
static_assert(s::reduce_count(!k) == 62);
static_assert(s::reduce_max_index(k) == 63 && s::reduce_min_index(k) == 5);
static_assert(k.to_bitset().to_ullong() == k.to_ullong());
static_assert(s::all_of(k | !k) && s::none_of(k & !k));
int main() {
  V x(21u);
  return int(s::reduce(x, k));
}
