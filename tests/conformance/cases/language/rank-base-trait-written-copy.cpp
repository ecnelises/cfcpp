/* cf-test
purpose = "Require access after selecting an explicitly declared copy assignment."
clauses = ["meta.unary.prop", "class.access.base"]
mode = "run"
result = 42
*/
#include <type_traits>
struct D;
struct B {
  B &operator=(const B &) noexcept;
};
struct D : private B {};
static_assert(!std::is_assignable_v<B &, D const &>);
int main() { return 42; }
