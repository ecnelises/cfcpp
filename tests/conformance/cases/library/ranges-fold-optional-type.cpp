/* cf-test
purpose = "Use the decayed invocation type inside a first-element fold."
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
  auto r = std::ranges::fold_left_first_with_iter(
      a, [](int x, int y) { return long(x + y); });
  static_assert(std::is_same_v<decltype(r.value), std::optional<long>>);
  return r.in == a + 2 ? *r.value : 1;
}
