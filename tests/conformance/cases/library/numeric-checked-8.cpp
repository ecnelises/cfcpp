/* cf-test
purpose = "Write a reduced result after checked arithmetic overflows a narrower destination."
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
  unsigned char u;
  signed char s;
  if (!ckd_sub(&u, 9, 10u) || u != 255)
    return 1;
  if (!ckd_mul(&s, 64u, 2u) || s != -128)
    return 2;
  if (!ckd_add(&u, 255, 43u))
    return 3;
  return u;
}
