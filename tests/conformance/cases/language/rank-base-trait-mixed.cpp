/* cf-test
purpose = "Allow a shared base with one accessible path."
clauses = ["meta.unary.prop", "class.mi"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct L : virtual B {};
struct R : private virtual B {};
struct D : R, L {};
static_assert(std::is_constructible_v<B, D>);
int main() { return 42; }
