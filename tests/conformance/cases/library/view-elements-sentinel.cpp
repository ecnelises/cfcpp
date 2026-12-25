/* cf-test
purpose = "Propagate a non-common sized sentinel and measure both directions."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator", "range.elements.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <utility>
using P = std::pair<int, int>;
struct Stop {
  P *p;
  friend bool operator==(P *i, Stop s) { return i == s.p; }
  friend long operator-(P *i, Stop s) { return i - s.p; }
  friend long operator-(Stop s, P *i) { return s.p - i; }
};
int main() {
  P a[]{{20, 0}, {22, 0}};
  auto v = std::ranges::subrange(a, Stop{a + 2}) | std::views::keys;
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (i - v.end() != -2 || v.end() - i != 2 || v.end().base().p != a + 2) return 1;
  int n = *i++;
  n += *i++;
  return i == v.end() ? n : 0;
}
