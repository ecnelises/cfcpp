/* cf-test
purpose = "Stop on a distinct sentinel and return the final counted iterator."
clauses = ["numeric.iota"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_iota = 202202}
*/
#include <numeric>
#include <algorithm>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
int main() {
  int a[3];
  auto r =
      std::ranges::iota(std::counted_iterator(a, 3), std::default_sentinel, 39);
  return r.out.base() == a + 3 && a[2] == 41 ? r.value : 1;
}
