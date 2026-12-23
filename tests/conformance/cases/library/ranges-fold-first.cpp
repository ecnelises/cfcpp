/* cf-test
purpose = "Start a left fold with the first value and wrap the result."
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
  auto r = std::ranges::fold_left_first(a, std::plus<>{});
  return r ? *r : 1;
}
