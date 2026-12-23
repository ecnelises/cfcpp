/* cf-test
purpose = "Return overflow and still store the low bits for checked mixed addition."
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
  int x;
  bool ok = ckd_add(&x, ~0ull, 1) && x == 0 && !ckd_mul(&x, -6, 7u) && x == -42;
  return ok ? -x : 1;
}
