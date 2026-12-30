/* cf-test
purpose = "Check access even if every operation in the transfer is nonthrowing."
clauses = ["meta.unary.prop", "class.access.base"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
static_assert(!std::is_nothrow_constructible_v<B, D>);
int main() { return 42; }
