/* cf-test
purpose = "Sort move-only owners through a read-only projection."
clauses = ["sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::unique_ptr<int> a[] = {std::make_unique<int>(40),
                              std::make_unique<int>(2)};
  std::ranges::sort(a, {}, [](const auto &p) { return *p; });
  return *a[0] == 2 ? *a[0] + *a[1] : 1;
}
