/* cf-test
purpose = "A constexpr data member pointer distinguishes null, the first member and a member of a secondary base."
clauses = ["conv.mem", "expr.const", "expr.mptr.oper", "expr.eq"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct C : A, B {};
using P = int C::*;
constexpr P choose(bool right) { return right ? P(&B::y) : P(&A::x); }
constexpr C c{{40}, {2}};
constexpr P a = choose(false), b = choose(true);
static_assert(a && b && a == &A::x && b == &B::y);
static_assert(c.*a == 40 && c.*b == 2);
int main() { return c.*a + c.*b; }
