/* cf-test
purpose = "Convert the initial value to the result type on empty input."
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
  int a[] = {1};
  auto x = std::ranges::fold_left(a, a, short(42),
                                  [](long x, int y) { return x + y; });
  static_assert(std::is_same_v<decltype(x), long>);
  return x;
}
