/* cf-test
purpose = "Only the selected move assignment operator of a field contributes to the enclosing exception specification."
clauses = ["class.copy.assign", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(X &&) noexcept(T::missing) {
    n = 42;
    return *this;
  }
  X &operator=(X &&) noexcept(true)
    requires(sizeof(T) > 0)
  {
    n = 42;
    return *this;
  }
};
struct Y {
  X<int> x;
};
int main() {
  static_assert(std::is_nothrow_assignable_v<Y &, Y &&>);
  return 42;
}
