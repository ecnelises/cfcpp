/* cf-test
purpose = "A sized random-access view returns its native iterator at both ends without losing contiguous access."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End, std::ranges::subrange_kind::sized>;
constexpr bool test() {
  int a[]{1, 42};
  V input(a, End{a + 2}, 2);
  const std::ranges::common_view range(input);
  static_assert(std::same_as<decltype(range.begin()), int*>);
  static_assert(std::ranges::contiguous_range<decltype(range)>);
  return range.begin() == a && range.end() == a + 2 && range.size() == 2 &&
         range.base().end() == a + 2 && range[1] == 42;
}
static_assert(test());
