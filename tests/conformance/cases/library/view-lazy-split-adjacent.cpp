/* cf-test
purpose = "Preserve leading and adjacent empty fields before the last element."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{0, 0, 39};
  auto v = std::views::lazy_split(a, 0);
  int n = 0;
  for (auto g : v) {
    if (n < 2 && g.begin() != g.end()) return 1;
    ++n;
    for (int x : g) n += x;
  }
  return n;
}
