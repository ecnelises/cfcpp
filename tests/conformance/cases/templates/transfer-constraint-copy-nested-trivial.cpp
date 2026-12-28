/* cf-test
purpose = "An explicitly defaulted copy constructor can be conditionally nonthrowing in a subobject."
clauses = ["class.copy.ctor", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(const X &) noexcept(sizeof(T) == 4) = default;
};
struct Y {
  X<int> x;
  Y(const Y &) = default;
};
int main() {
  static_assert(std::is_nothrow_constructible_v<Y, const Y &>);
  return 42;
}
