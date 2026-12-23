/* cf-test
purpose = "Compare row and column order, static products and mapping conversion constraints."
clauses = ["mdspan.layout.left.obs", "mdspan.layout.right.obs", "mdspan.layout.left.cons", "mdspan.layout.right.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, dynamic_extent, 3, dynamic_extent>;
constexpr E e(2, 4);
constexpr layout_left::mapping left(e);
constexpr layout_right::mapping right(e);
static_assert(left.required_span_size() == 24);
static_assert(left.stride(0) == 1 && left.stride(2) == 6);
static_assert(right.stride(0) == 12 && right.stride(1) == 4);
static_assert(left(1, 2, 0) == 5 && right(1, 2, 0) == 20);
using D = layout_left::mapping<dextents<size_t, 3>>;
static_assert(is_constructible_v<D, decltype(left)>);
static_assert(!is_constructible_v<D, decltype(right)>);
constexpr D l = left;
static_assert(l == left);
constexpr layout_right::mapping<extents<int>> scalar{};
static_assert(scalar() == 0 && scalar.required_span_size() == 1);
int main() { return l.stride(2) == 6 ? 42 : 1; }
