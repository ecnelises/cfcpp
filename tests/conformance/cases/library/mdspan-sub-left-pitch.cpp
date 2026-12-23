/* cf-test
purpose = "A column-major padded view retains its pitch or the stride of a later axis."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.leftpad"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  using E = extents<int, 5, 4, 3>;
  int data[96]{};
  using M = layout_left_padded<4>::mapping<E>;
  mdspan<int, E, layout_left_padded<4>> x(data, M(E{}));
  auto all = submdspan(x, full_extent, full_extent, full_extent);
  static_assert(
      is_same_v<typename decltype(all)::layout_type, layout_left_padded<8>>);
  auto plane = submdspan(x, full_extent, 2, full_extent);
  static_assert(
      is_same_v<decltype(plane),
                mdspan<int, extents<int, 5, 3>, layout_left_padded<32>>>);
  auto line = submdspan(x, range_slice{1, 4}, 2, 0);
  static_assert(is_same_v<typename decltype(line)::layout_type, layout_left>);
  auto column = submdspan(x, 1, full_extent, full_extent);
  static_assert(
      is_same_v<typename decltype(column)::layout_type, layout_stride>);
  line[1] = 3;
  plane[3, 1] = 5;
  column[3, 2] = 7;
  return data[18] == 3 && data[51] == 5 && data[89] == 7 && all.stride(1) == 8;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
