/* cf-test
purpose = "Deducing drop_view from an array uses a reference view"
clauses = ["range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{2, 40, 0};
  std::ranges::drop_view v(a, 1);
  return v.front() + v.size();
}
