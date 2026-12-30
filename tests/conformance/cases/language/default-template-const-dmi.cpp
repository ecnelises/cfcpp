/* cf-test
purpose = "Default member initializers preserve const-default-constructibility across template-dependent subobjects."
clauses = ["class.default.ctor", "class.base.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() noexcept {}
  B(int) {}
};
struct A {
  B b;
  int i = 1;
};
struct C {
  const A a;
};
int main() { return std::is_default_constructible_v<C> ? 42 : 0; }
