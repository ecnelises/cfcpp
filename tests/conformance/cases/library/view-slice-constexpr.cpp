/* cf-test
purpose = "A sliced array can be iterated during constant evaluation"
clauses = ["range.take.view","range.drop.view","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
constexpr int total() {
  int a[]{1, 40, 2};
  auto v = a | std::views::drop(1) | std::views::take(3);
  int s = 0;
  for (int x : v)
    s += x;
  return s;
}
static_assert(total() == 42);
int main() { return total(); }
