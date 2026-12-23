/* cf-test
purpose = "The first member and every union alternative participate recursively in M(S)."
clauses = ["class.prop","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct E {};
struct M {
  E head;
  int n;
};
struct X : E {
  M m;
};
union U {
  int i;
  E e;
};
struct Y : E {
  U u;
};
struct Z : E {
  int i;
  E e;
};
static_assert(!std::is_standard_layout_v<X> && !std::is_standard_layout_v<Y> &&
              std::is_standard_layout_v<Z>);
