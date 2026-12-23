/* cf-test
purpose = "Preserve pitches when slicing a row-major padded view."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.rightpad"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int data[128]{};
  using E = extents<int, 2, 3, 5>;
  layout_right_padded<4>::mapping<E> map(E{});
  mdspan x(data, map);
  auto plane = submdspan(x, full_extent, 0, full_extent);
  static_assert(is_same_v<typename decltype(plane)::layout_type,
                          layout_right_padded<24>>);
  auto middle = submdspan(x, full_extent, range_slice{1, 3}, full_extent);
  static_assert(
      is_same_v<typename decltype(middle)::layout_type, layout_stride>);
  auto rect = submdspan(x, full_extent, full_extent, pair{2, 4});
  static_assert(
      is_same_v<typename decltype(rect)::layout_type, layout_right_padded<8>>);
  if (rect.stride(0) != 24 || middle.stride(1) != 8 || plane.stride(0) != 24)
    return false;
  plane[1, 2] = 12;
  middle[0, 0, 2] = 30;
  return rect[1, 0, 0] + rect[0, 1, 0] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
