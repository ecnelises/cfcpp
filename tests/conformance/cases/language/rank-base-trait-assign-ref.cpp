/* cf-test
purpose = "Form the reference parameter of a user-provided assignment operator."
clauses = ["meta.unary.prop", "over.ics.ref"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n;
};
struct D : private B {};
struct C {
  C &operator=(B const &) noexcept;
};
static_assert(!std::is_assignable_v<C &, D &>);
int main() { return 42; }
