/* cf-test
purpose = "Determine dynamic padding and preserve unit steps on a column-major selection."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.left"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int data[60]{};
  mdspan<int, dims<3, int>, layout_left> x(data, 3, 4, 5);
  auto line = submdspan(x, full_extent, 1, 2);
  auto plane = submdspan(x, full_extent, range_slice{1, 3}, 2);
  auto rect = submdspan(x, range_slice{0, 2}, full_extent, 1);
  auto step = submdspan(x, extent_slice{0, 2, 2}, full_extent, 1);
  static_assert(is_same_v<typename decltype(line)::layout_type, layout_left>);
  static_assert(is_same_v<typename decltype(plane)::layout_type, layout_left>);
  static_assert(is_same_v<typename decltype(rect)::layout_type,
                          layout_left_padded<dynamic_extent>>);
  static_assert(is_same_v<typename decltype(step)::layout_type, layout_stride>);
  line[2] = 7;
  rect[1, 0] = 9;
  step[1, 1] = 10;
  return plane[2, 0] == 7 && data[13] == 9 && data[17] == 10 &&
         rect.stride(1) == 3;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
