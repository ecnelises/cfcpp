/* cf-test
purpose = "A constructor template may supply the initialization of a reference member."
clauses = ["class.default.ctor", "class.base.init"]
mode = "run"
result = 42
*/
#include <type_traits>
int value = 42;
struct B {
  int &x;
  template<class T = int> B() noexcept : x(value) {}
  B(int v) : x(value) {}
};
struct D : B {
  using B::B;
};
static_assert(std::is_nothrow_default_constructible_v<D>);
int main() {
  D d;
  return d.x;
}
