/* cf-test
purpose = "Constrain element conversions, mapping arity and shape construction."
clauses = ["mdspan.accessor.default.members", "mdspan.extents.cons", "mdspan.mdspan.members", "mdspan.layout.stride.obs"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
#include <type_traits>
struct Base {
  int n;
};
struct Derived : Base {};
struct Throwing {
  operator int() const noexcept(false) { return 2; }
};
using namespace std;
template <class V>
concept Two = requires(V &v) { v[1, 1]; };
template <class V>
concept One = requires(V &v) { v[0]; };
using V = mdspan<int, extents<int, 2, 2>>;
static_assert(Two<V>);
static_assert(!One<V>);
static_assert(!is_constructible_v<V, int *, int>);
static_assert(!is_constructible_v<extents<int, 2, dynamic_extent>, Throwing>);
static_assert(
    !is_constructible_v<default_accessor<int>, default_accessor<const int>>);
static_assert(
    !is_constructible_v<default_accessor<Base>, default_accessor<Derived>>);
static_assert(
    is_convertible_v<default_accessor<int>, default_accessor<const int>>);
int main() { return 42; }
