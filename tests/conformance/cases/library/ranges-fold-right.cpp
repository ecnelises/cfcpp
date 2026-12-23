/* cf-test
purpose = "Accumulate digits from the right with the accumulator as second argument."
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
  int x[] = {2, 4};
  return std::ranges::fold_right(x, 0, [](int a, int b) { return b * 10 + a; });
}
