/* cf-test
purpose = "An empty pattern separates every pair of elements without producing extra fields."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
int main() {
  int a[]{17, 9, 16};
  auto v = std::views::lazy_split(a, std::views::empty<int>);
  int n = 0;
  int k = 0;
  for (auto g : v) {
    auto i = g.begin();
    if (i == g.end() || &*i != &a[k]) return 1;
    n += *i;
    if (++i != g.end()) return 2;
    ++k;
  }
  return k == 3 ? n : 0;
}
