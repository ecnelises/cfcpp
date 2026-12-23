/* cf-test
purpose = "Support decomposable ranges and preserve a unit stride for empty static intervals."
clauses = ["mdspan.sub.canonical", "mdspan.sub.helpers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
struct Part {
  int a;
  unsigned b;
};
struct Whole {
  constexpr operator full_extent_t() && { return full_extent; }
};
constexpr bool check() {
  extents<short, 4, 7, 12, 8, 8> shape;
  auto [a, b, c, d, e] =
      canonical_slices(shape, Part{1, 4}, pair{1u, 7},
                       range_slice{.first = cw<4>, .last = cw<4>, .stride = 0},
                       range_slice{1, 7}, Whole{});
  using Slice = extent_slice<short, short, constant_wrapper<short(1)>>;
  static_assert(is_same_v<decltype(a), Slice>);
  static_assert(is_same_v<decltype(b), Slice>);
  static_assert(is_same_v<decltype(d), Slice>);
  static_assert(
      is_same_v<decltype(c), extent_slice<constant_wrapper<short(4)>,
                                          constant_wrapper<short(0)>,
                                          constant_wrapper<short(1)>>>);
  static_assert(is_same_v<decltype(e), full_extent_t>);
  return a.offset == 1 && a.extent == 3 && b.extent == 6 && c.extent == 0 &&
         d.stride == 1 && d.extent == 6;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
