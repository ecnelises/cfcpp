/* cf-test
purpose = "Distinguish the span of a strided mapping from its logical size."
clauses = ["mdspan.layout.stride.cons", "mdspan.layout.stride.obs"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, 3, dynamic_extent>;
using M = layout_stride::mapping<E>;
constexpr E e(4);
constexpr M m(e, array<int, 2>{6, 1});
static_assert(m(2, 3) == 15 && m.required_span_size() == 16);
static_assert(!m.is_exhaustive());
static_assert(m == m);
static_assert(m != M(e, array<short, 2>{1, 3}));
static_assert(M(e, array<short, 2>{1, 3}).is_exhaustive());
int main() {
  int steps[2]{6, 1};
  M n(e, span<int, 2>(steps));
  return n == m ? 42 : 1;
}
