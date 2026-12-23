/* cf-test
purpose = "Deduce an inherited constructor template through a dependent base."
clauses = ["class.inhctor.init", "namespace.udecl", "over.match.funcs"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <class T> struct Base {
  T x;
  template <class U>
    requires std::is_integral_v<U>
  constexpr explicit Base(U u) noexcept : x(u + 2) {}
};
template <class T> struct Log : T {
  using T::T;
  int copy = 7;
};
using X = Log<Base<int>>;
static_assert(!std::is_convertible_v<int, X>);
static_assert(!std::is_aggregate_v<X>);
static_assert(std::is_nothrow_constructible_v<X, short>);
static_assert(!std::is_constructible_v<X, double>);
static_assert(!std::is_constructible_v<X, Base<int>>);
static_assert(std::is_trivially_copyable_v<X>);
int main() {
  X x{33};
  X y = x;
  return y.x + y.copy;
}
