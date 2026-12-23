/* cf-test
purpose = "Construct mixed shapes from dynamic arguments, all extents, arrays and fixed spans."
clauses = ["mdspan.extents.cons", "mdspan.extents.obs", "mdspan.extents.cmp", "mdspan.extents.dextents"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <mdspan>
using namespace std;
using E = extents<int, dynamic_extent, 3, dynamic_extent>;
static_assert(E::rank() == 3);
static_assert(E::rank_dynamic() == 2);
static_assert(is_trivially_copyable_v<E>);
static_assert(E::static_extent(1) == 3);
constexpr E e(4, 5);
static_assert(e.extent(2) == 5);
static_assert(e.extent(1) == 3);
constexpr auto g = extents(4, 3, 5);
static_assert(is_same_v<remove_const_t<decltype(g)>, dextents<size_t, 3>>);
static_assert(e == g);
static_assert(e != extents<int>());
static_assert(is_convertible_v<E, dextents<size_t, 3>>);
static_assert(!is_convertible_v<dextents<size_t, 3>, E>);
static_assert(!is_constructible_v<E, extents<unsigned, 1, 4, 2>>);
static_assert(!is_constructible_v<E, extents<unsigned, 1, 4>>);
static_assert(E(g) == E(array<int, 3>{4, 3, 5}));
int main() {
  int a[]{4, 5};
  E d = span<int, 2>{a};
  return d == e ? 42 : 1;
}
