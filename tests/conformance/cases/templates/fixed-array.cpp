/* cf-test
purpose = "An array-reference guide owns all characters of a string literal inside a template argument"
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
template <class T, std::size_t N> struct Fixed<T[N]> {
  using type = T[N];
  T data[N];
  template <std::size_t... I>
  constexpr Fixed(T (&x)[N], std::index_sequence<I...>) noexcept
      : data{x[I]...} {}
  constexpr Fixed(T (&x)[N]) noexcept
      : Fixed(x, std::make_index_sequence<N>{}) {}
};
template <class T, std::size_t N> Fixed(T (&)[N]) -> Fixed<T[N]>;
template <Fixed X> constexpr auto val = X.data[0];
int main() { return val<"*">; }
