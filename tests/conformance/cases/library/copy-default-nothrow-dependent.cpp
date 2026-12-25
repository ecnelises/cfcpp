/* cf-test
purpose = "A nothrow trait evaluates the selected dependent default without requesting an unrelated constructor body."
clauses = ["class.copy.ctor", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Good { static constexpr int n = 42; };
template<class T> struct X {
  X() = default;
  X(const X&, int = T::n) noexcept { static_assert(sizeof(T) == 0); }
};
struct Y { X<Good> leaf; };
static_assert(std::is_nothrow_copy_constructible_v<X<Good>>);
static_assert(std::is_nothrow_copy_constructible_v<Y>);
int main() { return 42; }
