/* cf-test
purpose = "For a stream with an empty delimiter the outer step consumes each element exactly once."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.outer.value", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
#include <sstream>
int main() {
  std::istringstream input("10 31 1");
  auto r = std::views::istream<int>(input);
  auto v = std::views::lazy_split(r, std::views::empty<int>);
  int n = 0;
  int k = 0;
  for (auto g : v) {
    if (++k > 3) return 1;
    auto i = g.begin();
    if (i == g.end()) return 2;
    n += *i;
    if (++i != g.end()) return 3;
  }
  return k == 3 ? n : 0;
}
