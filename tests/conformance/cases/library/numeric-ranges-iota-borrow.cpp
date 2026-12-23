/* cf-test
purpose = "Replace the iterator of a temporary vector by dangling and retain the next value."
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
#include <vector>
int main() {
  auto r = std::ranges::iota(std::vector<int>(2), 40);
  static_assert(std::is_same_v<decltype(r.out), std::ranges::dangling>);
  return r.value;
}
