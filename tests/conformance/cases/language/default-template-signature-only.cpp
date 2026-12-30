/* cf-test
purpose = "A type trait requires the constructor template signature without instantiating its body."
clauses = ["temp.inst", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  template<class T = int> B() noexcept { static_assert(sizeof(T) == 0); }
  B(int) {}
};
struct D : B {
  using B::B;
};
struct H {
  B b;
};
static_assert(std::is_nothrow_default_constructible_v<D> &&
              std::is_default_constructible_v<H>);
int main() { return 42; }
