/* cf-test
purpose = "Saturate at both unsigned endpoints including a full-width product."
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
using U = std::numeric_limits<unsigned long long>;
static_assert(std::saturating_add(U::max(), 1ull) == U::max());
static_assert(std::saturating_sub(0ull, 1ull) == 0);
static_assert(std::saturating_mul(U::max(), U::max()) == U::max());
int main() { return std::saturating_mul(21u, 2u); }
