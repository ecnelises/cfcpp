/* cf-test
purpose = "A user-provided template is nontrivial even when it is nonthrowing."
clauses = ["class.default.ctor", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() noexcept {}
};
struct D {
  B b;
};
static_assert(!std::is_trivially_default_constructible_v<D> &&
              std::is_nothrow_default_constructible_v<D>);
int main() { return 42; }
