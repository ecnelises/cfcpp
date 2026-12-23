/* cf-test
purpose = "Move elements into a range of unique owners."
clauses = ["alg.move"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::unique_ptr<int> a[] = {std::make_unique<int>(42)};
  std::unique_ptr<int> b[1];
  auto r = std::ranges::move(a, b);
  return !a[0] && r.out == b + 1 ? *b[0] : 1;
}
