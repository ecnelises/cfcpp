/* cf-test
purpose = "Preserve fixed-width floating subranks in vector math overloads."
clauses = ["simd.math", "simd.general", "stdfloat.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
#include <stdfloat>
namespace s = std::simd;
using F = s::vec<std::float32_t, 3>;
using D = s::vec<std::float64_t, 3>;
constexpr F x(4.f32);
constexpr D y(3.f64);
static_assert(std::same_as<decltype(std::sqrt(x)), F>);
static_assert(std::same_as<decltype(std::hypot(x, y)), D>);
static_assert(std::sqrt(x)[1] == 2.f32);
static_assert(std::hypot(x, y)[0] == 5.f64);
static_assert(std::isnormal(x)[1]);
static_assert(std::fma(x, 3.f32, 2.f32)[0] == 14.f32);
int main() { return int(std::fma(x, 3.f32, 2.f32)[0] * 3.f32); }
