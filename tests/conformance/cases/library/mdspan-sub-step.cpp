/* cf-test
purpose = "Scale strides only on axes with more than one selected element."
clauses = ["mdspan.sub.sub", "mdspan.sub.map.stride", "mdspan.sub.map.common"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr bool check() {
  using E = extents<unsigned, 3, 5>;
  int data[35]{};
  array<int, 2> strides{12, 2};
  layout_stride::mapping<E> map(E{}, strides);
  mdspan x(data, map);
  auto view = submdspan(x, range_slice{0, 3, 2}, extent_slice{2, 1, 99});
  static_assert(is_same_v<typename decltype(view)::layout_type, layout_stride>);
  auto elem = submdspan(view, 1, 0);
  static_assert(
      is_same_v<decltype(elem), mdspan<int, extents<unsigned>, layout_stride>>);
  elem[] = 42;
  return view.stride(0) == 24 && view.stride(1) == 2 && data[28] == 42;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
