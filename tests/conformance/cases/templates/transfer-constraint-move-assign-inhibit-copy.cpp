/* cf-test
purpose = "An unavailable move assignment operator still causes the implicit copy constructor to be deleted."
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
  X &operator=(X &&)
    requires Wide<T>
  {
    n = 1;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  static_assert(!std::is_constructible_v<Y, const Y &>);
  return 42;
}
