/* cf-test
purpose = "Test ambiguous reference binding on an overloaded assignment."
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
struct C {
  C &operator=(B const &) noexcept;
  C &operator=(long);
};
static_assert(!std::is_assignable_v<C &, D &>);
int main() { return 42; }
