/* cf-test
purpose = "A conversion operator can use the declared type of a reference to a structural member"
clauses = ["temp.arg.nontype","dcl.type.class.deduct","dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> struct Fixed {
  using type = T;
  T data;
  constexpr Fixed(T v) noexcept : data(v) {}
};
template <Fixed X, class T = typename decltype(X)::type> struct A {
  static constexpr const auto &value = X.data;
  constexpr operator decltype(value)() const noexcept { return value; }
};
template <Fixed X> constexpr auto cw = A<X>{};
int main() { return cw<42>; }
