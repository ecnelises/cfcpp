/* cf-test
purpose = "Preserve the packed triangle and observe uniqueness on small matrices."
clauses = ["linalg.layout.packed.cons", "linalg.layout.packed.obs"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
using P = layout_blas_packed<lower_triangle_t, row_major_t>;
using A = P::mapping<extents<int, 3, 3>>;
using B = P::mapping<dims<2, long>>;
static_assert(is_trivially_copyable_v<A>);
static_assert(is_same_v<P::triangle_type, lower_triangle_t>);
static_assert(is_same_v<P::storage_order_type, row_major_t>);
static_assert(is_convertible_v<A, B> && is_constructible_v<A, B> &&
              !is_convertible_v<B, A>);
constexpr A a;
constexpr B b = a;
static_assert(a == b && a == A(b));
constexpr P::mapping<extents<int, 1, dynamic_extent>>
    unit(extents<int, 1, dynamic_extent>(1));
static_assert(unit.is_always_unique() && unit.is_strided() &&
              unit.stride(1) == 1);
constexpr B z;
static_assert(z.is_unique() && z.required_span_size() == 0 &&
              !z.is_always_unique());
int main() { return b(2, 2) == 5 ? 42 : 0; }
