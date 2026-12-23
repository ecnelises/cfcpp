/* cf-test
purpose = "Move a generator iterator into the result after a single traversal."
clauses = ["alg.fold"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_fold = 202207,__cpp_lib_generator = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <optional>
#include <generator>
std::generator<int> g() {
  co_yield 40;
  co_yield 2;
}
int main() {
  auto x = g();
  auto y = std::ranges::fold_left_first_with_iter(x, std::plus<>{});
  return y.in == x.end() ? *y.value : 1;
}
