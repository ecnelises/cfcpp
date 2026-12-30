/* cf-test
purpose = "A default function argument and a default template argument suffice for construction of a base."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B(T value = 42) : n(value) {}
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
