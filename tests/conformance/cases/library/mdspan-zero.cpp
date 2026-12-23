/* cf-test
purpose = "Preserve the single element of a rank-zero view and the empty interval of a zero extent."
clauses = ["mdspan.layout.stride.obs", "mdspan.extents.obs", "mdspan.mdspan.members"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int>;
constexpr layout_left::mapping<E> a;
constexpr layout_right::mapping<E> b = a;
constexpr layout_stride::mapping<E> c = b;
static_assert(a() == 0 && c.required_span_size() == 1);
static_assert(c.is_exhaustive() && c == a && b == c);
constexpr bool check() {
  int x = 3;
  mdspan<int, E> v(&x);
  v[] = 42;
  return v.size() == 1 && !v.empty() && v[array<int, 0>{}] == 42;
}
static_assert(check());
int main() {
  extents<int, 3, 0, 4> e;
  layout_right::mapping m(e);
  mdspan<int, decltype(e)> v(nullptr, e);
  return m.stride(0) == 0 && v.size() == 0 && v.empty() ? 42 : 1;
}
