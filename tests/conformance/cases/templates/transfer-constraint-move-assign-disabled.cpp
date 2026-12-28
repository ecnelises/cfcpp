/* cf-test
purpose = "An unsatisfied defaulted move assignment operator still suppresses implicit declaration."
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
  = default;
};
int main() {
  using Y = X<int>;
  static_assert(!std::is_assignable_v<Y &, Y &&>);
  return 42;
}
