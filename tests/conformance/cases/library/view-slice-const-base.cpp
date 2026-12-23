/* cf-test
purpose = "A const drop view over an array copies its base on access"
clauses = ["range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{10, 42};
  const auto r = std::views::drop(a, 1);
  auto b = r.base();
  return *r.begin() == b.back() ? b[1] : 0;
}
