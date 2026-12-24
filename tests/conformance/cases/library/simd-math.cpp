/* cf-test
purpose = "Broadcast scalar operands, classify lanes and return signed vector magnitudes."
clauses = ["simd.math"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
using V = s::vec<float, 3>;
constexpr V x(3.f), y(4.f);
constexpr auto a = std::hypot(x, y);
static_assert(a[1] == 5);
static_assert(std::pow(2.f, x)[1] == 8);
static_assert(std::pow(x, 2.f)[0] == 9);
static_assert(std::sqrt(y)[2] == 2);
static_assert(std::isfinite(x).to_ullong() == 7);
static_assert(std::isless(x, y).to_ullong() == 7);
static_assert(std::abs(s::vec<int, 3>(-42))[2] == 42);
int main() { return int(std::llrint(x)[1]) + 39; }
