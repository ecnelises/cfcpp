/* cf-test
purpose = "Data must have one declaring class and the first array element cannot repeat a base type."
clauses = ["class.prop","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct E {};
struct B {
  int b;
};
struct C : E, B {};
struct D : C {
  int d;
};
struct F : E {
  E e;
};
struct G : E {
  E e[2];
};
static_assert(std::is_standard_layout_v<C> && !std::is_standard_layout_v<D> &&
              !std::is_standard_layout_v<F> && !std::is_standard_layout_v<G>);
