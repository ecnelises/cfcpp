/* cf-test
purpose = "A defaulted operation inherits a potentially throwing copy constructor through its field."
clauses = ["class.copy.ctor", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(const X &) noexcept(sizeof(T) == 8) { n = 42; }
};
struct Y {
  X<int> x;
  Y(const Y &) = default;
};
int main() {
  static_assert(!std::is_nothrow_constructible_v<Y, const Y &>);
  return 42;
}
