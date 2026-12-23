/* cf-test
purpose = "Return both the final input position and the accumulated value."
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
  int a[] = {40, 2};
  auto r = std::ranges::fold_left_with_iter(a, 0, std::plus<>{});
  return r.in == a + 2 ? r.value : 1;
}
