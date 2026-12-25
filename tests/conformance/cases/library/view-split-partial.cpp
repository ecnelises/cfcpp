/* cf-test
purpose = "Do not lose a final partial delimiter match."
clauses = ["range.split.overview", "range.split.view", "range.split.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{12, 20, 10};
  int p[]{20, 10, 0};
  auto v = std::views::split(a, p);
  int n = 0;
  for (auto g : v) for (int x : g) n += x;
  return n;
}
