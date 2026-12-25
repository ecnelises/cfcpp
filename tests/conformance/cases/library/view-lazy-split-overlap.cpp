/* cf-test
purpose = "Overlapping candidates must be considered one original element at a time."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 20, 7, 22};
  int p[]{20, 7};
  int n = 0;
  for (auto g : std::views::lazy_split(a, p))
    for (int x : g) n += x;
  return n;
}
