/* cf-test
purpose = "Check member invocation through a pointer-like argument in an unevaluated context"
clauses = ["meta.rel", "meta.trans.other", "func.require"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  long get(int) const noexcept;
};
template <class T> struct Pointer {
  T &operator*() const noexcept { static_assert(sizeof(T) == 0); }
};
using M = decltype(&X::get);
static_assert(std::is_nothrow_invocable_r_v<int, M, Pointer<X>, char>);
int main() { return 42; }
