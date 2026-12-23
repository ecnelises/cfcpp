/* cf-test
purpose = "Check alignment, offset policy and conversions between qualified element types."
clauses = ["mdspan.accessor.aligned.members", "mdspan.accessor.aligned.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
using A = aligned_accessor<int, 16>;
static_assert(is_convertible_v<A, aligned_accessor<const int, 8>>);
static_assert(!is_convertible_v<A, aligned_accessor<const int, 32>>);
static_assert(is_convertible_v<A, default_accessor<const int>>);
static_assert(!is_convertible_v<default_accessor<int>, A>);
int main() {
  alignas(16) int a[4]{};
  layout_right::mapping<extents<int, 2, 2>> m;
  mdspan v(a, m, A{});
  v[1, 1] = 42;
  return *v.accessor().offset(a, 3);
}
