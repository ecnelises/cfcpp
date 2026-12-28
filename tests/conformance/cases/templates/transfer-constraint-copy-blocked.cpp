/* cf-test
purpose = "A more constrained deleted copy constructor blocks a weaker viable overload."
clauses = ["class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T>
concept Any = sizeof(T) > 0;
template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  X(const X &)
    requires Wide<T>
  = delete;
  X(const X &) noexcept
    requires Any<T>
  {
    n = 42;
  }
};
int main() {
  using Y = X<long long>;
  static_assert(!std::is_constructible_v<Y, const Y &>);
  return 42;
}
