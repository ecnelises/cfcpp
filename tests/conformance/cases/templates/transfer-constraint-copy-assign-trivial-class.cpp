/* cf-test
purpose = "An unsatisfied user-provided copy assignment operator does not prevent trivial copying."
clauses = ["class.copy.assign", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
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
  {
    n = 1;
    return *this;
  }
  X &operator=(const X &)
    requires Any<T>
  = default;
};
int main() {
  using Y = X<int>;
  static_assert(std::is_trivially_copyable_v<Y>);
  return 42;
}
