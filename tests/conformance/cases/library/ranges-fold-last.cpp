/* cf-test
purpose = "Associate subtraction to the right from the last element."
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
  int a[] = {45, 5, 2};
  auto r = std::ranges::fold_right_last(a, std::minus<>{});
  return r ? *r : 1;
}
