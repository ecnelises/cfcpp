/* cf-test
purpose = "Preserve an empty padded shape when the original pitch is zero."
clauses = ["mdspan.sub.map.rightpad", "mdspan.layout.rightpad.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int vals[1]{};
  mdspan<int, extents<int, 2, 0>, layout_right_padded<4>> x(
      vals, extents<int, 2, 0>{});
  auto y = submdspan(x, full_extent, full_extent);
  return y.empty() && y.data_handle() == vals;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
