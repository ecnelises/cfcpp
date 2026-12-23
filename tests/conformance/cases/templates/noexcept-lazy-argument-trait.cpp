/* cf-test
purpose = "Nothrow constructibility requests the selected constructor's exception condition."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
template <bool B> struct X {
  X(int) noexcept(B) {}
};
static_assert(std::is_nothrow_constructible_v<X<true>, int>);
static_assert(!std::is_nothrow_constructible_v<X<false>, int>);
int main() { return 42; }
