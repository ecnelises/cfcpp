/* cf-test
purpose = "A less constrained user-provided copy constructor does not prevent trivial copying when superseded."
clauses = ["class.copy.ctor", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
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
  = default;
  X(const X &)
    requires Any<T>
  {
    n = 1;
  }
};
int main() {
  using Y = X<long long>;
  static_assert(std::is_trivially_copyable_v<Y>);
  return 42;
}
