/* cf-test
purpose = "An empty pattern separates every pair of elements without producing extra fields."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{17, 9, 16};
  auto v = std::views::split(a, std::views::empty<int>);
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
