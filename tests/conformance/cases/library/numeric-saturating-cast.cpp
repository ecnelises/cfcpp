/* cf-test
purpose = "Clamp across signedness and width in both directions."
clauses = ["numeric.sat.cast"]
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
static_assert(std::saturating_cast<signed char>(255) == 127);
static_assert(std::saturating_cast<unsigned char>(-1ll) == 0);
static_assert(std::saturating_cast<long long>(~0ull) ==
              std::numeric_limits<long long>::max());
int main() { return std::saturating_cast<int>(42ull); }
