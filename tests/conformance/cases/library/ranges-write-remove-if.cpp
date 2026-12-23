/* cf-test
purpose = "Move surviving unique owners without copying them."
clauses = ["alg.remove"]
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
  std::unique_ptr<int> a[3];
  a[1] = std::make_unique<int>(40);
  a[2] = std::make_unique<int>(2);
  auto t = std::ranges::remove_if(a, [](const auto &x) { return !x; });
  return t.size() == 1 ? *a[0] + *a[1] : 1;
}
