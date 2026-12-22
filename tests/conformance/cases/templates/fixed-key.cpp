/* cf-test
purpose = "Equal bit patterns with different deduced class types denote distinct template specializations"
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
template <Fixed X> struct A {
  static constexpr auto value = X.data;
};
static_assert(!std::is_same_v<A<42u>, A<42>>);
int main() { return A<42>::value; }
