/* cf-test
purpose = "Propagate a dependent default constructor exception condition through an implicit containing constructor."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
template <bool B> struct X {
  X() noexcept(B) {}
};
template <bool B> struct Y {
  X<B> x;
};
static_assert(std::is_nothrow_default_constructible_v<X<true>>);
static_assert(!std::is_nothrow_default_constructible_v<X<false>>);
static_assert(std::is_nothrow_default_constructible_v<Y<true>>);
static_assert(!std::is_nothrow_default_constructible_v<Y<false>>);
int main() { return 42; }
