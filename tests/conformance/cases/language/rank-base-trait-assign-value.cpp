/* cf-test
purpose = "Check the conversion to a by-value parameter after selecting assignment."
clauses = ["meta.unary.prop", "class.access.base"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
struct C {
  C &operator=(B) noexcept;
};
static_assert(!std::is_assignable_v<C &, D>);
int main() { return 42; }
