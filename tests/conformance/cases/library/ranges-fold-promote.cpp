/* cf-test
purpose = "Use a decayed accumulator type determined by the first invocation."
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
  auto x =
      std::ranges::fold_left(a, short(0), [](long x, int y) { return x + y; });
  static_assert(std::is_same_v<decltype(x), long>);
  return x;
}
