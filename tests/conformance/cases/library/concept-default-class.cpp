/* cf-test
purpose = "Const class default-initialization accounts for member initializers and user constructors"
clauses = ["concept.default.init","dcl.init"]
mode = "constexpr"
*/
#include <concepts>
struct A {
  int a;
};
struct B {
  int b = 4;
};
struct C {
  C() {}
  int c;
};
static_assert(std::default_initializable<A> &&
              !std::default_initializable<const A> &&
              std::default_initializable<const B> &&
              std::default_initializable<const C>);
