/* cf-test
purpose = "Ignore the padding stride at rank zero or one and expose exhaustive static layouts."
clauses = ["mdspan.layout.rightpad.cons", "mdspan.layout.leftpad.obs", "mdspan.layout.rightpad.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
using A = layout_left_padded<4>::mapping<extents<short>>;
using B = layout_right_padded<8>::mapping<extents<long>>;
constexpr A a;
constexpr B b = a;
static_assert(a() == 0 && b.required_span_size() == 1);
static_assert(A::is_always_exhaustive() && b.is_exhaustive());
constexpr layout_right_padded<4>::mapping<extents<int, 3>> row;
static_assert(row(2) == 2 && row.strides()[0] == 1);
constexpr layout_right_padded<8>::mapping<extents<int, 2, 8>> raw;
static_assert(raw.is_always_exhaustive() && raw.is_exhaustive());
int main() {
  layout_right::mapping<extents<int, 2, 8>> m = raw;
  return m(1, 7) == 15 && raw.required_span_size() == 16 ? 42 : 1;
}
