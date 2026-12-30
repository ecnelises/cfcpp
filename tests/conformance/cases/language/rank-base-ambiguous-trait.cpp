/* cf-test
purpose = "A conversion trait rejects ambiguous base subobjects."
clauses = ["over.best.ics", "meta.rel"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : B {};
struct R : B {};
struct D : L, R {};
#include <type_traits>
static_assert(!std::is_convertible_v<D *, B *>);
static_assert(!std::is_convertible_v<D &, B &>);
int main() { return 42; }
