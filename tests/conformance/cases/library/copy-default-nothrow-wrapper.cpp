/* cf-test
purpose = "A nothrow query on a wrapper can be the first use of a member's dependent default argument."
clauses = ["class.copy.ctor", "except.spec", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Good { static constexpr int n = 42; };
template<class T> struct X {
  X() = default;
  X(const X&, int = T::n) noexcept {}
};
struct Y { X<Good> leaf; };
static_assert(std::is_nothrow_copy_constructible_v<Y>);
static_assert(std::is_nothrow_convertible_v<const X<Good>&, X<Good>>);
int main() { return 42; }
