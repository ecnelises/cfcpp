/* cf-test
purpose = "An unsized random-access base needs a discriminated iterator and becomes a common forward range."
clauses = ["range.common.overview", "range.common.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
int main() {
  int a[]{20, 22};
  auto range = std::views::common(V(a, End{a + 2}));
  static_assert(std::same_as<decltype(range.begin()), std::common_iterator<int*, End>>);
  static_assert(std::ranges::common_range<decltype(range)>);
  static_assert(std::ranges::forward_range<decltype(range)>);
  static_assert(!std::ranges::bidirectional_range<decltype(range)>);
  static_assert(!std::ranges::sized_range<decltype(range)>);
  auto p = range.begin(), stop = range.end();
  auto first = p++;
  if (p == stop || ++p != stop || stop != range.end()) return 0;
  int n = *first;
  return n + *++first;
}
