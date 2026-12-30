/* cf-test
purpose = "Reject an ambiguous base binding during copy construction."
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
static_assert(!std::is_constructible_v<B, D const &>);
int main() { return 42; }
