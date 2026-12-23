/* cf-test
purpose = "Both size members clamp counts exceeding the range length"
clauses = ["range.take.view","range.drop.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R {
  int a[3]{};
  constexpr int *begin() { return a; }
  constexpr int *end() { return a + 3; }
};
int main() {
  R r;
  auto t = r | std::views::take(100);
  std::ranges::drop_view d(r, 10);
  return t.size() == 3 && d.size() == 0 ? 42 : 0;
}
