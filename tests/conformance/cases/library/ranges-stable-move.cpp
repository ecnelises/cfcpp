/* cf-test
purpose = "Sort move-only owners by a projection of the managed object."
clauses = ["stable.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <memory>
int main() {
  std::unique_ptr<int> a[] = {std::make_unique<int>(40),
                              std::make_unique<int>(2),
                              std::make_unique<int>(9)};
  std::ranges::stable_sort(a, {}, [](const auto &x) { return *x; });
  return *a[1] == 9 ? *a[0] + *a[2] : 1;
}
