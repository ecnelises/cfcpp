/* cf-test
purpose = "A reference to a structural member pointer supports direct member access"
clauses = ["temp.arg.nontype","dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> struct Fixed {
  using type = T;
  T data;
  constexpr Fixed(T v) noexcept : data(v) {}
};
struct S {
  int n;
};
template <Fixed X> struct A {
  static constexpr const auto &value = X.data;
};
int main() {
  S s{42};
  return s.*A<&S::n>::value;
}
