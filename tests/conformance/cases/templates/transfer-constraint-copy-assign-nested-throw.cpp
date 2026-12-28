/* cf-test
purpose = "A defaulted operation inherits a potentially throwing copy assignment operator through its field."
clauses = ["class.copy.assign", "special", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &) noexcept(sizeof(T) == 8) {
    n = 42;
    return *this;
  }
};
struct Y {
  X<int> x;
  Y &operator=(const Y &) = default;
};
int main() {
  static_assert(!std::is_nothrow_assignable_v<Y &, const Y &>);
  return 42;
}
