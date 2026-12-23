/* cf-test
purpose = "Preserve the accumulated value when the input iterator becomes dangling."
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
#include <vector>
int main() {
  auto r = std::ranges::fold_left_with_iter(std::vector<int>{40, 2}, 0,
                                            std::plus<>{});
  static_assert(std::is_same_v<decltype(r.in), std::ranges::dangling>);
  return r.value;
}
