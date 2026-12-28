/* cf-test
purpose = "An unselected move constructor does not instantiate an invalid exception specification."
clauses = ["class.copy.ctor", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(T::missing) { n = 42; }
  X(X &&) noexcept(true)
    requires(sizeof(T) > 0)
  {
    n = 42;
  }
};
using Y = X<int>;
int main() {
  static_assert(std::is_nothrow_constructible_v<Y, Y &&>);
  return 42;
}
