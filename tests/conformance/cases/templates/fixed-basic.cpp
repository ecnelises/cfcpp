/* cf-test
purpose = "Deduce the structural class specialization of a constant template parameter"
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
template <Fixed X> constexpr auto value = X.data;
static_assert(value<42> == 42);
int main() { return value<42>; }
