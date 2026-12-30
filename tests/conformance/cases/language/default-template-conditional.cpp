/* cf-test
purpose = "Propagate a dependent true noexcept condition to explicitly defaulted and implicit constructors."
clauses = ["class.default.ctor", "except.spec"]
mode = "run"
result = 42
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n = 42;
  template<class T = int> B() noexcept(sizeof(T) == sizeof(int)) {}
  B(std::initializer_list<int>) : n(1) {}
};
struct D : B {
  using B::B;
};
struct H {
  B b;
  H() = default;
};
struct C {
  H h;
  D d;
};
int main() {
  return std::is_nothrow_default_constructible_v<B> * 12 +
         std::is_nothrow_default_constructible_v<D> * 6 +
         std::is_nothrow_default_constructible_v<H> * 3 +
         std::is_nothrow_default_constructible_v<C> * 21;
}
