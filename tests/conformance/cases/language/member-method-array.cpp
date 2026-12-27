/* cf-test
purpose = "Copying and reassigning an array of member function pointers preserves the adjustment for each element."
clauses = ["conv.mem", "expr.mptr.oper", "expr.eq"]
mode = "run"
result = 42
*/
struct A {
  int x;
  int f() { return x; }
};
struct B {
  int y;
  int g() { return y; }
};
struct C : A, B {};
using M = int (C::*)();
struct List { M values[3]; };
int main() {
  List a{{&A::f, &B::g, nullptr}};
  List b = a;
  a.values[0] = nullptr;
  C c{{2}, {40}};
  if (b.values[2] || b.values[0] != &A::f || b.values[1] != &B::g)
    return 1;
  return (c.*b.values[0])() + (c.*b.values[1])();
}
