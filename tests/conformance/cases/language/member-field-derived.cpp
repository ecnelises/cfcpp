/* cf-test
purpose = "A pointer to a member declared in the derived class can be cast to a secondary base pointer and applied to the derived object."
clauses = ["expr.static.cast", "expr.mptr.oper", "class.mi"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B { int y; };
struct C : A, B { int z; };
using P = int B::*;
using D = int C::*;
P cast(D p) { return static_cast<P>(p); }
int main() {
  C c{{2}, {3}, 42};
  P p = cast(&C::z);
  if (!p || static_cast<D>(p) != &C::z)
    return 1;
  return c.*p;
}
