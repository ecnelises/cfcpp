/* cf-test
purpose = "Pointer interconvertibility of base classes ignores access and excludes unions."
clauses = ["meta.rel","basic.compound"]
mode = "constexpr"
*/
#include <type_traits>
struct A {};
struct B : private A {
  int n;
};
struct C : B {
  int m;
};
union U {
  int n;
};
static_assert(std::is_pointer_interconvertible_base_of_v<const A, B> &&
              !std::is_pointer_interconvertible_base_of_v<A, C> &&
              std::is_pointer_interconvertible_base_of_v<C, const C> &&
              !std::is_pointer_interconvertible_base_of_v<U, U>);
