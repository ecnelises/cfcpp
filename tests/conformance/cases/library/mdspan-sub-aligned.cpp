/* cf-test
purpose = "Follow the offset policy when an aligned handle becomes an interior pointer."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.right"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  alignas(16) int data[8]{};
  using E = extents<int, 2, 4>;
  mdspan x(data, layout_right::mapping<E>{}, aligned_accessor<int, 16>{});
  auto y = submdspan(x, 0, range_slice{1, 3});
  static_assert(
      is_same_v<typename decltype(y)::accessor_type, default_accessor<int>>);
  y[0] = 42;
  return data[1] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
