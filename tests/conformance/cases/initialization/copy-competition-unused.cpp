/* cf-test
purpose = "An ambiguous class conversion loses to an exact overload but direct construction may use the constructor."
clauses = ["over.match.copy", "over.best.ics", "over.match.ctor", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A;
struct B { int n; B(A &) : n(20) {} };
struct A { operator B(); };
int pick(B);
int pick(A &) { return 22; }
static_assert(!std::is_convertible_v<A &, B>);
static_assert(!std::is_nothrow_convertible_v<A &, B>);
static_assert(std::is_constructible_v<B, A &>);
int main() {
  A a;
  return B(a).n + pick(a);
}
