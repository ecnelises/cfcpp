/* cf-test
purpose = "Only the first field of this standard-layout struct is pointer-interconvertible with it."
clauses = ["meta.member","basic.compound"]
mode = "constexpr"
*/
#include <type_traits>
struct A {
  int x;
  int y;
  int f() { return 0; }
};
static_assert(std::is_pointer_interconvertible_with_class(&A::x));
static_assert(!std::is_pointer_interconvertible_with_class(&A::y) &&
              !std::is_pointer_interconvertible_with_class(&A::f));
