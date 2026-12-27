/* cf-test
purpose = "A converted constexpr member pointer can be called and converted back to the original pointer."
clauses = ["conv.mem", "expr.static.cast", "expr.mptr.oper", "expr.const"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B {
  int y;
  constexpr int plus(int n) const { return y + n; }
};
struct C : A, B {};
using P = int (C::*)(int) const;
constexpr P p = &B::plus;
constexpr C c{{2}, {40}};
static_assert((c.*p)(c.x) == 42);
static_assert(static_cast<decltype(&B::plus)>(p) == &B::plus);
int main() { return (c.*p)(2); }
