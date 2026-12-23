/* cf-test
purpose = "Reject a plain char destination for checked integer addition."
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
  char x;
  return ckd_add(&x, 1, 3); // cf-fail
}
