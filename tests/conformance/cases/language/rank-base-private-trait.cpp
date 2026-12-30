/* cf-test
purpose = "A conversion trait checks access independently of ranking."
clauses = ["over.best.ics", "meta.rel"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : private B {};
#include <type_traits>
static_assert(!std::is_convertible_v<D *, B *>);
static_assert(!std::is_convertible_v<D &, B &>);
int main() { return 42; }
