/* cf-test
purpose = "Canonicalize static indices, half-open bounds and explicit counts independently."
clauses = ["mdspan.sub.canonical", "mdspan.sub.range.slices", "mdspan.sub.helpers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  extents<int, 5, 13, 4, 7> bounds;
  auto [i, j, k, l] =
      canonical_slices(bounds, cw<2u>, range_slice{cw<1>, cw<11>, cw<3>},
                       full_extent, extent_slice{1, 2, 3});
  static_assert(is_same_v<decltype(i), constant_wrapper<2>>);
  static_assert(is_same_v<decltype(j),
                          extent_slice<constant_wrapper<1>, constant_wrapper<4>,
                                       constant_wrapper<3>>>);
  static_assert(is_same_v<decltype(k), full_extent_t>);
  static_assert(is_same_v<decltype(l), extent_slice<int, int, int>>);
  return i == 2 && j.offset == 1 && j.extent == 4 && j.stride == 3 &&
         l.offset == 1 && l.extent == 2 && l.stride == 3;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
