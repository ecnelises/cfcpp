/* cf-test
purpose = "Reject a boolean multiplier for checked integer multiplication."
clauses = ["numerics.c.ckdint"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <stdckdint.h>
int main() {
  int x;
  return ckd_mul(&x, true, 42); // cf-fail
}
