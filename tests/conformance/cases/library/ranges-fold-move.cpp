/* cf-test
purpose = "Pass a move-only accumulator as an rvalue."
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
#include <memory>
int main() {
  int a[] = {40, 2};
  auto x = std::ranges::fold_left(a, std::make_unique<int>(0),
                                  [](std::unique_ptr<int> p, int n) {
                                    *p += n;
                                    return p;
                                  });
  return *x;
}
