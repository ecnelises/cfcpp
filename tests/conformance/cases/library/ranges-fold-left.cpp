/* cf-test
purpose = "Fold decimal digits from the left in constant evaluation."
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
constexpr int f() {
  int a[] = {4, 2};
  return std::ranges::fold_left(a, 0, [](int x, int y) { return x * 10 + y; });
}
static_assert(f() == 42);
int main() { return f(); }
