/* cf-test
purpose = "Select row padding across a collapsed axis and general strides for skipped rows."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.right", "mdspan.sub.map.stride"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  using E = extents<int, 3, 4, 5>;
  int data[60]{};
  mdspan<int, E> cube(data, E{});
  auto plane = submdspan(cube, full_extent, 2, full_extent);
  static_assert(
      is_same_v<decltype(plane),
                mdspan<int, extents<int, 3, 5>, layout_right_padded<20>>>);
  auto rect = submdspan(cube, 2, pair{1, 4}, range_slice{cw<1>, cw<4>});
  static_assert(
      is_same_v<typename decltype(rect)::layout_type, layout_right_padded<5>>);
  auto rows = submdspan(cube, 1, range_slice{0, 4, 2}, full_extent);
  static_assert(is_same_v<typename decltype(rows)::layout_type, layout_stride>);
  if (plane.stride(0) != 20 || rect.stride(0) != 5 || rows.stride(0) != 10 ||
      rows.extent(0) != 2)
    return false;
  plane[1, 4] = 5;
  rect[2, 2] = 8;
  rows[1, 2] = 9;
  return data[34] == 5 && data[58] == 8 && data[32] == 9;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
