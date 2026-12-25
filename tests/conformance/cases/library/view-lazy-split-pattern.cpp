/* cf-test
purpose = "Deduce the view over a two-element delimiter and skip each whole match."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{20, 7, 9, 10, 7, 9, 12};
  int p[]{7, 9};
  std::ranges::lazy_split_view v(a, p);
  if (v.base().begin() != a) return 1;
  int n = 0;
  for (auto g : v) for (int x : g) n += x;
  return n;
}
