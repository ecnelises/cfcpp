/* cf-test
purpose = "Skip invocation for an unseeded fold of one element."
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
  int n = 0;
  auto f = [&](int a, int b) {
    ++n;
    return a + b;
  };
  auto x = std::ranges::fold_right_last(a, f);
  auto y = std::ranges::fold_left_first(a, f);
  return !n && x && y && *x == *y ? *x : 1;
}
