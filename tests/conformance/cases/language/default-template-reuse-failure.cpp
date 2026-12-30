/* cf-test
purpose = "Reuse an unsuccessful deduction when forming another containing class."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T> B() {}
  B(int) {}
};
struct D : B {
  using B::B;
};
static_assert(!std::is_default_constructible_v<D>);
struct E {
  B b;
};
static_assert(!std::is_default_constructible_v<E>);
int main() { return 42; }
