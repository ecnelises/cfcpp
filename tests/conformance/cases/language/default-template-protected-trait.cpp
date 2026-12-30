/* cf-test
purpose = "Constructor template access differs between a derived default and an unrelated caller."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 10
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;

protected:
  template<class T = int> B() : n(42) {}

public:
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
};
struct E : B {
  using B::B;
  E(int, int);
};
struct C {
  B b;
};
int main() {
  return std::is_default_constructible_v<B> * 32 +
         std::is_default_constructible_v<D> * 8 +
         std::is_default_constructible_v<E> * 2;
}
