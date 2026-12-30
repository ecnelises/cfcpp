/* cf-test
purpose = "Preserve const-default-constructibility restrictions for member arrays."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 0
*/
#include <type_traits>
struct B {
  template<class T = int> B() noexcept {}
  B(int) {}
};
struct A {
  B b;
  int i;
};
struct C {
  const A a[2];
};
int main() { return std::is_default_constructible_v<C> ? 42 : 0; }
