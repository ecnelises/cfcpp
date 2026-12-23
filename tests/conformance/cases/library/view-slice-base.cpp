/* cf-test
purpose = "A moved drop_view exposes its base view"
clauses = ["range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{40, 2};
  auto v = std::views::drop(a, 0);
  auto r = std::move(v).base();
  return r[0] + r[1];
}
