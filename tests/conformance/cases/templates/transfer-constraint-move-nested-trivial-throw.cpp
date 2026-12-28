/* cf-test
purpose = "An explicitly defaulted move constructor can be conditionally throwing in a subobject."
clauses = ["class.copy.ctor", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(X &&) noexcept(sizeof(T) == 8) = default;
};
struct Y {
  X<int> x;
  Y(Y &&) = default;
};
int main() {
  static_assert(!std::is_nothrow_constructible_v<Y, Y &&>);
  return 42;
}
