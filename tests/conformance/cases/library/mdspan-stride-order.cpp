/* cf-test
purpose = "Check a nonmonotonic permutation and the placement of unit dimensions."
clauses = ["mdspan.layout.stride.obs"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, 2, 1, 3>;
using M = layout_stride::mapping<E>;
constexpr M a(E{}, array<int, 3>{3, 3, 1});
constexpr M b(E{}, array<int, 3>{3, 7, 1});
static_assert(a.is_exhaustive() && !b.is_exhaustive());
static_assert(a(1, 0, 2) == 5 && b(1, 0, 2) == 5 && !(a == b));
int main() {
  return a.required_span_size() == 6 && b.required_span_size() == 6 ? 42 : 1;
}
