/* cf-test
purpose = "Flatten a rectangular array in row-major order."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][2]{{1, 2}, {3, 4}};
  auto v = a | std::views::join;
  int n = 0;
  for (int x : v) n = 10 * n + x;
  return n == 1234 ? 42 : 1;
}
