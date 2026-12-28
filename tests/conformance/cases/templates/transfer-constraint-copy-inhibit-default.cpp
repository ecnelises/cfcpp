/* cf-test
purpose = "An unavailable copy constructor still suppresses the implicit default constructor."
clauses = ["class.copy.ctor", "special", "temp.constr.order", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T>
concept One = sizeof(T) > 0;
template<class T>
concept Wide = One<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;

  X(const X &)
    requires Wide<T>
  {
    n = 1;
  }
};
int main() {
  using Y = X<int>;
  static_assert(!std::is_default_constructible_v<Y>);
  return 42;
}
