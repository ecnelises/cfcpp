/* cf-test
purpose = "Use the span size at an end offset and preserve the handle for a rank-zero mapping."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.common", "mdspan.sub.map.right"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  int data[8]{};
  mdspan<int, extents<int, 2, 4>> x(data, 2, 4);
  auto scalar = submdspan(x, cw<1>, 2);
  auto again = submdspan(scalar);
  static_assert(is_same_v<decltype(again), mdspan<int, extents<int>>>);
  again[] = 42;
  auto end = submdspan(x, 1, pair{4, 4});
  auto early = submdspan(x, 0, range_slice{1, 1, 0});
  return end.empty() && end.data_handle() == data + 8 && early.empty() &&
         early.data_handle() == data + 1 && data[6] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
