/* cf-test
purpose = "Swap dynamic and static axes while preserving fixed padding."
clauses = ["linalg.transp.transposed", "linalg.transp.helpers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
constexpr bool check() {
  int data[32]{};
  using E = extents<int, 2, dynamic_extent>;
  mdspan<int, E> m(data, 5);
  auto t = transposed(m);
  static_assert(
      is_same_v<decltype(t),
                mdspan<int, extents<int, dynamic_extent, 2>, layout_left>>);
  t[4, 1] = 42;
  auto back = transposed(t);
  if (back[1, 4] != 42 || back.data_handle() != m.data_handle())
    return false;
  layout_right_padded<4>::mapping<E> p(E(5));
  auto y = transposed(mdspan(data, p));
  static_assert(
      is_same_v<typename decltype(y)::layout_type, layout_left_padded<4>>);
  y[4, 1] = 19;
  return data[12] == 19 && y.stride(1) == 8 && y.stride(0) == 1;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
