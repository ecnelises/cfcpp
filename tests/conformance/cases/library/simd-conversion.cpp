/* cf-test
purpose = "Require explicit lossy vector conversions and explicit mask conversions across element sizes."
clauses = ["simd.ctor", "simd.mask.conv", "simd.mask.unary"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<int, 4>;
using M = V::mask_type;
using F = s::vec<float, 4>;
static_assert(!std::is_convertible_v<V, F>);
static_assert(std::is_constructible_v<F, V>);
static_assert(std::is_convertible_v<F, s::vec<double, 4>>);
static_assert(std::is_convertible_v<M, V>);
static_assert(!std::is_convertible_v<M, s::vec<double, 4>>);
static_assert(std::is_constructible_v<s::vec<double, 4>, M>);
constexpr M a(6u);
constexpr V x = a;
static_assert(x[0] == 0 && x[1] == 1);
constexpr s::basic_vec k(a);
static_assert(k[1] == 1);
static_assert((-a)[2] == -1);
static_assert((~a)[2] == -2);
constexpr s::vec<double, 4> d(a);
static_assert(d[1] == 1.);
int main() { return 42; }
