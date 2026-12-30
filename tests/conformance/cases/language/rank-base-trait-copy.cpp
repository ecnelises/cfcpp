/* cf-test
purpose = "Check the base access for binding an implicit copy constructor."
clauses = ["meta.unary.prop", "class.access.base"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
static_assert(!std::is_constructible_v<B, D const &>);
int main() { return 42; }
