/* cf-test
purpose = "Deduce ternary calls from each vector position and keep all-vector lerp non-throwing."
clauses = ["simd.math"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<double, 4>;
constexpr V x(2.), y(3.), z(6.);
static_assert(noexcept(std::lerp(x, y, z)));
static_assert(std::lerp(2., y, 0.5)[1] == 2.5);
static_assert(std::hypot(2., 3., z)[0] == 7);
static_assert(std::hypot(x, 3., z)[1] == 7);
static_assert(std::fma(x, y, z)[2] == 12);
static_assert(std::fma(x, y, 6.)[2] == 12);
static_assert(std::fma(x, 3., z)[2] == 12);
static_assert(std::fma(2., y, z)[2] == 12);
static_assert(std::fma(x, 3., 6.)[2] == 12);
static_assert(std::fma(2., y, 6.)[2] == 12);
static_assert(std::fma(2., 3., z)[2] == 12);
int main() { return int(std::hypot(x, y, z)[2] * 6); }
