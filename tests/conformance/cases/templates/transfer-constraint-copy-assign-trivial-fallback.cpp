/* cf-test
purpose = "A viable defaulted copy assignment operator supersedes the unconstrained user-provided fallback for triviality."
clauses = ["class.copy.assign", "special", "class.prop", "temp.constr.order", "meta.unary.prop"]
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
  X() = default;
  X &operator=(const X &)
    requires One<T>
  = default;
  X &operator=(const X &) {
    n = 1;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  static_assert(std::is_trivially_copyable_v<Y>);
  return 42;
}
