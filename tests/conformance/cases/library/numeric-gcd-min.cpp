/* cf-test
purpose = "Represent the magnitude of a signed minimum in its unsigned common type."
clauses = ["numeric.ops.gcd","numeric.ops.lcm"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
using S = std::numeric_limits<long long>;
using U = std::numeric_limits<unsigned long long>;
static_assert(std::gcd(S::min(), 0ull) == (1ull << 63));
static_assert(std::lcm(S::min(), 2ull) == (1ull << 63));
int main() { return std::gcd(-126ll, 84ull); }
