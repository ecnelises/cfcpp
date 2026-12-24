/* cf-test
purpose = "Use representable constants, narrow results, index vectors and rebind element types."
clauses = ["simd.traits", "simd.ctor", "simd.unary", "simd.binary", "simd.mask.subscr"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<unsigned char, 5>;
using M = V::mask_type;
static_assert(!std::is_convertible_v<int, V>);
static_assert(std::is_convertible_v<decltype(std::cw<252>), V>);
static_assert(!std::is_convertible_v<decltype(std::cw<256>), V>);
constexpr V a(std::cw<252>);
constexpr V b = a + std::cw<5>;
static_assert(b[0] == 1);
static_assert((a >> 2)[3] == 63);
static_assert((~a)[4] == 3);
constexpr M m(12u);
constexpr s::vec<int, 2> idx([](auto i) { return 2 * i; });
static_assert(m[idx].to_ullong() == 2);
static_assert(a[idx].size() == 2);
static_assert(std::same_as<s::resize_t<2, M>, s::mask<unsigned char, 2>>);
static_assert(std::same_as<s::rebind_t<int, M>, s::mask<int, 5>>);
static_assert(std::same_as<s::rebind_t<float, V>, s::vec<float, 5>>);
int main() { return 42; }
