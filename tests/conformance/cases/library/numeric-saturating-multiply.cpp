/* cf-test
purpose = "Saturate signed multiplication even when the full product exceeds a word."
clauses = ["numeric.sat.func"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_saturation_arithmetic = 202603}
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
using L = std::numeric_limits<long long>;
static_assert(std::saturating_mul(L::min(), -1ll) == L::max());
static_assert(std::saturating_mul(L::min(), 2ll) == L::min());
static_assert(std::saturating_mul(L::min(), 0ll) == 0);
int main() { return std::saturating_mul(-7, -6); }
