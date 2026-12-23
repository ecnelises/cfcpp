/* cf-test
purpose = "Deduce mapping extents from shape, stride and padding constructors."
clauses = ["mdspan.layout.stride.cons", "mdspan.layout.rightpad.cons", "over.match.class.deduct"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
constexpr extents e(3, 4);
constexpr layout_right::mapping m(e);
constexpr layout_left::mapping n(e);
constexpr layout_stride::mapping p(e, array{1u, 3u});
constexpr layout_right_padded<>::mapping q(e, 8);
static_assert(m(2, 3) == 11 && n(2, 3) == 11 && p(2, 3) == 11 && q(2, 3) == 19);
int main() { return 42; }
