/* cf-test
purpose = "Preserve assignment through a unique accessible virtual base reference."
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
struct C {
  C &operator=(B const &) noexcept;
};
static_assert(std::is_assignable_v<C &, D &>);
int main() { return 42; }
