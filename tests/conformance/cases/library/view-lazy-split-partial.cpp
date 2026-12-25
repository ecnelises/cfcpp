/* cf-test
purpose = "Retain all elements of an incomplete final delimiter match."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{12, 20, 10};
  int p[]{20, 10, 0};
  auto v = std::views::lazy_split(a, p);
  int n = 0;
  for (auto g : v) for (int x : g) n += x;
  return n;
}
