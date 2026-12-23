/* cf-test
purpose = "Find the final iterator for a right fold over a non-common range."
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
struct S {
  int *p;
  friend bool operator==(int *p, S s) { return p == s.p; }
};
int main() {
  int a[] = {45, 5, 2};
  auto x = std::ranges::fold_right(a, S{a + 3}, 0, std::minus<>{});
  return x;
}
