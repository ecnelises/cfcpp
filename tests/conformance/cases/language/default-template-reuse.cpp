/* cf-test
purpose = "Reuse a previously selected template when forming a later containing class."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() noexcept {}
  B(int) {}
};
struct D : B {
  using B::B;
};
static_assert(std::is_default_constructible_v<D>);
struct E {
  B b;
};
static_assert(std::is_nothrow_default_constructible_v<E>);
int main() {
  D d;
  E e;
  return 42;
}
