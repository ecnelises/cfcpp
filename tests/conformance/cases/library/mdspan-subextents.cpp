/* cf-test
purpose = "Keep known counts and full static bounds after collapsing an index."
clauses = ["mdspan.sub.extents", "mdspan.sub.canonical"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  extents<int, 5, 13, 4, 7, dynamic_extent> e(8);
  auto s = subextents(e, 2, range_slice{cw<1>, cw<11>, cw<3>}, full_extent,
                      extent_slice{1, 2, 3}, full_extent);
  static_assert(is_same_v<decltype(s),
                          extents<int, 4, 4, dynamic_extent, dynamic_extent>>);
  return s.extent(0) == 4 && s.extent(1) == 4 && s.extent(2) == 2 &&
         s.extent(3) == 8;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
