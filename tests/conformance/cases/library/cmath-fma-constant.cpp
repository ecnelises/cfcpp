/* cf-test
purpose = "Retain low product bits through cancellation in constant expressions."
clauses = ["cmath.syn", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <cmath>
static_assert(std::fma(0x1.0000000000001p0, 0x1.ffffffffffffep-1, -1.0) == -0x1p-104);
static_assert(std::fmaf(0x1.000002p0f, 0x1.fffffcp-1f, -1.f) == -0x1p-46f);
static_assert(std::fmal(4, 10, 2) == 42);
static_assert(std::fma(1., 0x1p-53, 1.) == 1.);
static_assert(std::fma(1., 0x1p-53, 0x1.0000000000001p0) == 0x1.0000000000002p0);
int main() { return 42; }
