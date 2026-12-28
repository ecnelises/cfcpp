/* cf-test
purpose = "An explicitly defaulted move assignment operator can be conditionally throwing in a subobject."
clauses = ["class.copy.assign", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(X &&) noexcept(sizeof(T) == 8) = default;
};
struct Y {
  X<int> x;
  Y &operator=(Y &&) = default;
};
int main() {
  static_assert(!std::is_nothrow_assignable_v<Y &, Y &&>);
  return 42;
}
