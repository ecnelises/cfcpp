/* cf-test
purpose = "A type default can name the nested type of a deduced structural object through decltype"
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
template <Fixed X, class V = typename decltype(X)::type> struct A {
  using value_type = V;
  static constexpr const auto &value = X.data;
};
template <Fixed X> constexpr auto cw = A<X>{};
static_assert(std::is_same_v<typename A<42>::value_type, int>);
int main() { return cw<42>.value; }
