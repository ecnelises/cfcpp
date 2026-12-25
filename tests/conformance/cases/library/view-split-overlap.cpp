/* cf-test
purpose = "Restart a failed partial match at the next candidate in the redesigned split view."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
int main() {
  int a[]{20, 20, 7, 22};
  int p[]{20, 7};
  int n = 0;
  for (auto g : std::views::split(a, p))
    for (int x : g) n += x;
  return n;
}
