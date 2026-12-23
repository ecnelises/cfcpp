/* cf-test
purpose = "Test carry, cancellation and the low word at both 64-bit boundaries."
clauses = ["numerics.c.ckdint"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_stdckdint_h = 202603}
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <stdckdint.h>
int main() {
  using S = std::numeric_limits<long long>;
  using U = std::numeric_limits<unsigned long long>;
  long long x;
  unsigned long long y;
  if (ckd_add(&x, U::max(), S::min()) || x != S::max())
    return 1;
  if (!ckd_sub(&x, S::min(), U::max()) || x != S::min() + 1)
    return 2;
  if (!ckd_mul(&y, S::min(), -2ll) || y != 0)
    return 3;
  if (!ckd_mul(&y, U::max(), U::max()) || y != 1)
    return 4;
  return !ckd_sub(&y, 0u, -42) ? y : 5;
}
