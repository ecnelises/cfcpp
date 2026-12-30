/* cf-test
purpose = "Check the virtual-base restriction for a member pointer assignment argument."
clauses = ["meta.unary.prop", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : virtual B {};
struct C {
  C &operator=(int D::*) noexcept;
};
static_assert(!std::is_assignable_v<C &, int B::*>);
int main() { return 42; }
