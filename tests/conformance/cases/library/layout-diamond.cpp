/* cf-test
purpose = "Repeated indirect base subobjects disqualify a class even when each base is empty."
clauses = ["class.prop","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct Root {};
struct L : Root {};
struct R : Root {};
struct D : L, R {};
struct A {};
struct B {};
struct C : A, B {
  int x;
};
static_assert(!std::is_standard_layout_v<D> && std::is_standard_layout_v<C>);
