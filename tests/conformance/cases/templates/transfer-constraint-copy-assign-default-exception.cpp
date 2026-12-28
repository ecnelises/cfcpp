/* cf-test
purpose = "A more constrained defaulted copy assignment operator suppresses an invalid exception specification on the fallback."
clauses = ["class.copy.assign", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &) noexcept(T::missing) {
    n = 42;
    return *this;
  }
  X &operator=(const X &) noexcept(true)
    requires(sizeof(T) > 0)
  = default;
};
using Y = X<int>;
int main() {
  static_assert(std::is_nothrow_assignable_v<Y &, const Y &>);
  return 42;
}
