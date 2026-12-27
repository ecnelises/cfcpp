/* cf-test
purpose = "A pointer to a data member of a secondary base converts to a derived member pointer and back, including a null pointer."
clauses = ["conv.mem", "expr.static.cast", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct C : A, B {};
using P = int B::*;
using D = int C::*;
D widen(P p) { return p; }
P narrow(D p) { return static_cast<P>(p); }
int main() {
  C c{{2}, {40}};
  if (narrow(nullptr) || widen(nullptr) || narrow(widen(&B::y)) != &B::y)
    return 1;
  return c.*widen(&B::y) + c.x;
}
