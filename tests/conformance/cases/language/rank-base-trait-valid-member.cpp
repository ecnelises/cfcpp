/* cf-test
purpose = "Accept an ordinary member pointer adjustment on an overloaded assignment."
clauses = ["meta.unary.prop", "conv.mem"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : B {};
struct C {
  C &operator=(int D::*) noexcept;
  C &operator=(long);
};
static_assert(std::is_assignable_v<C &, int B::*>);
int main() { return 42; }
