/* cf-test
purpose = "Clamp addition and subtraction independently at the two signed extremes."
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
using L = std::numeric_limits<int>;
static_assert(std::saturating_add(L::max(), 2) == L::max());
static_assert(std::saturating_sub(L::min(), 5) == L::min());
int main() { return std::saturating_add(50, -8); }
