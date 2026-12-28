/* cf-test
purpose = "An explicitly defaulted copy assignment operator can be conditionally nonthrowing in a subobject."
clauses = ["class.copy.assign", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &) noexcept(sizeof(T) == 4) = default;
};
struct Y {
  X<int> x;
  Y &operator=(const Y &) = default;
};
int main() {
  static_assert(std::is_nothrow_assignable_v<Y &, const Y &>);
  return 42;
}
