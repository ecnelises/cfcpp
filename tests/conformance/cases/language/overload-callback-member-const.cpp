/* cf-test
purpose = "Resolve the const overload and call it through a member pointer."
clauses = ["over.over", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct A {
  int f(int a) const { return a + 1; }
  void f() {}
};

struct C {
  int n;
  C(int (A::*p)(int) const) : n((A{}.*p)(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&A::f); }
