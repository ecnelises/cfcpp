/* cf-test
purpose = "Check the private conversion of an assignment pointer argument."
clauses = ["meta.unary.prop", "conv.ptr"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
struct C {
  C &operator=(B *) noexcept;
};
static_assert(!std::is_assignable_v<C &, D *>);
int main() { return 42; }
