/* cf-test
purpose = "Check the base access for the implicit move constructor."
clauses = ["meta.unary.prop", "class.access.base"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
static_assert(!std::is_constructible_v<B, D>);
int main() { return 42; }
