/* cf-test
purpose = "A common view starts propagating the borrowing of its base in the C++23 synopsis."
clauses = ["range.common.overview", "range.common.view", "ranges.syn"]
mode = "run"
result = 23
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
struct End {
  int* stop;
  friend constexpr bool operator==(int* p, End e) { return p == e.stop; }
};
using V = std::ranges::subrange<int*, End>;
int main() {
  using C = std::ranges::common_view<V>;
  static_assert(std::ranges::borrowed_range<V>);
  return std::ranges::borrowed_range<C> ? 23 : 20;
}
