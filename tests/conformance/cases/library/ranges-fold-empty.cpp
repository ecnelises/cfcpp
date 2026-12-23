/* cf-test
purpose = "Produce empty optionals when an initial element is unavailable."
clauses = ["alg.fold"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_fold = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <optional>
int main() {
  int a[] = {42};
  auto r = std::ranges::fold_left_first_with_iter(a, a, std::plus<>{});
  auto x = std::ranges::fold_right_last(a, a, std::plus<>{});
  return r.in == a && !r.value && !x ? 42 : 1;
}
