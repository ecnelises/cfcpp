/* cf-test
purpose = "Round up the final extent and omit trailing padding from required span size."
clauses = ["mdspan.layout.rightpad.cons", "mdspan.layout.rightpad.obs", "mdspan.layout.stride.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, 2, 3, 5>;
using M = layout_right_padded<4>::mapping<E>;
constexpr M m;
static_assert(m.stride(0) == 24 && m.stride(1) == 8 && m.stride(2) == 1);
static_assert(m(1, 2, 4) == 44 && m.required_span_size() == 45);
static_assert(m.padding_value == 4 && !m.is_always_exhaustive() &&
              !m.is_exhaustive());
constexpr layout_right_padded<>::mapping<E> n(E{}, 8);
static_assert(n == m);
constexpr layout_stride::mapping<E> s = n;
static_assert(s == m && M(s) == m);
int main() {
  int raw[45]{};
  mdspan v(raw, m);
  v[1, 2, 4] = 42;
  return v.size() == 30 ? raw[44] : 1;
}
