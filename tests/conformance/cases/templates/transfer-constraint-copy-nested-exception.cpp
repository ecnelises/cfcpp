/* cf-test
purpose = "Only the selected copy constructor of a field contributes to the enclosing exception specification."
clauses = ["class.copy.ctor", "special", "except.spec", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T> struct X {
  int n;
  X() = default;
  X(const X &) noexcept(T::missing) { n = 42; }
  X(const X &) noexcept(true)
    requires(sizeof(T) > 0)
  {
    n = 42;
  }
};
struct Y {
  X<int> x;
};
int main() {
  static_assert(std::is_nothrow_constructible_v<Y, const Y &>);
  return 42;
}
