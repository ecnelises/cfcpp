/* cf-test
purpose = "Recognize both cases of each supported suffix and round literals directly to the named format."
clauses = ["lex.fcon", "basic.extended.fp", "stdfloat.syn"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
#include <type_traits>
using F = std::float32_t;
using D = std::float64_t;
static_assert(std::is_same_v<F, decltype(1.f32)>);
static_assert(std::is_same_v<F, decltype(.5F32)>);
static_assert(std::is_same_v<D, decltype(1e+2f64)>);
static_assert(std::is_same_v<D, decltype(0X1p0F64)>);
static_assert(1.0000000596046447753906250000000001f32 == 0x1.000002p0F32);
static_assert(1.401'298'46e-4'5f32 == 0x1p-149F32);
static_assert(4.9406564584124654e-324f64 == 0x1p-1074F64);
static_assert(0x1.FF'FFFFp1F64 > 0x1.FF'FFFEp1f32);
constexpr int operator""_f32(long double) { return 42; }
int main() { return 1.0_f32; }
