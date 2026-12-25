/* cf-test
purpose = "Compare a distinct outer sentinel at exhaustion and on the first element."
clauses = ["range.join.overview", "range.join.sentinel"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <iterator>
int main() {
  int a[][1]{{20}, {22}};
  auto r = std::ranges::subrange(std::counted_iterator(a, 2), std::default_sentinel);
  auto v = r | std::views::join;
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (i == v.end()) return 1;
  int n = *i++;
  n += *i++;
  return v.end() == i ? n : 2;
}
