/* cf-test
purpose = "Deduce a single operand type and constrain both arguments to saturating_cast."
clauses = ["numeric.sat.func","numeric.sat.cast"]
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
template <class X, class Y>
concept CanAdd = requires(X x, Y y) { std::saturating_add(x, y); };
template <class X, class Y>
concept CanCast = requires(Y y) { std::saturating_cast<X>(y); };
static_assert(!CanAdd<int, unsigned> && !CanAdd<short, int> &&
              CanAdd<signed char, signed char>);
static_assert(CanCast<int, unsigned long long> && !CanCast<char, short> &&
              !CanCast<short, bool>);
int main() { return std::saturating_add<unsigned char>(-1, 2) == 255 ? 42 : 1; }
