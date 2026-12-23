/* cf-test
purpose = "A contiguous slice of a rank-three view aliases the original backing array."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.right", "mdspan.sub.map.result"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  using E = extents<int, 2, 3, 4>;
  int data[24]{};
  mdspan<int, E> cube(data, E{});
  auto res = submdspan_mapping(cube.mapping(), 1, full_extent, full_extent);
  if (res.offset != 12 || res.mapping(2, 1) != 9)
    return false;
  auto plane = submdspan(cube, 1, full_extent, full_extent);
  static_assert(is_same_v<decltype(plane), mdspan<int, extents<int, 3, 4>>>);
  plane[2, 1] = 42;
  return data[21] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
