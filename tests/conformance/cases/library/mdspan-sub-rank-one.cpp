/* cf-test
purpose = "Retain a non-unit step when indexing a rank-one padded source."
clauses = ["mdspan.sub.map.common", "mdspan.sub.map.rightpad", "mdspan.sub.sub"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int vals[7]{};
  mdspan<int, extents<int, 7>, layout_right_padded<4>> x(vals,
                                                         extents<int, 7>{});
  auto y = submdspan(x, range_slice{0, 7, 2});
  y[2] = 42;
  return y.stride(0) == 2 && vals[4] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
