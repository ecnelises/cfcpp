/* cf-test
purpose = "A member converted to a further derived class retains an inherited secondary base adjustment."
clauses = ["conv.mem", "expr.mptr.oper", "expr.eq"]
mode = "run"
result = 42
*/
struct A { int x; };
struct B {
  int y;
  int get() { return y; }
};
struct C : A, B {};
struct D : C {};
using First = int (C::*)();
using Second = int (D::*)();
Second forward(First p) { return p; }
int main() {
  D d{{{1}, {42}}};
  Second p = forward(&B::get);
  if (forward(nullptr) || p != &B::get)
    return 1;
  return (d.*p)();
}
