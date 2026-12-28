/* cf-test
purpose = "A more constrained deleted copy assignment operator blocks a weaker viable overload."
clauses = ["class.copy.assign", "special", "temp.constr.order", "meta.unary.prop"]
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
  X &operator=(const X &)
    requires Wide<T>
  = delete;
  X &operator=(const X &) noexcept
    requires Any<T>
  {
    n = 42;
    return *this;
  }
};
int main() {
  using Y = X<long long>;
  static_assert(!std::is_assignable_v<Y &, const Y &>);
  return 42;
}
