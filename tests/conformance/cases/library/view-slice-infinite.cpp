/* cf-test
purpose = "An explicitly constructed take_view terminates an infinite sequence"
clauses = ["range.take.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  auto r = std::views::iota(13);
  std::ranges::take_view v(r, 3);
  int n = 0;
  for (int x : v)
    n += x;
  return n;
}
