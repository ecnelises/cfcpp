/* cf-test
purpose = "A finite repeat can be shortened and summed in a constant expression"
clauses = ["range.repeat.view","expr.const"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
constexpr int f() {
  auto v = std::views::repeat(14, 4) | std::views::drop(1);
  int s = 0;
  for (int n : v)
    s += n;
  return s;
}
static_assert(f() == 42);
int main() { return f(); }
