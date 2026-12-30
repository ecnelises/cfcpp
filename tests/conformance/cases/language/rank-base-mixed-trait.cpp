/* cf-test
purpose = "A conversion trait accepts a shared base reachable along a public path."
clauses = ["over.best.ics", "meta.rel"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : virtual B {};
struct R : private virtual B {};
struct D : R, L {};
#include <type_traits>
static_assert(std::is_convertible_v<D *, B *>);
static_assert(std::is_convertible_v<D &, B &>);
int main() { return 42; }
