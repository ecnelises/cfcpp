/* cf-test
purpose = "Clamp a signed minimum divided by minus one and truncate ordinary quotients."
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
static_assert(std::saturating_div(L::min(), -1ll) == L::max());
static_assert(std::saturating_div(-19, 3) == -6);
int main() { return std::saturating_div(85, 2); }
