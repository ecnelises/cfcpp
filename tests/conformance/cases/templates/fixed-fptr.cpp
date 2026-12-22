/* cf-test
purpose = "Deducing a structural class can preserve a function pointer across instantiations"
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
int g() { return 42; }
template <Fixed X> constexpr auto value = X.data;
int main() { return value<&g>(); }
