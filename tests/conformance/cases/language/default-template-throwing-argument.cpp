/* cf-test
purpose = "Account for a potentially throwing omitted argument even on a nonthrowing constructor template."
clauses = ["class.default.ctor", "except.spec"]
mode = "run"
result = 0
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B(T value = f()) noexcept : n(value) {}
  static int f() { return 42; }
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
  return std::is_nothrow_default_constructible_v<B> * 32 +
         std::is_nothrow_default_constructible_v<D> * 6 +
         std::is_nothrow_default_constructible_v<C> * 2 +
         std::is_nothrow_default_constructible_v<E> * 2;
}
