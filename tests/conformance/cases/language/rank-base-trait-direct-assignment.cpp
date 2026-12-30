/* cf-test
purpose = "Accept a user-defined assignment with no base adjustment."
clauses = ["meta.unary.prop", "class.copy.assign"]
mode = "run"
result = 42
*/
#include <type_traits>
struct D;
struct B {
  B &operator=(const D &) noexcept;
};
struct D : private B {};
static_assert(std::is_assignable_v<B &, D const &>);
int main() { return 42; }
