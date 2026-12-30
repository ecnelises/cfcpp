/* cf-test
purpose = "Reject a move through two separate base subobjects."
clauses = ["meta.unary.prop", "class.mi"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct L : B {};
struct R : B {};
struct D : L, R {};
static_assert(!std::is_nothrow_constructible_v<B, D>);
int main() { return 42; }
