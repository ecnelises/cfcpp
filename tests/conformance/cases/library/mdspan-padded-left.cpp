/* cf-test
purpose = "Propagate the pitch in column-major order and preserve compatible dense strides."
clauses = ["mdspan.layout.leftpad.cons", "mdspan.layout.leftpad.obs", "mdspan.layout.left.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, 5, dynamic_extent, 2>;
using L = layout_left_padded<4>::mapping<E>;
constexpr E e(3);
constexpr L m(e);
static_assert(m.stride(0) == 1 && m.strides()[1] == 8 && m.stride(2) == 24);
static_assert(m.required_span_size() == 45 && m(4, 2, 1) == 44);
using U = layout_left_padded<>::mapping<E>;
static_assert(is_convertible_v<L, U>);
static_assert(!is_convertible_v<U, L>);
constexpr U u = m;
static_assert(u == m);
constexpr U dense = layout_left::mapping(e);
static_assert(dense.is_exhaustive() && !dense.is_always_exhaustive());
constexpr layout_left::mapping<E> a = dense;
static_assert(a(4, 2, 1) == 29);
int main() {
  int raw[45]{};
  mdspan v(raw, u);
  v[4, 2, 1] = 42;
  return v.size() == 30 && !v.is_exhaustive() ? raw[44] : 1;
}
