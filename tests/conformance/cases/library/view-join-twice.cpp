/* cf-test
purpose = "Repeated joining removes two range layers."
clauses = ["range.join.overview", "range.join.view"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
int main() {
  int a[2][2][1]{{{1}, {2}}, {{3}, {4}}};
  auto v = a | std::views::join | std::views::join;
  int n = 0;
  for (int i : v) n = 10 * n + i;
  return n == 1234 ? 42 : 1;
}
