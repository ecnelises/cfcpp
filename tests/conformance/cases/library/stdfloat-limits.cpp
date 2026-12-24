/* cf-test
purpose = "Describe the precision, exponent range and special encodings of the two fixed formats."
clauses = ["stdfloat.syn", "numeric.limits", "numeric.limits.members"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <bit>
#include <limits>
#include <stdfloat>
using A = std::numeric_limits<const std::float32_t>;
using B = std::numeric_limits<volatile std::float64_t>;
static_assert(A::is_specialized && B::is_iec559);
static_assert(A::digits == 24 && A::digits10 == 6 && A::max_digits10 == 9);
static_assert(B::digits == 53 && B::digits10 == 15 && B::max_digits10 == 17);
static_assert(A::min() == 0x1p-126f32 && B::min() == 0x1p-1022f64);
static_assert(A::max() == 0x1.fffffep127f32 &&
              B::max() == 0x1.fffffffffffffp1023f64);
static_assert(A::epsilon() == 0x1p-23f32 && B::epsilon() == 0x1p-52f64);
static_assert(A::denorm_min() == 0x1p-149f32 &&
              B::denorm_min() == 0x1p-1074f64);
static_assert(std::bit_cast<unsigned>(A::infinity()) == 0x7f800000u);
static_assert(std::bit_cast<unsigned long long>(B::infinity()) ==
              0x7ff0000000000000ull);
int main() {
  return A::quiet_NaN() != A::quiet_NaN() && B::lowest() == -B::max() ? 42 : 1;
}
