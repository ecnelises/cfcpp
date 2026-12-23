/* cf-test
purpose = "Distinguish signed and unsigned integer types from the character types and bool."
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
template <class T>
concept Sat = requires(T t) { std::saturating_mul(t, t); };
static_assert(!Sat<bool> && !Sat<char> && !Sat<wchar_t> && !Sat<char8_t> &&
              !Sat<char16_t> && !Sat<char32_t> && !Sat<float> && !Sat<void *>);
static_assert(Sat<signed char> && Sat<unsigned long long>);
int main() { return 42; }
