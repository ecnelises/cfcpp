/* cf-test
purpose = "A function template accepts a scalar via a deduced class template parameter"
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
template <Fixed X> constexpr auto f() { return X.data; }
int main() { return f<42>(); }
