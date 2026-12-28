/* cf-test
purpose = "A defaulted operation inherits a nonthrowing move constructor through its field."
clauses = ["class.copy.ctor", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(sizeof(T) == 4) { n = 42; }
};
struct Y {
  X<int> x;
  Y(Y &&) = default;
};
int main() {
  static_assert(std::is_nothrow_constructible_v<Y, Y &&>);
  return 42;
}
