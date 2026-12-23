/* cf-test
purpose = "Use the selected default constructor for exception and triviality queries."
clauses = ["over.match.best", "class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
template <int N> struct Value {
  int n;
  constexpr Value() noexcept(false) : n(1) {}
  constexpr Value() noexcept
    requires(N > 0)
      : n(N) {}
};
template <bool Enable> struct Only {
  int n;
  Only()
    requires Enable
  = default;
};
static_assert(std::is_nothrow_default_constructible_v<Value<42>>);
static_assert(!std::is_nothrow_default_constructible_v<Value<0>>);
static_assert(std::is_trivially_default_constructible_v<Only<true>>);
static_assert(!std::is_default_constructible_v<Only<false>>);
static_assert(Value<0>().n == 1);
int main() { return Value<42>().n; }
